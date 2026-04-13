#!/usr/bin/env python3
"""Send IR commands to the ESP32-S3 test server.

Wire format:  protocol_int,model_int,power,temp,fan_int,mode_int\n
All fields are integers matching the C enum values.
"""

import socket
import sys

HOST = "192.168.178.166"
PORT = 7001

# ---- Fan / Mode enums ----
FANS = {"auto": 0, "min": 1, "low": 2, "med": 3, "high": 4, "max": 5}
MODES = {"auto": 0, "cool": 1, "heat": 2, "dry": 3, "fan": 4}

# ---- Protocol + model database ----
# Each entry: "USER_NAME": (protocol_int, model_int, description)
# Protocols with models get one entry per model variant.
# model=-1 means "library default".
#
# The user selects by name; the script sends the right (protocol, model) pair.

TARGETS = {
    # --- Airton ---
    "AIRTON":                   (109, -1, "Airton"),
    # --- Airwell ---
    "AIRWELL":                  (79, -1, "Airwell"),
    # --- Amcor ---
    "AMCOR":                    (69, -1, "Amcor"),
    # --- Argo ---
    "ARGO":                     (27, -1, "Argo"),
    # --- Bosch ---
    "BOSCH144":                 (120, -1, "Bosch 144-bit"),
    # --- Carrier ---
    "CARRIER_AC64":             (84, -1, "Carrier 64-bit"),
    # --- Coolix ---
    "COOLIX":                   (15, -1, "Coolix"),
    # --- Corona ---
    "CORONA_AC":                (86, -1, "Corona AC"),
    # --- Daikin ---
    "DAIKIN":                   (16, -1, "Daikin"),
    "DAIKIN2":                  (53, -1, "Daikin 2"),
    "DAIKIN64":                 (78, -1, "Daikin 64-bit"),
    "DAIKIN128":                (68, -1, "Daikin 128-bit"),
    "DAIKIN152":                (70, -1, "Daikin 152-bit"),
    "DAIKIN160":                (65, -1, "Daikin 160-bit"),
    "DAIKIN176":                (67, -1, "Daikin 176-bit"),
    "DAIKIN216":                (61, -1, "Daikin 216-bit"),
    # --- Delonghi ---
    "DELONGHI_AC":              (80, -1, "Delonghi AC"),
    # --- Ecoclim ---
    "ECOCLIM":                  (98, -1, "Ecoclim"),
    # --- Electra ---
    "ELECTRA_AC":               (48, -1, "Electra AC"),
    # --- Fujitsu (6 models) ---
    "FUJITSU_AC":               (33, 1, "Fujitsu ARRAH2E (default)"),
    "FUJITSU_AC[ARRAH2E]":      (33, 1, "Fujitsu AR-RAH2E"),
    "FUJITSU_AC[ARDB1]":        (33, 2, "Fujitsu AR-DB1"),
    "FUJITSU_AC[ARREB1E]":      (33, 3, "Fujitsu AR-REB1E"),
    "FUJITSU_AC[ARJW2]":        (33, 4, "Fujitsu AR-JW2"),
    "FUJITSU_AC[ARRY4]":        (33, 5, "Fujitsu AR-RY4"),
    "FUJITSU_AC[ARREW4E]":      (33, 6, "Fujitsu AR-REW4E"),
    # --- Goodweather ---
    "GOODWEATHER":              (63, -1, "Goodweather"),
    # --- Gree (3 models) ---
    "GREE":                     (24, 1, "Gree YAW1F (default)"),
    "GREE[YAW1F]":              (24, 1, "Gree YAW1F"),
    "GREE[YBOFB]":              (24, 2, "Gree YBOFB"),
    "GREE[YX1FSF]":             (24, 3, "Gree YX1FSF (Soleus)"),
    # --- Haier ---
    "HAIER_AC":                 (38, -1, "Haier AC"),
    "HAIER_AC160":              (115, -1, "Haier AC 160-bit"),
    "HAIER_AC176":              (101, 1, "Haier AC176 V9014557_A (default)"),
    "HAIER_AC176[A]":           (101, 1, "Haier AC176 V9014557 setting A"),
    "HAIER_AC176[B]":           (101, 2, "Haier AC176 V9014557 setting B"),
    "HAIER_AC_YRW02":           (44, -1, "Haier AC YRW02"),
    # --- Hitachi ---
    "HITACHI_AC":               (40, -1, "Hitachi AC"),
    "HITACHI_AC1":              (41, 1, "Hitachi AC1 R-LT0541 A (default)"),
    "HITACHI_AC1[A]":           (41, 1, "Hitachi AC1 R-LT0541-HTA setting A"),
    "HITACHI_AC1[B]":           (41, 2, "Hitachi AC1 R-LT0541-HTA setting B"),
    "HITACHI_AC264":            (111, -1, "Hitachi AC 264-bit"),
    "HITACHI_AC296":            (113, -1, "Hitachi AC 296-bit"),
    "HITACHI_AC344":            (85, -1, "Hitachi AC 344-bit"),
    "HITACHI_AC424":            (73, -1, "Hitachi AC 424-bit"),
    # --- Kelon ---
    "KELON":                    (103, -1, "Kelon"),
    # --- Kelvinator ---
    "KELVINATOR":               (18, -1, "Kelvinator"),
    # --- LG (5 models) ---
    "LG":                       (10, 1, "LG GE6711AR2853M (default)"),
    "LG[GE6711AR2853M]":        (10, 1, "LG GE6711AR2853M"),
    "LG[LG6711A20083V]":        (10, 5, "LG 6711A20083V (swing toggle)"),
    "LG2":                      (51, 2, "LG2 AKB75215403 (default)"),
    "LG2[AKB75215403]":         (51, 2, "LG2 AKB75215403"),
    "LG2[AKB74955603]":         (51, 3, "LG2 AKB74955603"),
    "LG2[AKB73757604]":         (51, 4, "LG2 AKB73757604 (vane swing)"),
    # --- Midea ---
    "MIDEA":                    (34, -1, "Midea"),
    # --- Mirage (2 models) ---
    "MIRAGE":                   (94, 1, "Mirage KKG9AC1 (default)"),
    "MIRAGE[KKG9AC1]":          (94, 1, "Mirage KKG9A-C1"),
    "MIRAGE[KKG29AC1]":         (94, 2, "Mirage KKG29A-C1"),
    # --- Mitsubishi ---
    "MITSUBISHI_AC":            (20, -1, "Mitsubishi AC"),
    "MITSUBISHI112":            (72, -1, "Mitsubishi 112-bit"),
    "MITSUBISHI136":            (71, -1, "Mitsubishi 136-bit"),
    "MITSUBISHI_HEAVY_88":      (59, -1, "Mitsubishi Heavy 88-bit"),
    "MITSUBISHI_HEAVY_152":     (60, -1, "Mitsubishi Heavy 152-bit"),
    # --- Neoclima ---
    "NEOCLIMA":                 (66, -1, "Neoclima"),
    # --- Panasonic (7 models) ---
    "PANASONIC_AC":             (49, -1, "Panasonic AC (auto-detect)"),
    "PANASONIC_AC[LKE]":        (49, 1, "Panasonic LKE"),
    "PANASONIC_AC[NKE]":        (49, 2, "Panasonic NKE"),
    "PANASONIC_AC[DKE]":        (49, 3, "Panasonic DKE/PKR"),
    "PANASONIC_AC[JKE]":        (49, 4, "Panasonic JKE"),
    "PANASONIC_AC[CKP]":        (49, 5, "Panasonic CKP"),
    "PANASONIC_AC[RKR]":        (49, 6, "Panasonic RKR"),
    "PANASONIC_AC32":           (96, -1, "Panasonic AC 32-bit"),
    # --- Rhoss ---
    "RHOSS":                    (108, -1, "Rhoss"),
    # --- Samsung ---
    "SAMSUNG_AC":               (46, -1, "Samsung AC"),
    # --- Sanyo ---
    "SANYO_AC":                 (89, -1, "Sanyo AC"),
    "SANYO_AC88":               (105, -1, "Sanyo AC 88-bit"),
    # --- Sharp (3 models) ---
    "SHARP_AC":                 (62, 1, "Sharp A907 (default)"),
    "SHARP_AC[A907]":           (62, 1, "Sharp A907"),
    "SHARP_AC[A705]":           (62, 2, "Sharp A705"),
    "SHARP_AC[A903]":           (62, 3, "Sharp A903/820"),
    # --- TCL (2 models) ---
    "TCL112AC":                 (57, 1, "TCL TAC09CHSD (default)"),
    "TCL112AC[TAC09CHSD]":      (57, 1, "TCL TAC09CHSD"),
    "TCL112AC[GZ055BE1]":       (57, 2, "TCL GZ055BE1"),
    # --- Technibel ---
    "TECHNIBEL_AC":             (93, -1, "Technibel AC"),
    # --- Teco ---
    "TECO":                     (55, -1, "Teco"),
    # --- Teknopoint ---
    "TEKNOPOINT":               (102, 2, "Teknopoint GZ01-BEJ0"),
    # --- Toshiba ---
    "TOSHIBA_AC":               (32, -1, "Toshiba AC"),
    # --- Transcold ---
    "TRANSCOLD":                (92, -1, "Transcold"),
    # --- Trotec ---
    "TROTEC":                   (28, -1, "Trotec"),
    "TROTEC_3550":              (104, -1, "Trotec 3550"),
    # --- Truma ---
    "TRUMA":                    (100, -1, "Truma"),
    # --- Vestel ---
    "VESTEL_AC":                (54, -1, "Vestel AC"),
    # --- Voltas (2 models) ---
    "VOLTAS":                   (90, 0, "Voltas (full function)"),
    "VOLTAS[122LZF]":           (90, 1, "Voltas 122LZF"),
    # --- Whirlpool (2 models) ---
    "WHIRLPOOL_AC":             (45, 1, "Whirlpool DG11J13A (default)"),
    "WHIRLPOOL_AC[DG11J13A]":   (45, 1, "Whirlpool DG11J13A"),
    "WHIRLPOOL_AC[DG11J191]":   (45, 2, "Whirlpool DG11J191"),
}


def resolve_target(s):
    """Resolve user input to (protocol_int, model_int).
    Accepts: target name, protocol int, or raw 'proto,model' pair."""
    s = s.strip()
    key = s.upper()
    if key in TARGETS:
        return TARGETS[key][:2]
    # Try without brackets as prefix match
    matches = [(k, v) for k, v in TARGETS.items() if k.startswith(key)]
    if len(matches) == 1:
        return matches[0][1][:2]
    # Try bare int (protocol with default model)
    if s.lstrip("-").isdigit():
        return (int(s), -1)
    raise ValueError(
        f"Unknown target: {s}\n"
        f"  Hint: use 'list' to see all targets, or pass a protocol int")


def resolve_fan(s):
    s = s.strip().lower()
    return int(s) if s.isdigit() else FANS.get(s, -1)


def resolve_mode(s):
    s = s.strip().lower()
    return int(s) if s.isdigit() else MODES.get(s, -1)


def send_command(target, power, temp, fan, mode):
    proto_int, model_int = resolve_target(str(target))
    fan_int = resolve_fan(str(fan))
    mode_int = resolve_mode(str(mode))
    cmd = f"{proto_int},{model_int},{power},{temp},{fan_int},{mode_int}\n"

    # Pretty name
    name = next((k for k, v in TARGETS.items()
                 if v[0] == proto_int and v[1] == model_int and "[" not in k),
                next((k for k, v in TARGETS.items()
                      if v[0] == proto_int and v[1] == model_int), str(proto_int)))
    desc = TARGETS.get(name, (0, 0, ""))[2] if name in TARGETS else ""
    fan_name = next((k for k, v in FANS.items() if v == fan_int), str(fan_int))
    mode_name = next((k for k, v in MODES.items() if v == mode_int), str(mode_int))

    print(f"-> {name} ({desc})  power={power} temp={temp} "
          f"fan={fan_name} mode={mode_name}")
    print(f"   wire: {cmd.strip()}")
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.settimeout(5)
        s.connect((HOST, PORT))
        s.sendall(cmd.encode())
        resp = s.recv(256).decode().strip()
        print(f"<- {resp}")


def list_targets(filter_str=None):
    print("Available targets:")
    prev_proto = None
    for name, (proto, model, desc) in sorted(TARGETS.items(), key=lambda x: (x[1][0], x[1][1])):
        if filter_str and filter_str.upper() not in name:
            continue
        if proto != prev_proto:
            print()
            prev_proto = proto
        tag = f"[proto={proto} model={model}]"
        print(f"  {name:<30s} {tag:<22s} {desc}")


def interactive():
    print(f"IR Remote  --  {HOST}:{PORT}")
    print(f"Type 'list' to see all targets, 'list XXX' to filter")
    print(f"Fan: auto/min/low/med/high/max    Mode: auto/cool/heat/dry/fan")
    print()

    while True:
        try:
            target = input("target [SAMSUNG_AC]: ").strip() or "SAMSUNG_AC"
            if target.lower().startswith("list"):
                parts = target.split(None, 1)
                list_targets(parts[1] if len(parts) > 1 else None)
                continue
            if target.lower() in ("quit", "exit", "q"):
                break
            power = input("power (0/1) [1]: ").strip() or "1"
            temp  = input("temp (16-30) [24]: ").strip() or "24"
            fan   = input("fan [auto]: ").strip() or "auto"
            mode  = input("mode [cool]: ").strip() or "cool"
            send_command(target, power, temp, fan, mode)
            print()
        except ValueError as e:
            print(f"  Error: {e}\n")
        except (KeyboardInterrupt, EOFError):
            print("\nBye")
            break


if __name__ == "__main__":
    if len(sys.argv) >= 2 and sys.argv[1] == "list":
        list_targets(sys.argv[2] if len(sys.argv) > 2 else None)
    elif len(sys.argv) == 6:
        # target power temp fan mode
        send_command(*sys.argv[1:])
    elif len(sys.argv) == 1:
        interactive()
    else:
        print(f"Usage:")
        print(f"  {sys.argv[0]}                              interactive mode")
        print(f"  {sys.argv[0]} TARGET power temp fan mode   one-shot")
        print(f"  {sys.argv[0]} list [filter]                list targets")
        print()
        print(f"Examples:")
        print(f"  {sys.argv[0]} SAMSUNG_AC 1 24 auto cool")
        print(f"  {sys.argv[0]} LG2[AKB74955603] 1 22 high heat")
        print(f"  {sys.argv[0]} GREE[YBOFB] 1 26 med cool")
        print(f"  {sys.argv[0]} list LG")
        sys.exit(1)
