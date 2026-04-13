#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/net_mgmt.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/dhcpv4.h>
#include <zephyr/net/socket.h>
#include <zephyr/drivers/gpio.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_ac.h"
#include "ir_utils.h"
#include "wifi_credentials.h"
#include <soc/gpio_reg.h> 


LOG_MODULE_REGISTER(ir_test, LOG_LEVEL_INF);

#define IR_SERVER_PORT    7001
#define RX_BUF_SIZE       256
#define IR_BURST_CAP      1024
#define EVT_WIFI_CONNECTED    BIT(0)
#define EVT_WIFI_DISCONNECTED BIT(1)
#define EVT_DHCP_BOUND        BIT(2)

static struct k_event app_events;
static K_SEM_DEFINE(ir_rx_capture_sem, 0, 1);
static char device_ip[NET_IPV4_ADDR_LEN] = "";

static ir_data_t ir_burst_buf[IR_BURST_CAP];

static ir_ac_protocol_t ir_ac = {0};

static ir_send_ctx_t ir_send_ctx = {
	.pin        = 0,
	.modulation = true,
	.dutycycle  = 50,
	.carrier_hz = 38000,
	.burst_buf  = ir_burst_buf,
	.burst_cap  = IR_BURST_CAP,
	.burst_idx  = 0,
	.send_hal   = NULL,
	.hal_ctx    = NULL,
};

static const struct gpio_dt_spec ir_led =
	GPIO_DT_SPEC_GET(DT_ALIAS(ir_led), gpios);

#define IR_PIN_BIT  (1U << 4)

static inline uint32_t now_us(void)
{
	return k_cyc_to_us_floor32(k_cycle_get_32());
}

static inline void ir_carrier_mark(uint32_t width_us,
                                   uint32_t on_us, uint32_t off_us)
{
	volatile uint32_t *w1ts = (volatile uint32_t *)GPIO_OUT_W1TS_REG;
	volatile uint32_t *w1tc = (volatile uint32_t *)GPIO_OUT_W1TC_REG;

	uint32_t start = now_us();
	while ((now_us() - start) < width_us) {
		*w1ts = IR_PIN_BIT;          /* LED on  */
		k_busy_wait(on_us);
		*w1tc = IR_PIN_BIT;          /* LED off */
		k_busy_wait(off_us);
	}
}

static int ir_send_hal(const ir_data_t *buffer, uint32_t length,
                       uint32_t carrier_hz, uint8_t duty_percent,
                       void *user_ctx)
{
	(void)user_ctx;

	uint32_t period_us = 1000000U / carrier_hz;
	uint32_t on_us     = period_us * duty_percent / 100;
	uint32_t off_us    = period_us - on_us;

	volatile uint32_t *w1tc = (volatile uint32_t *)GPIO_OUT_W1TC_REG;

	for (uint32_t i = 0; i < length; i++) {
		uint32_t width_us = buffer[i].duty_cycle_us;

		if (buffer[i].duty_cycle_state) {
			ir_carrier_mark(width_us, on_us, off_us);
		} else {
			*w1tc = IR_PIN_BIT;      
			k_busy_wait(width_us);
		}
	}

	*w1tc = IR_PIN_BIT;
	return 0;
}

static const struct gpio_dt_spec ir_rx =
	GPIO_DT_SPEC_GET(DT_ALIAS(ir_rx), gpios);

#define IR_RX_RAWBUF_SIZE  1024  
static volatile uint16_t ir_rx_rawbuf[IR_RX_RAWBUF_SIZE];
static volatile uint16_t ir_rx_rawlen;
static volatile bool     ir_rx_ready;
static volatile uint32_t ir_rx_last_edge_us;

static struct gpio_callback ir_rx_cb_data;

static struct k_timer ir_rx_timeout_timer;
#define IR_RX_TIMEOUT_MS  50

static void ir_rx_timeout_handler(struct k_timer *timer)
{
	if (ir_rx_rawlen > 0 && !ir_rx_ready) {
		ir_rx_ready = true;
		k_sem_give(&ir_rx_capture_sem);
	}
}

static void ir_rx_gpio_isr(const struct device *dev,
			    struct gpio_callback *cb, uint32_t pins)
{
	uint32_t now = k_cyc_to_us_floor32(k_cycle_get_32());

	if (ir_rx_ready) return; 

	if (ir_rx_rawlen == 0) {
		ir_rx_last_edge_us = now;
		ir_rx_rawlen = 1;
		ir_rx_rawbuf[0] = 0; 
	} else if (ir_rx_rawlen < IR_RX_RAWBUF_SIZE) {
		uint32_t elapsed = now - ir_rx_last_edge_us;
		ir_rx_last_edge_us = now;
		uint32_t ticks = (elapsed + kRawTick / 2) / kRawTick;
		ir_rx_rawbuf[ir_rx_rawlen] = (ticks > UINT16_MAX)
					     ? UINT16_MAX
					     : (uint16_t)ticks;
		ir_rx_rawlen++;
	}
	k_timer_start(&ir_rx_timeout_timer, K_MSEC(IR_RX_TIMEOUT_MS),
		       K_NO_WAIT);
}

static void ir_rx_arm(void)
{
	ir_rx_rawlen = 0;
	ir_rx_ready  = false;
	k_sem_reset(&ir_rx_capture_sem);
	gpio_pin_interrupt_configure_dt(&ir_rx, GPIO_INT_EDGE_BOTH);
}

static void ir_rx_disarm(void)
{
	gpio_pin_interrupt_configure_dt(&ir_rx, GPIO_INT_DISABLE);
	k_timer_stop(&ir_rx_timeout_timer);
}

#define IR_DECODE_STACK_SIZE  8192
K_THREAD_STACK_DEFINE(ir_decode_stack, IR_DECODE_STACK_SIZE);
static struct k_thread ir_decode_thread_data;

static void ir_decode_thread(void *p1, void *p2, void *p3)
{
	ir_recv_ctx_t recv_ctx = {
		.tolerance = 25,
		.unknown_threshold = 12
	};

	decode_results results;
	irparams_t save;
	uint16_t save_rawbuf[IR_RX_RAWBUF_SIZE];
	save.rawbuf = save_rawbuf;
	save.bufsize = IR_RX_RAWBUF_SIZE;

	char print_buf[512];

	LOG_INF("IR decode thread started (pin %d)", ir_rx.pin);
	ir_rx_arm();

	while (true) {
		k_sem_take(&ir_rx_capture_sem, K_FOREVER);

		uint16_t len = ir_rx_rawlen;
		if (len < 10) {
			ir_rx_arm();
			continue;
		}
		recv_ctx.params.rawlen  = len;
		recv_ctx.params.rawbuf  = (uint16_t *)ir_rx_rawbuf;
		recv_ctx.params.bufsize = IR_RX_RAWBUF_SIZE;
		recv_ctx.params.overflow = (len >= IR_RX_RAWBUF_SIZE) ? 1 : 0;
		recv_ctx.params.rcvstate = 5;

		memset(&results, 0, sizeof(results));
		results.rawbuf = (uint16_t *)ir_rx_rawbuf;
		results.rawlen = len;

		if (decode(&recv_ctx, &results, &save, 0, 0)) {
			print_buf[0] = '\0';
			resultToHumanReadableBasic(print_buf, sizeof(print_buf),
						   &results);

			state_t common;
			initStateObj(&common);
			if (decodeToState(&ir_ac, &results, &common, NULL)) {
				char mode_str[16] = {0};
				char fan_str[16] = {0};
				opmodeToString(mode_str, sizeof(mode_str),
					       common.mode, false);
				fanspeedToString(fan_str, sizeof(fan_str),
						 common.fanspeed);

				LOG_INF("IR RX: %s", print_buf);
				LOG_INF("  Power:%s Temp:%dC Mode:%s "
					"Fan:%s SwingV:%d",
					common.power ? "ON" : "OFF",
					(int)common.degrees,
					mode_str, fan_str,
					(int)common.swingv);
			} else {
				LOG_INF("IR RX: %s", print_buf);
			}
		} else {
			LOG_INF("IR RX: UNKNOWN (%u raw samples)", len);
		}
		ir_rx_arm();
	}
}

static struct net_mgmt_event_callback wifi_cb;
static struct net_mgmt_event_callback dhcp_cb;

static void on_wifi_event(struct net_mgmt_event_callback *cb,
                          uint64_t mgmt_event, struct net_if *iface)
{
	if (mgmt_event == NET_EVENT_WIFI_CONNECT_RESULT) {
		const struct wifi_status *st = cb->info;
		if (st->status == 0) {
			LOG_INF("WiFi connected");
			k_event_post(&app_events, EVT_WIFI_CONNECTED);
		} else {
			LOG_ERR("WiFi connect failed: %d", st->status);
			k_event_post(&app_events, EVT_WIFI_DISCONNECTED);
		}
	} else if (mgmt_event == NET_EVENT_WIFI_DISCONNECT_RESULT) {
		LOG_WRN("WiFi disconnected");
		k_event_post(&app_events, EVT_WIFI_DISCONNECTED);
	}
}

static void on_dhcp_event(struct net_mgmt_event_callback *cb,
                          uint64_t mgmt_event, struct net_if *iface)
{
	if (mgmt_event == NET_EVENT_IPV4_DHCP_BOUND) {
		net_addr_ntop(AF_INET,
			      &iface->config.dhcpv4.requested_ip,
			      device_ip, sizeof(device_ip));
		LOG_INF("DHCP bound: %s", device_ip);
		k_event_post(&app_events, EVT_DHCP_BOUND);
	}
}

static int wifi_connect(void)
{
	struct net_if *iface = net_if_get_default();
	if (!iface) {
		LOG_ERR("No default network interface");
		return -ENODEV;
	}

	net_mgmt_init_event_callback(&wifi_cb, on_wifi_event,
				     NET_EVENT_WIFI_CONNECT_RESULT |
				     NET_EVENT_WIFI_DISCONNECT_RESULT);
	net_mgmt_add_event_callback(&wifi_cb);

	net_mgmt_init_event_callback(&dhcp_cb, on_dhcp_event,
				     NET_EVENT_IPV4_DHCP_BOUND);
	net_mgmt_add_event_callback(&dhcp_cb);

	struct wifi_connect_req_params params = {
		.ssid        = (const uint8_t *)WIFI_SSID,
		.ssid_length = strlen(WIFI_SSID),
		.psk         = (uint8_t *)WIFI_PASSWORD,
		.psk_length  = strlen(WIFI_PASSWORD),
		.channel     = WIFI_CHANNEL_ANY,
		.security    = WIFI_SECURITY_TYPE_PSK,
		.mfp         = WIFI_MFP_OPTIONAL,
	};

	int ret = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface, &params,
			   sizeof(params));
	if (ret) {
		LOG_ERR("WiFi connect request failed: %d", ret);
		return ret;
	}

	uint32_t events = k_event_wait(&app_events, EVT_WIFI_CONNECTED |
				       EVT_WIFI_DISCONNECTED,
				       false, K_SECONDS(30));
	if (!(events & EVT_WIFI_CONNECTED)) {
		LOG_ERR("WiFi connection timed out");
		return -ETIMEDOUT;
	}

	net_dhcpv4_start(iface);

	events = k_event_wait(&app_events, EVT_DHCP_BOUND |
			      EVT_WIFI_DISCONNECTED,
			      false, K_SECONDS(30));
	if (!(events & EVT_DHCP_BOUND)) {
		LOG_ERR("DHCP timed out");
		return -ETIMEDOUT;
	}

	return 0;
}

static void handle_ir_command(const char *line, int conn)
{
	char buf[RX_BUF_SIZE];
	strncpy(buf, line, sizeof(buf) - 1);
	buf[sizeof(buf) - 1] = '\0';

	/* Tokenize:  protocol,model,power,temp,fan,mode */
	char *saveptr;
	char *tok_proto = strtok_r(buf, ",", &saveptr);
	char *tok_model = strtok_r(NULL, ",", &saveptr);
	char *tok_power = strtok_r(NULL, ",", &saveptr);
	char *tok_temp  = strtok_r(NULL, ",", &saveptr);
	char *tok_fan   = strtok_r(NULL, ",", &saveptr);
	char *tok_mode  = strtok_r(NULL, ",\r\n", &saveptr);

	if (!tok_proto || !tok_model || !tok_power || !tok_temp ||
	    !tok_fan || !tok_mode) {
		const char *err = "ERR: expected protocol,model,power,temp,fan,mode\n";
		zsock_send(conn, err, strlen(err), 0);
		return;
	}

	decode_type_t protocol = (decode_type_t)atoi(tok_proto);
	int model              = atoi(tok_model);
	bool power             = (atoi(tok_power) != 0);
	float temp             = (float)atoi(tok_temp);
	fanspeed_t fan         = (fanspeed_t)atoi(tok_fan);
	opmode_t mode          = (opmode_t)atoi(tok_mode);

	LOG_INF("IR cmd: proto=%d model=%d power=%d temp=%d fan=%d mode=%d",
		protocol, model, power, (int)temp, fan, mode);

	/* Disable receiver while sending so it doesn't capture our own signal */
	ir_rx_disarm();

	memset(&ir_ac, 0, sizeof(ir_ac));
	bool ok = sendAcFromValues(&ir_send_ctx, &ir_ac, protocol, model,
				   power, mode, temp,
				   true, fan,
				   kAutoSwingV, kAutoSwingH,
				   false, false,
				   false , false,
				   false , false,
				   false , -1,
				   -1 );
	ir_rx_arm();

	const char *resp = ok ? "OK\n" : "ERR: unsupported protocol\n";
	zsock_send(conn, resp, strlen(resp), 0);
}


static void ir_server_loop(void)
{
	int listen_fd = zsock_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (listen_fd < 0) {
		LOG_ERR("socket: %d", errno);
		return;
	}

	int yes = 1;
	zsock_setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

	struct sockaddr_in local = {
		.sin_family      = AF_INET,
		.sin_port        = htons(IR_SERVER_PORT),
		.sin_addr.s_addr = htonl(INADDR_ANY),
	};

	if (zsock_bind(listen_fd, (struct sockaddr *)&local, sizeof(local)) < 0) {
		LOG_ERR("bind: %d", errno);
		zsock_close(listen_fd);
		return;
	}

	if (zsock_listen(listen_fd, 2) < 0) {
		LOG_ERR("listen: %d", errno);
		zsock_close(listen_fd);
		return;
	}

	LOG_INF("IR server listening on %s:%d", device_ip, IR_SERVER_PORT);

	while (true) {
		struct sockaddr_in peer;
		socklen_t peer_len = sizeof(peer);
		int conn = zsock_accept(listen_fd, (struct sockaddr *)&peer,
					&peer_len);
		if (conn < 0) {
			LOG_ERR("accept: %d", errno);
			k_msleep(100);
			continue;
		}

		char peer_ip[NET_IPV4_ADDR_LEN];
		net_addr_ntop(AF_INET, &peer.sin_addr, peer_ip, sizeof(peer_ip));
		LOG_INF("Client connected: %s", peer_ip);

		char rx[RX_BUF_SIZE];
		while (true) {
			int n = zsock_recv(conn, rx, sizeof(rx) - 1, 0);
			if (n <= 0) {
				break;
			}
			rx[n] = '\0';

			char *saveptr;
			char *line = strtok_r(rx, "\n", &saveptr);
			while (line) {
				handle_ir_command(line, conn);
				line = strtok_r(NULL, "\n", &saveptr);
			}
		}

		LOG_INF("Client disconnected");
		zsock_close(conn);
	}
}

int main(void)
{
	LOG_INF("IR Remote Control Server");

	k_event_init(&app_events);

	if (!gpio_is_ready_dt(&ir_led)) {
		LOG_ERR("IR LED GPIO not ready");
		return -ENODEV;
	}
	gpio_pin_configure_dt(&ir_led, GPIO_OUTPUT_INACTIVE);

	ir_set_send_hal(&ir_send_ctx, ir_send_hal, NULL);

	if (!gpio_is_ready_dt(&ir_rx)) {
		LOG_ERR("IR RX GPIO not ready");
		return -ENODEV;
	}
	gpio_pin_configure_dt(&ir_rx, GPIO_INPUT);
	gpio_init_callback(&ir_rx_cb_data, ir_rx_gpio_isr, BIT(ir_rx.pin));
	gpio_add_callback(ir_rx.port, &ir_rx_cb_data);
	k_timer_init(&ir_rx_timeout_timer, ir_rx_timeout_handler, NULL);

	k_thread_create(&ir_decode_thread_data, ir_decode_stack,
			IR_DECODE_STACK_SIZE,
			ir_decode_thread, NULL, NULL, NULL,
			K_PRIO_COOP(7), 0, K_NO_WAIT);
	k_thread_name_set(&ir_decode_thread_data, "ir_decode");

	int ret = wifi_connect();
	if (ret) {
		LOG_ERR("WiFi setup failed (%d), halting", ret);
		return ret;
	}
	ir_server_loop();
	return 0;
}
