// Copyright 2019 - David Conran (@crankyoldgit)
// The default text to use throughout the library.
// The library will use this text if no locale (_IR_LOCALE_) is set or if
// the locale doesn't define particular values.
// If they are defined, this file should NOT override them.
//
// This file should contain a #define for every translateable/locale dependant
// string used by the library. Language specific files don't have to include
// everything.
//
// NOTE: ASCII/UTF-8 characters only. Unicode is NOT supported.
//
// The defaults are English (AU) / en-AU. Australia (AU) is pretty much the same
// as English (UK) for this libraries use case.
#ifndef LOCALE_DEFAULTS_H_
#define LOCALE_DEFAULTS_H_

#ifndef D_STR_UNKNOWN
#define D_STR_UNKNOWN "UNKNOWN"
#endif
#ifndef D_STR_PROTOCOL
#define D_STR_PROTOCOL "Protocol"
#endif
#ifndef D_STR_POWER
#define D_STR_POWER "Power"
#endif
#ifndef D_STR_PREVIOUS
#define D_STR_PREVIOUS "Previous"
#endif
#ifndef D_STR_ON
#define D_STR_ON "On"
#endif
#ifndef D_STR_1
#define D_STR_1 "1"
#endif
#ifndef D_STR_OFF
#define D_STR_OFF "Off"
#endif
#ifndef D_STR_0
#define D_STR_0 "0"
#endif
#ifndef D_STR_MODE
#define D_STR_MODE "Mode"
#endif
#ifndef D_STR_TOGGLE
#define D_STR_TOGGLE "Toggle"
#endif
#ifndef D_STR_TURBO
#define D_STR_TURBO "Turbo"
#endif
#ifndef D_STR_SUPER
#define D_STR_SUPER "Super"
#endif
#ifndef D_STR_SLEEP
#define D_STR_SLEEP "Sleep"
#endif
#ifndef D_STR_LIGHT
#define D_STR_LIGHT "Light"
#endif
#ifndef D_STR_POWERFUL
#define D_STR_POWERFUL "Powerful"
#endif
#ifndef D_STR_QUIET
#define D_STR_QUIET "Quiet"
#endif
#ifndef D_STR_ECONO
#define D_STR_ECONO "Econo"
#endif
#ifndef D_STR_SWING
#define D_STR_SWING "Swing"
#endif
#ifndef D_STR_SWINGH
#define D_STR_SWINGH D_STR_SWING"(H)"
#endif
#ifndef D_STR_SWINGV
#define D_STR_SWINGV D_STR_SWING"(V)"
#endif
#ifndef D_STR_BEEP
#define D_STR_BEEP "Beep"
#endif
#ifndef D_STR_MOULD
#define D_STR_MOULD "Mould"
#endif
#ifndef D_STR_CLEAN
#define D_STR_CLEAN "Clean"
#endif
#ifndef D_STR_PURIFY
#define D_STR_PURIFY "Purify"
#endif
#ifndef D_STR_TIMER
#define D_STR_TIMER "Timer"
#endif
#ifndef D_STR_ONTIMER
#define D_STR_ONTIMER D_STR_ON " " D_STR_TIMER
#endif
#ifndef D_STR_OFFTIMER
#define D_STR_OFFTIMER D_STR_OFF " " D_STR_TIMER
#endif
#ifndef D_STR_TIMERMODE
#define D_STR_TIMERMODE D_STR_TIMER " " D_STR_MODE
#endif
#ifndef D_STR_CLOCK
#define D_STR_CLOCK "Clock"
#endif
#ifndef D_STR_COMMAND
#define D_STR_COMMAND "Command"
#endif
#ifndef D_STR_XFAN
#define D_STR_XFAN "XFan"
#endif
#ifndef D_STR_HEALTH
#define D_STR_HEALTH "Health"
#endif
#ifndef D_STR_MODEL
#define D_STR_MODEL "Model"
#endif
#ifndef D_STR_TEMP
#define D_STR_TEMP "Temp"
#endif
#ifndef D_STR_IFEEL
#define D_STR_IFEEL "IFeel"
#endif
#ifndef D_STR_ISEE
#define D_STR_ISEE "ISee"
#endif
#ifndef D_STR_HUMID
#define D_STR_HUMID "Humid"
#endif
#ifndef D_STR_SAVE
#define D_STR_SAVE "Save"
#endif
#ifndef D_STR_EYE
#define D_STR_EYE "Eye"
#endif
#ifndef D_STR_FOLLOW
#define D_STR_FOLLOW "Follow"
#endif
#ifndef D_STR_ION
#define D_STR_ION "Ion"
#endif
#ifndef D_STR_FRESH
#define D_STR_FRESH "Fresh"
#endif
#ifndef D_STR_HOLD
#define D_STR_HOLD "Hold"
#endif
#ifndef D_STR_8C_HEAT
#define D_STR_8C_HEAT "8C " D_STR_HEAT
#endif
#ifndef D_STR_10C_HEAT
#define D_STR_10C_HEAT "10C " D_STR_HEAT
#endif
#ifndef D_STR_BUTTON
#define D_STR_BUTTON "Button"
#endif
#ifndef D_STR_NIGHT
#define D_STR_NIGHT "Night"
#endif
#ifndef D_STR_SILENT
#define D_STR_SILENT "Silent"
#endif
#ifndef D_STR_FILTER
#define D_STR_FILTER "Filter"
#endif
#ifndef D_STR_3D
#define D_STR_3D "3D"
#endif
#ifndef D_STR_CELSIUS
#define D_STR_CELSIUS "Celsius"
#endif
#ifndef D_STR_FAHRENHEIT
#define D_STR_FAHRENHEIT "Fahrenheit"
#endif
#ifndef D_STR_CELSIUS_FAHRENHEIT
#define D_STR_CELSIUS_FAHRENHEIT D_STR_CELSIUS "/" D_STR_FAHRENHEIT
#endif
#ifndef D_STR_UP
#define D_STR_UP "Up"
#endif
#ifndef D_STR_TEMPUP
#define D_STR_TEMPUP D_STR_TEMP " " D_STR_UP
#endif
#ifndef D_STR_DOWN
#define D_STR_DOWN "Down"
#endif
#ifndef D_STR_TEMPDOWN
#define D_STR_TEMPDOWN D_STR_TEMP " " D_STR_DOWN
#endif
#ifndef D_STR_CHANGE
#define D_STR_CHANGE "Change"
#endif
#ifndef D_STR_START
#define D_STR_START "Start"
#endif
#ifndef D_STR_STOP
#define D_STR_STOP "Stop"
#endif
#ifndef D_STR_MOVE
#define D_STR_MOVE "Move"
#endif
#ifndef D_STR_SET
#define D_STR_SET "Set"
#endif
#ifndef D_STR_CANCEL
#define D_STR_CANCEL "Cancel"
#endif
#ifndef D_STR_COMFORT
#define D_STR_COMFORT "Comfort"
#endif
#ifndef D_STR_SENSOR
#define D_STR_SENSOR "Sensor"
#endif
#ifndef D_STR_ABSENSEDETECT
#define D_STR_ABSENSEDETECT "Absense detect"
#endif
#ifndef D_STR_DIRECT
#define D_STR_DIRECT "Direct"
#endif
#ifndef D_STR_INDIRECT
#define D_STR_INDIRECT "Indirect"
#endif
#ifndef D_STR_DIRECTINDIRECTMODE
#define D_STR_DIRECTINDIRECTMODE D_STR_DIRECT " / " \
D_STR_INDIRECT " " D_STR_MODE
#endif
#ifndef D_STR_DISPLAY
#define D_STR_DISPLAY "Display"
#endif
#ifndef D_STR_WEEKLY
#define D_STR_WEEKLY "Weekly"
#endif
#ifndef D_STR_WEEKLYTIMER
#define D_STR_WEEKLYTIMER D_STR_WEEKLY " " D_STR_TIMER
#endif
#ifndef D_STR_WIFI
#define D_STR_WIFI "WiFi"
#endif
#ifndef D_STR_LAST
#define D_STR_LAST "Last"
#endif
#ifndef D_STR_FAST
#define D_STR_FAST "Fast"
#endif
#ifndef D_STR_SLOW
#define D_STR_SLOW "Slow"
#endif
#ifndef D_STR_AIRFLOW
#define D_STR_AIRFLOW "Air Flow"
#endif
#ifndef D_STR_STEP
#define D_STR_STEP "Step"
#endif
#ifndef D_STR_NA
#define D_STR_NA "N/A"
#endif
#ifndef D_STR_INSIDE
#define D_STR_INSIDE "Inside"
#endif
#ifndef D_STR_OUTSIDE
#define D_STR_OUTSIDE "Outside"
#endif
#ifndef D_STR_LOUD
#define D_STR_LOUD "Loud"
#endif
#ifndef D_STR_UPPER
#define D_STR_UPPER "Upper"
#endif
#ifndef D_STR_LOWER
#define D_STR_LOWER "Lower"
#endif
#ifndef D_STR_BREEZE
#define D_STR_BREEZE "Breeze"
#endif
#ifndef D_STR_CIRCULATE
#define D_STR_CIRCULATE "Circulate"
#endif
#ifndef D_STR_CEILING
#define D_STR_CEILING "Ceiling"
#endif
#ifndef D_STR_WALL
#define D_STR_WALL "Wall"
#endif
#ifndef D_STR_ROOM
#define D_STR_ROOM "Room"
#endif
#ifndef D_STR_6THSENSE
#define D_STR_6THSENSE "6th Sense"
#endif
#ifndef D_STR_ZONEFOLLOW
#define D_STR_ZONEFOLLOW "Zone Follow"
#endif
#ifndef D_STR_FIXED
#define D_STR_FIXED "Fixed"
#endif
#ifndef D_STR_TYPE
#define D_STR_TYPE "Type"
#endif
#ifndef D_STR_SPECIAL
#define D_STR_SPECIAL "Special"
#endif
#ifndef D_STR_RECYCLE
#define D_STR_RECYCLE "Recycle"
#endif
#ifndef D_STR_ID
#define D_STR_ID "Id"
#endif
#ifndef D_STR_VANE
#define D_STR_VANE "Vane"
#endif
#ifndef D_STR_LOCK
#define D_STR_LOCK "Lock"
#endif

#ifndef D_STR_AUTO
#define D_STR_AUTO "Auto"
#endif
#ifndef D_STR_AUTOMATIC
#define D_STR_AUTOMATIC "Automatic"
#endif
#ifndef D_STR_MANUAL
#define D_STR_MANUAL "Manual"
#endif
#ifndef D_STR_COOL
#define D_STR_COOL "Cool"
#endif
#ifndef D_STR_COOLING
#define D_STR_COOLING "Cooling"
#endif
#ifndef D_STR_HEAT
#define D_STR_HEAT "Heat"
#endif
#ifndef D_STR_HEATING
#define D_STR_HEATING "Heating"
#endif
#ifndef D_STR_FAN
#define D_STR_FAN "Fan"
#endif
#ifndef D_STR_FANONLY
#define D_STR_FANONLY "fan-only"
#endif
#ifndef D_STR_FAN_ONLY
#define D_STR_FAN_ONLY "fan_only"
#endif
#ifndef D_STR_ONLY
#define D_STR_ONLY "Only"
#endif
#ifndef D_STR_FANSPACEONLY
#define D_STR_FANSPACEONLY D_STR_FAN " " D_STR_ONLY
#endif
#ifndef D_STR_FANONLYNOSPACE
#define D_STR_FANONLYNOSPACE D_STR_FAN D_STR_ONLY
#endif
#ifndef D_STR_DRY
#define D_STR_DRY "Dry"
#endif
#ifndef D_STR_DRYING
#define D_STR_DRYING "Drying"
#endif
#ifndef D_STR_DEHUMIDIFY
#define D_STR_DEHUMIDIFY "Dehumidify"
#endif

#ifndef D_STR_MAX
#define D_STR_MAX "Max"
#endif
#ifndef D_STR_MAXIMUM
#define D_STR_MAXIMUM "Maximum"
#endif
#ifndef D_STR_MIN
#define D_STR_MIN "Min"
#endif
#ifndef D_STR_MINIMUM
#define D_STR_MINIMUM "Minimum"
#endif
#ifndef D_STR_MED
#define D_STR_MED "Med"
#endif
#ifndef D_STR_MEDIUM
#define D_STR_MEDIUM "Medium"
#endif

#ifndef D_STR_HIGHEST
#define D_STR_HIGHEST "Highest"
#endif
#ifndef D_STR_HIGH
#define D_STR_HIGH "High"
#endif
#ifndef D_STR_HI
#define D_STR_HI "Hi"
#endif
#ifndef D_STR_MID
#define D_STR_MID "Mid"
#endif
#ifndef D_STR_MIDDLE
#define D_STR_MIDDLE "Middle"
#endif
#ifndef D_STR_LOW
#define D_STR_LOW "Low"
#endif
#ifndef D_STR_LO
#define D_STR_LO "Lo"
#endif
#ifndef D_STR_LOWEST
#define D_STR_LOWEST "Lowest"
#endif
#ifndef D_STR_RIGHT
#define D_STR_RIGHT "Right"
#endif
#ifndef D_STR_MAXRIGHT
#define D_STR_MAXRIGHT D_STR_MAX " " D_STR_RIGHT
#endif
#ifndef D_STR_MAXRIGHT_NOSPACE
#define D_STR_MAXRIGHT_NOSPACE D_STR_MAX D_STR_RIGHT
#endif
#ifndef D_STR_RIGHTMAX
#define D_STR_RIGHTMAX D_STR_RIGHT " " D_STR_MAX
#endif
#ifndef D_STR_RIGHTMAX_NOSPACE
#define D_STR_RIGHTMAX_NOSPACE D_STR_RIGHT D_STR_MAX
#endif
#ifndef D_STR_LEFT
#define D_STR_LEFT "Left"
#endif
#ifndef D_STR_MAXLEFT
#define D_STR_MAXLEFT D_STR_MAX " " D_STR_LEFT
#endif
#ifndef D_STR_MAXLEFT_NOSPACE
#define D_STR_MAXLEFT_NOSPACE D_STR_MAX D_STR_LEFT
#endif
#ifndef D_STR_LEFTMAX
#define D_STR_LEFTMAX D_STR_LEFT " " D_STR_MAX
#endif
#ifndef D_STR_LEFTMAX_NOSPACE
#define D_STR_LEFTMAX_NOSPACE D_STR_LEFT D_STR_MAX
#endif
#ifndef D_STR_WIDE
#define D_STR_WIDE "Wide"
#endif
#ifndef D_STR_CENTRE
#define D_STR_CENTRE "Centre"
#endif
#ifndef D_STR_TOP
#define D_STR_TOP "Top"
#endif
#ifndef D_STR_BOTTOM
#define D_STR_BOTTOM "Bottom"
#endif

#ifndef D_STR_ECONOTOGGLE
#define D_STR_ECONOTOGGLE D_STR_ECONO " " D_STR_TOGGLE
#endif
#ifndef D_STR_EYEAUTO
#define D_STR_EYEAUTO D_STR_EYE " " D_STR_AUTO
#endif
#ifndef D_STR_LIGHTTOGGLE
#define D_STR_LIGHTTOGGLE D_STR_LIGHT " " D_STR_TOGGLE
#endif
#ifndef D_STR_OUTSIDEQUIET
#define D_STR_OUTSIDEQUIET D_STR_OUTSIDE " " D_STR_QUIET
#endif
#ifndef D_STR_POWERTOGGLE
#define D_STR_POWERTOGGLE D_STR_POWER " " D_STR_TOGGLE
#endif
#ifndef D_STR_POWERBUTTON
#define D_STR_POWERBUTTON D_STR_POWER " " D_STR_BUTTON
#endif
#ifndef D_STR_PREVIOUSPOWER
#define D_STR_PREVIOUSPOWER D_STR_PREVIOUS " " D_STR_POWER
#endif
#ifndef D_STR_DISPLAYTEMP
#define D_STR_DISPLAYTEMP D_STR_DISPLAY " " D_STR_TEMP
#endif
#ifndef D_STR_SENSORTEMP
#define D_STR_SENSORTEMP D_STR_SENSOR " " D_STR_TEMP
#endif
#ifndef D_STR_SLEEP_TIMER
#define D_STR_SLEEP_TIMER D_STR_SLEEP " " D_STR_TIMER
#endif
#ifndef D_STR_SWINGVMODE
#define D_STR_SWINGVMODE D_STR_SWINGV " " D_STR_MODE
#endif
#ifndef D_STR_SWINGVTOGGLE
#define D_STR_SWINGVTOGGLE D_STR_SWINGV " " D_STR_TOGGLE
#endif
#ifndef D_STR_TURBOTOGGLE
#define D_STR_TURBOTOGGLE D_STR_TURBO " " D_STR_TOGGLE
#endif

#ifndef D_CHR_TIME_SEP
#define D_CHR_TIME_SEP ":"
#endif
#ifndef D_STR_SPACELBRACE
#define D_STR_SPACELBRACE " ("
#endif
#ifndef D_STR_COMMASPACE
#define D_STR_COMMASPACE ", "
#endif
#ifndef D_STR_COLONSPACE
#define D_STR_COLONSPACE ": "
#endif
#ifndef D_STR_DASH
#define D_STR_DASH "-"
#endif

#ifndef D_STR_DAY
#define D_STR_DAY "Day"
#endif
#ifndef D_STR_DAYS
#define D_STR_DAYS D_STR_DAY "s"
#endif
#ifndef D_STR_HOUR
#define D_STR_HOUR "Hour"
#endif
#ifndef D_STR_HOURS
#define D_STR_HOURS D_STR_HOUR "s"
#endif
#ifndef D_STR_MINUTE
#define D_STR_MINUTE "Minute"
#endif
#ifndef D_STR_MINUTES
#define D_STR_MINUTES D_STR_MINUTE "s"
#endif
#ifndef D_STR_SECOND
#define D_STR_SECOND "Second"
#endif
#ifndef D_STR_SECONDS
#define D_STR_SECONDS D_STR_SECOND "s"
#endif
#ifndef D_STR_NOW
#define D_STR_NOW "Now"
#endif
#ifndef D_STR_THREELETTERDAYS
#define D_STR_THREELETTERDAYS "SunMonTueWedThuFriSat"
#endif

#ifndef D_STR_YES
#define D_STR_YES "Yes"
#endif
#ifndef D_STR_NO
#define D_STR_NO "No"
#endif
#ifndef D_STR_TRUE
#define D_STR_TRUE "True"
#endif
#ifndef D_STR_FALSE
#define D_STR_FALSE "False"
#endif

#ifndef D_STR_REPEAT
#define D_STR_REPEAT "Repeat"
#endif
#ifndef D_STR_CODE
#define D_STR_CODE "Code"
#endif
#ifndef D_STR_BITS
#define D_STR_BITS "Bits"
#endif

#ifndef D_STR_YAW1F
#define D_STR_YAW1F "YAW1F"
#endif
#ifndef D_STR_YBOFB
#define D_STR_YBOFB "YBOFB"
#endif
#ifndef D_STR_YX1FSF
#define D_STR_YX1FSF "YX1FSF"
#endif
#ifndef D_STR_V9014557_A
#define D_STR_V9014557_A "V9014557-A"
#endif
#ifndef D_STR_V9014557_B
#define D_STR_V9014557_B "V9014557-B"
#endif
#ifndef D_STR_RLT0541HTA_A
#define D_STR_RLT0541HTA_A "R-LT0541-HTA-A"
#endif
#ifndef D_STR_RLT0541HTA_B
#define D_STR_RLT0541HTA_B "R-LT0541-HTA-B"
#endif
#ifndef D_STR_ARRAH2E
#define D_STR_ARRAH2E "ARRAH2E"
#endif
#ifndef D_STR_ARDB1
#define D_STR_ARDB1 "ARDB1"
#endif
#ifndef D_STR_ARREB1E
#define D_STR_ARREB1E "ARREB1E"
#endif
#ifndef D_STR_ARJW2
#define D_STR_ARJW2 "ARJW2"
#endif
#ifndef D_STR_ARRY4
#define D_STR_ARRY4 "ARRY4"
#endif
#ifndef D_STR_ARREW4E
#define D_STR_ARREW4E "ARREW4E"
#endif
#ifndef D_STR_GE6711AR2853M
#define D_STR_GE6711AR2853M "GE6711AR2853M"
#endif
#ifndef D_STR_AKB75215403
#define D_STR_AKB75215403 "AKB75215403"
#endif
#ifndef D_STR_AKB74955603
#define D_STR_AKB74955603 "AKB74955603"
#endif
#ifndef D_STR_AKB73757604
#define D_STR_AKB73757604 "AKB73757604"
#endif
#ifndef D_STR_LG6711A20083V
#define D_STR_LG6711A20083V "LG6711A20083V"
#endif
#ifndef D_STR_KKG9AC1
#define D_STR_KKG9AC1 "KKG9AC1"
#endif
#ifndef D_STR_KKG29AC1
#define D_STR_KKG29AC1 "KKG29AC1"
#endif
#ifndef D_STR_LKE
#define D_STR_LKE "LKE"
#endif
#ifndef D_STR_NKE
#define D_STR_NKE "NKE"
#endif
#ifndef D_STR_DKE
#define D_STR_DKE "DKE"
#endif
#ifndef D_STR_PKR
#define D_STR_PKR "PKR"
#endif
#ifndef D_STR_JKE
#define D_STR_JKE "JKE"
#endif
#ifndef D_STR_CKP
#define D_STR_CKP "CKP"
#endif
#ifndef D_STR_RKR
#define D_STR_RKR "RKR"
#endif
#ifndef D_STR_PANASONICLKE
#define D_STR_PANASONICLKE "PANASONICLKE"
#endif
#ifndef D_STR_PANASONICNKE
#define D_STR_PANASONICNKE "PANASONICNKE"
#endif
#ifndef D_STR_PANASONICDKE
#define D_STR_PANASONICDKE "PANASONICDKE"
#endif
#ifndef D_STR_PANASONICPKR
#define D_STR_PANASONICPKR "PANASONICPKR"
#endif
#ifndef D_STR_PANASONICJKE
#define D_STR_PANASONICJKE "PANASONICJKE"
#endif
#ifndef D_STR_PANASONICCKP
#define D_STR_PANASONICCKP "PANASONICCKP"
#endif
#ifndef D_STR_PANASONICRKR
#define D_STR_PANASONICRKR "PANASONICRKR"
#endif
#ifndef D_STR_A907
#define D_STR_A907 "A907"
#endif
#ifndef D_STR_A705
#define D_STR_A705 "A705"
#endif
#ifndef D_STR_A903
#define D_STR_A903 "A903"
#endif
#ifndef D_STR_TAC09CHSD
#define D_STR_TAC09CHSD "TAC09CHSD"
#endif
#ifndef D_STR_GZ055BE1
#define D_STR_GZ055BE1 "GZ055BE1"
#endif
#ifndef D_STR_122LZF
#define D_STR_122LZF "122LZF"
#endif
#ifndef D_STR_DG11J13A
#define D_STR_DG11J13A "DG11J13A"
#endif
#ifndef D_STR_DG11J104
#define D_STR_DG11J104 "DG11J104"
#endif
#ifndef D_STR_DG11J191
#define D_STR_DG11J191 "DG11J191"
#endif

#ifndef D_STR_AIRTON
#define D_STR_AIRTON "AIRTON"
#endif
#ifndef D_STR_AIRWELL
#define D_STR_AIRWELL "AIRWELL"
#endif
#ifndef D_STR_AIWA_RC_T501
#define D_STR_AIWA_RC_T501 "AIWA_RC_T501"
#endif
#ifndef D_STR_AMCOR
#define D_STR_AMCOR "AMCOR"
#endif
#ifndef D_STR_ARGO
#define D_STR_ARGO "ARGO"
#endif
#ifndef D_STR_ARRIS
#define D_STR_ARRIS "ARRIS"
#endif
#ifndef D_STR_BOSCH
#define D_STR_BOSCH "BOSCH"
#endif
#ifndef D_STR_BOSCH144
#define D_STR_BOSCH144 D_STR_BOSCH "144"
#endif
#ifndef D_STR_BOSE
#define D_STR_BOSE "BOSE"
#endif
#ifndef D_STR_CARRIER_AC
#define D_STR_CARRIER_AC "CARRIER_AC"
#endif
#ifndef D_STR_CARRIER_AC40
#define D_STR_CARRIER_AC40 D_STR_CARRIER_AC "40"
#endif
#ifndef D_STR_CARRIER_AC64
#define D_STR_CARRIER_AC64 D_STR_CARRIER_AC "64"
#endif
#ifndef D_STR_CARRIER_AC128
#define D_STR_CARRIER_AC128 D_STR_CARRIER_AC "128"
#endif
#ifndef D_STR_CLIMABUTLER
#define D_STR_CLIMABUTLER "CLIMABUTLER"
#endif
#ifndef D_STR_COOLIX
#define D_STR_COOLIX "COOLIX"
#endif
#ifndef D_STR_COOLIX48
#define D_STR_COOLIX48 D_STR_COOLIX "48"
#endif
#ifndef D_STR_CORONA_AC
#define D_STR_CORONA_AC "CORONA_AC"
#endif
#ifndef D_STR_DAIKIN
#define D_STR_DAIKIN "DAIKIN"
#endif
#ifndef D_STR_DAIKIN128
#define D_STR_DAIKIN128 D_STR_DAIKIN "128"
#endif
#ifndef D_STR_DAIKIN152
#define D_STR_DAIKIN152 D_STR_DAIKIN "152"
#endif
#ifndef D_STR_DAIKIN160
#define D_STR_DAIKIN160 D_STR_DAIKIN "160"
#endif
#ifndef D_STR_DAIKIN176
#define D_STR_DAIKIN176 D_STR_DAIKIN "176"
#endif
#ifndef D_STR_DAIKIN2
#define D_STR_DAIKIN2 D_STR_DAIKIN "2"
#endif
#ifndef D_STR_DAIKIN200
#define D_STR_DAIKIN200 D_STR_DAIKIN "200"
#endif
#ifndef D_STR_DAIKIN216
#define D_STR_DAIKIN216 D_STR_DAIKIN "216"
#endif
#ifndef D_STR_DAIKIN312
#define D_STR_DAIKIN312 D_STR_DAIKIN "312"
#endif
#ifndef D_STR_DAIKIN64
#define D_STR_DAIKIN64 D_STR_DAIKIN "64"
#endif
#ifndef D_STR_DELONGHI_AC
#define D_STR_DELONGHI_AC "DELONGHI_AC"
#endif
#ifndef D_STR_DENON
#define D_STR_DENON "DENON"
#endif
#ifndef D_STR_DISH
#define D_STR_DISH "DISH"
#endif
#ifndef D_STR_DOSHISHA
#define D_STR_DOSHISHA "DOSHISHA"
#endif
#ifndef D_STR_ECOCLIM
#define D_STR_ECOCLIM "ECOCLIM"
#endif
#ifndef D_STR_ELECTRA_AC
#define D_STR_ELECTRA_AC "ELECTRA_AC"
#endif
#ifndef D_STR_ELITESCREENS
#define D_STR_ELITESCREENS "ELITESCREENS"
#endif
#ifndef D_STR_EPSON
#define D_STR_EPSON "EPSON"
#endif
#ifndef D_STR_FUJITSU_AC
#define D_STR_FUJITSU_AC "FUJITSU_AC"
#endif
#ifndef D_STR_GICABLE
#define D_STR_GICABLE "GICABLE"
#endif
#ifndef D_STR_GLOBALCACHE
#define D_STR_GLOBALCACHE "GLOBALCACHE"
#endif
#ifndef D_STR_GOODWEATHER
#define D_STR_GOODWEATHER "GOODWEATHER"
#endif
#ifndef D_STR_GREE
#define D_STR_GREE "GREE"
#endif
#ifndef D_STR_HAIER_AC
#define D_STR_HAIER_AC "HAIER_AC"
#endif
#ifndef D_STR_HAIER_AC_YRW02
#define D_STR_HAIER_AC_YRW02 D_STR_HAIER_AC "_YRW02"
#endif
#ifndef D_STR_HAIER_AC160
#define D_STR_HAIER_AC160 D_STR_HAIER_AC "160"
#endif
#ifndef D_STR_HAIER_AC176
#define D_STR_HAIER_AC176 D_STR_HAIER_AC "176"
#endif
#ifndef D_STR_HITACHI_AC
#define D_STR_HITACHI_AC "HITACHI_AC"
#endif
#ifndef D_STR_HITACHI_AC1
#define D_STR_HITACHI_AC1 D_STR_HITACHI_AC "1"
#endif
#ifndef D_STR_HITACHI_AC2
#define D_STR_HITACHI_AC2 D_STR_HITACHI_AC "2"
#endif
#ifndef D_STR_HITACHI_AC3
#define D_STR_HITACHI_AC3 D_STR_HITACHI_AC "3"
#endif
#ifndef D_STR_HITACHI_AC264
#define D_STR_HITACHI_AC264 D_STR_HITACHI_AC "264"
#endif
#ifndef D_STR_HITACHI_AC296
#define D_STR_HITACHI_AC296 D_STR_HITACHI_AC "296"
#endif
#ifndef D_STR_HITACHI_AC344
#define D_STR_HITACHI_AC344 D_STR_HITACHI_AC "344"
#endif
#ifndef D_STR_HITACHI_AC424
#define D_STR_HITACHI_AC424 D_STR_HITACHI_AC "424"
#endif
#ifndef D_STR_INAX
#define D_STR_INAX "INAX"
#endif
#ifndef D_STR_JVC
#define D_STR_JVC "JVC"
#endif
#ifndef D_STR_KELON
#define D_STR_KELON "KELON"
#endif
#ifndef D_STR_KELON168
#define D_STR_KELON168 D_STR_KELON "168"
#endif
#ifndef D_STR_KELVINATOR
#define D_STR_KELVINATOR "KELVINATOR"
#endif
#ifndef D_STR_LASERTAG
#define D_STR_LASERTAG "LASERTAG"
#endif
#ifndef D_STR_LEGOPF
#define D_STR_LEGOPF "LEGOPF"
#endif
#ifndef D_STR_LG
#define D_STR_LG "LG"
#endif
#ifndef D_STR_LG2
#define D_STR_LG2 "LG2"
#endif
#ifndef D_STR_LUTRON
#define D_STR_LUTRON "LUTRON"
#endif
#ifndef D_STR_MAGIQUEST
#define D_STR_MAGIQUEST "MAGIQUEST"
#endif
#ifndef D_STR_METZ
#define D_STR_METZ "METZ"
#endif
#ifndef D_STR_MIDEA
#define D_STR_MIDEA "MIDEA"
#endif
#ifndef D_STR_MIDEA24
#define D_STR_MIDEA24 "MIDEA24"
#endif
#ifndef D_STR_MILESTAG2
#define D_STR_MILESTAG2 "MILESTAG2"
#endif
#ifndef D_STR_MIRAGE
#define D_STR_MIRAGE "MIRAGE"
#endif
#ifndef D_STR_MITSUBISHI
#define D_STR_MITSUBISHI "MITSUBISHI"
#endif
#ifndef D_STR_MITSUBISHI112
#define D_STR_MITSUBISHI112 "MITSUBISHI112"
#endif
#ifndef D_STR_MITSUBISHI136
#define D_STR_MITSUBISHI136 "MITSUBISHI136"
#endif
#ifndef D_STR_MITSUBISHI2
#define D_STR_MITSUBISHI2 "MITSUBISHI2"
#endif
#ifndef D_STR_MITSUBISHI_AC
#define D_STR_MITSUBISHI_AC "MITSUBISHI_AC"
#endif
#ifndef D_STR_MITSUBISHI_HEAVY_152
#define D_STR_MITSUBISHI_HEAVY_152 "MITSUBISHI_HEAVY_152"
#endif
#ifndef D_STR_MITSUBISHI_HEAVY_88
#define D_STR_MITSUBISHI_HEAVY_88 "MITSUBISHI_HEAVY_88"
#endif
#ifndef D_STR_MULTIBRACKETS
#define D_STR_MULTIBRACKETS "MULTIBRACKETS"
#endif
#ifndef D_STR_MWM
#define D_STR_MWM "MWM"
#endif
#ifndef D_STR_NEC
#define D_STR_NEC "NEC"
#endif
#ifndef D_STR_NEC_LIKE
#define D_STR_NEC_LIKE D_STR_NEC "_LIKE"
#endif
#ifndef D_STR_NEC_NON_STRICT
#define D_STR_NEC_NON_STRICT D_STR_NEC " (NON-STRICT)"
#endif
#ifndef D_STR_NEOCLIMA
#define D_STR_NEOCLIMA "NEOCLIMA"
#endif
#ifndef D_STR_NIKAI
#define D_STR_NIKAI "NIKAI"
#endif
#ifndef D_STR_PANASONIC
#define D_STR_PANASONIC "PANASONIC"
#endif
#ifndef D_STR_PANASONIC_AC
#define D_STR_PANASONIC_AC "PANASONIC_AC"
#endif
#ifndef D_STR_PANASONIC_AC32
#define D_STR_PANASONIC_AC32 D_STR_PANASONIC_AC"32"
#endif
#ifndef D_STR_PIONEER
#define D_STR_PIONEER "PIONEER"
#endif
#ifndef D_STR_PRONTO
#define D_STR_PRONTO "PRONTO"
#endif
#ifndef D_STR_RAW
#define D_STR_RAW "RAW"
#endif
#ifndef D_STR_RC5
#define D_STR_RC5 "RC5"
#endif
#ifndef D_STR_RC5X
#define D_STR_RC5X "RC5X"
#endif
#ifndef D_STR_RC6
#define D_STR_RC6 "RC6"
#endif
#ifndef D_STR_RCMM
#define D_STR_RCMM "RCMM"
#endif
#ifndef D_STR_RHOSS
#define D_STR_RHOSS "RHOSS"
#endif
#ifndef D_STR_SAMSUNG
#define D_STR_SAMSUNG "SAMSUNG"
#endif
#ifndef D_STR_SAMSUNG36
#define D_STR_SAMSUNG36 "SAMSUNG36"
#endif
#ifndef D_STR_SAMSUNG_AC
#define D_STR_SAMSUNG_AC "SAMSUNG_AC"
#endif
#ifndef D_STR_SANYO
#define D_STR_SANYO "SANYO"
#endif
#ifndef D_STR_SANYO_AC
#define D_STR_SANYO_AC D_STR_SANYO "_AC"
#endif
#ifndef D_STR_SANYO_AC88
#define D_STR_SANYO_AC88 D_STR_SANYO_AC "88"
#endif
#ifndef D_STR_SANYO_AC152
#define D_STR_SANYO_AC152 D_STR_SANYO_AC "152"
#endif
#ifndef D_STR_SANYO_LC7461
#define D_STR_SANYO_LC7461 D_STR_SANYO "_LC7461"
#endif
#ifndef D_STR_SHARP
#define D_STR_SHARP "SHARP"
#endif
#ifndef D_STR_SHARP_AC
#define D_STR_SHARP_AC "SHARP_AC"
#endif
#ifndef D_STR_SHERWOOD
#define D_STR_SHERWOOD "SHERWOOD"
#endif
#ifndef D_STR_SONY
#define D_STR_SONY "SONY"
#endif
#ifndef D_STR_SONY_38K
#define D_STR_SONY_38K "SONY_38K"
#endif
#ifndef D_STR_SYMPHONY
#define D_STR_SYMPHONY "SYMPHONY"
#endif
#ifndef D_STR_TCL96AC
#define D_STR_TCL96AC "TCL96AC"
#endif
#ifndef D_STR_TCL112AC
#define D_STR_TCL112AC "TCL112AC"
#endif
#ifndef D_STR_TECHNIBEL_AC
#define D_STR_TECHNIBEL_AC "TECHNIBEL_AC"
#endif
#ifndef D_STR_TECO
#define D_STR_TECO "TECO"
#endif
#ifndef D_STR_TEKNOPOINT
#define D_STR_TEKNOPOINT "TEKNOPOINT"
#endif
#ifndef D_STR_TOSHIBA_AC
#define D_STR_TOSHIBA_AC "TOSHIBA_AC"
#endif
#ifndef D_STR_TOTO
#define D_STR_TOTO "TOTO"
#endif
#ifndef D_STR_TRANSCOLD
#define D_STR_TRANSCOLD "TRANSCOLD"
#endif
#ifndef D_STR_TROTEC
#define D_STR_TROTEC "TROTEC"
#endif
#ifndef D_STR_TROTEC_3550
#define D_STR_TROTEC_3550 D_STR_TROTEC "_3550"
#endif
#ifndef D_STR_TRUMA
#define D_STR_TRUMA "TRUMA"
#endif
#ifndef D_STR_UNUSED
#define D_STR_UNUSED "UNUSED"
#endif
#ifndef D_STR_VESTEL_AC
#define D_STR_VESTEL_AC "VESTEL_AC"
#endif
#ifndef D_STR_VOLTAS
#define D_STR_VOLTAS "VOLTAS"
#endif
#ifndef D_STR_WHIRLPOOL_AC
#define D_STR_WHIRLPOOL_AC "WHIRLPOOL_AC"
#endif
#ifndef D_STR_WHYNTER
#define D_STR_WHYNTER "WHYNTER"
#endif
#ifndef D_STR_XMP
#define D_STR_XMP "XMP"
#endif
#ifndef D_STR_ZEPEAL
#define D_STR_ZEPEAL "ZEPEAL"
#endif

#ifndef D_STR_TIMESTAMP
#define D_STR_TIMESTAMP "Timestamp"
#endif
#ifndef D_STR_LIBRARY
#define D_STR_LIBRARY "Library"
#endif
#ifndef D_STR_MESGDESC
#define D_STR_MESGDESC "Mesg Desc."
#endif
#ifndef D_STR_TOLERANCE
#define D_STR_TOLERANCE "Tolerance"
#endif
#ifndef D_STR_IRRECVDUMP_STARTUP
#define D_STR_IRRECVDUMP_STARTUP \
    "IRrecvDump is now running and waiting for IR input on Pin %d"
#endif
#ifndef D_WARN_BUFFERFULL
#define D_WARN_BUFFERFULL \
    "WARNING: IR code is too big for buffer (>= %d). " \
    "This result shouldn't be trusted until this is resolved. " \
    "Edit & increase `kCaptureBufferSize`."
#endif

#endif
