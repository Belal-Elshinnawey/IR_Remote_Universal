#include "irtext.h"

const char* const kUnknownStr = D_STR_UNKNOWN;
const char* const kProtocolStr = D_STR_PROTOCOL;
const char* const kPowerStr = D_STR_POWER;
const char* const kOnStr = D_STR_ON;
const char* const kOffStr = D_STR_OFF;
const char* const k1Str = D_STR_1;
const char* const k0Str = D_STR_0;
const char* const kModeStr = D_STR_MODE;
const char* const kToggleStr = D_STR_TOGGLE;
const char* const kTurboStr = D_STR_TURBO;
const char* const kSuperStr = D_STR_SUPER;
const char* const kSleepStr = D_STR_SLEEP;
const char* const kLightStr = D_STR_LIGHT;
const char* const kPowerfulStr = D_STR_POWERFUL;
const char* const kQuietStr = D_STR_QUIET;
const char* const kEconoStr = D_STR_ECONO;
const char* const kSwingStr = D_STR_SWING;
const char* const kSwingHStr = D_STR_SWINGH;
const char* const kSwingVStr = D_STR_SWINGV;
const char* const kBeepStr = D_STR_BEEP;
const char* const kZoneFollowStr = D_STR_ZONEFOLLOW;
const char* const kFixedStr = D_STR_FIXED;
const char* const kMouldStr = D_STR_MOULD;
const char* const kCleanStr = D_STR_CLEAN;
const char* const kPurifyStr = D_STR_PURIFY;
const char* const kTimerStr = D_STR_TIMER;
const char* const kOnTimerStr = D_STR_ONTIMER;
const char* const kOffTimerStr = D_STR_OFFTIMER;
const char* const kTimerModeStr = D_STR_TIMERMODE;
const char* const kClockStr = D_STR_CLOCK;
const char* const kCommandStr = D_STR_COMMAND;
const char* const kXFanStr = D_STR_XFAN;
const char* const kHealthStr = D_STR_HEALTH;
const char* const kModelStr = D_STR_MODEL;
const char* const kTempStr = D_STR_TEMP;
const char* const kIFeelStr = D_STR_IFEEL;
const char* const kHumidStr = D_STR_HUMID;
const char* const kSaveStr = D_STR_SAVE;
const char* const kEyeStr = D_STR_EYE;
const char* const kFollowStr = D_STR_FOLLOW;
const char* const kIonStr = D_STR_ION;
const char* const kFreshStr = D_STR_FRESH;
const char* const kHoldStr = D_STR_HOLD;
const char* const kButtonStr = D_STR_BUTTON;
const char* const k8CHeatStr = D_STR_8C_HEAT;
const char* const k10CHeatStr = D_STR_10C_HEAT;
const char* const kISeeStr = D_STR_ISEE;
const char* const kAbsenseDetectStr = D_STR_ABSENSEDETECT;
const char* const kDirectIndirectModeStr = D_STR_DIRECTINDIRECTMODE;
const char* const kDirectStr = D_STR_DIRECT;
const char* const kIndirectStr = D_STR_INDIRECT;
const char* const kNightStr = D_STR_NIGHT;
const char* const kSilentStr = D_STR_SILENT;
const char* const kFilterStr = D_STR_FILTER;
const char* const k3DStr = D_STR_3D;
const char* const kCelsiusStr = D_STR_CELSIUS;
const char* const kCelsiusFahrenheitStr = D_STR_CELSIUS_FAHRENHEIT;
const char* const kTempUpStr = D_STR_TEMPUP;
const char* const kTempDownStr = D_STR_TEMPDOWN;
const char* const kStartStr = D_STR_START;
const char* const kStopStr = D_STR_STOP;
const char* const kMoveStr = D_STR_MOVE;
const char* const kSetStr = D_STR_SET;
const char* const kCancelStr = D_STR_CANCEL;
const char* const kUpStr = D_STR_UP;
const char* const kDownStr = D_STR_DOWN;
const char* const kChangeStr = D_STR_CHANGE;
const char* const kComfortStr = D_STR_COMFORT;
const char* const kSensorStr = D_STR_SENSOR;
const char* const kWeeklyTimerStr = D_STR_WEEKLYTIMER;
const char* const kWifiStr = D_STR_WIFI;
const char* const kLastStr = D_STR_LAST;
const char* const kFastStr = D_STR_FAST;
const char* const kSlowStr = D_STR_SLOW;
const char* const kAirFlowStr = D_STR_AIRFLOW;
const char* const kStepStr = D_STR_STEP;
const char* const kNAStr = D_STR_NA;
const char* const kInsideStr = D_STR_INSIDE;
const char* const kOutsideStr = D_STR_OUTSIDE;
const char* const kLoudStr = D_STR_LOUD;
const char* const kLowerStr = D_STR_LOWER;
const char* const kUpperStr = D_STR_UPPER;
const char* const kBreezeStr = D_STR_BREEZE;
const char* const kCirculateStr = D_STR_CIRCULATE;
const char* const kCeilingStr = D_STR_CEILING;
const char* const kWallStr = D_STR_WALL;
const char* const kRoomStr = D_STR_ROOM;
const char* const k6thSenseStr = D_STR_6THSENSE;
const char* const kTypeStr = D_STR_TYPE;
const char* const kSpecialStr = D_STR_SPECIAL;
const char* const kIdStr = D_STR_ID;
const char* const kVaneStr = D_STR_VANE;
const char* const kLockStr = D_STR_LOCK;
const char* const kAutoStr = D_STR_AUTO;
const char* const kAutomaticStr = D_STR_AUTOMATIC;
const char* const kManualStr = D_STR_MANUAL;
const char* const kCoolStr = D_STR_COOL;
const char* const kHeatStr = D_STR_HEAT;
const char* const kHeatingStr = D_STR_HEATING;
const char* const kDryStr = D_STR_DRY;
const char* const kDryingStr = D_STR_DRYING;
const char* const kDehumidifyStr = D_STR_DEHUMIDIFY;
const char* const kFanStr = D_STR_FAN;

const char* const kFanOnlyStr = D_STR_FANONLY;
const char* const kFan_OnlyStr = D_STR_FAN_ONLY;
const char* const kFanOnlyWithSpaceStr = D_STR_FANSPACEONLY;
const char* const kFanOnlyNoSpaceStr = D_STR_FANONLYNOSPACE;
const char* const kRecycleStr = D_STR_RECYCLE;
const char* const kMaxStr = D_STR_MAX;
const char* const kMaximumStr = D_STR_MAXIMUM;
const char* const kMinStr = D_STR_MIN;
const char* const kMinimumStr = D_STR_MINIMUM;
const char* const kMedStr = D_STR_MED;
const char* const kMediumStr = D_STR_MEDIUM;
const char* const kHighestStr = D_STR_HIGHEST;
const char* const kHighStr = D_STR_HIGH;
const char* const kHiStr = D_STR_HI;
const char* const kMidStr = D_STR_MID;
const char* const kMiddleStr = D_STR_MIDDLE;
const char* const kLowStr = D_STR_LOW;
const char* const kLoStr = D_STR_LO;
const char* const kLowestStr = D_STR_LOWEST;
const char* const kMaxRightStr = D_STR_MAXRIGHT;
const char* const kMaxRightNoSpaceStr = D_STR_MAXRIGHT_NOSPACE;
const char* const kRightMaxStr = D_STR_RIGHTMAX;
const char* const kRightMaxNoSpaceStr = D_STR_RIGHTMAX_NOSPACE;
const char* const kRightStr = D_STR_RIGHT;
const char* const kLeftStr = D_STR_LEFT;
const char* const kMaxLeftStr = D_STR_MAXLEFT;
const char* const kMaxLeftNoSpaceStr = D_STR_MAXLEFT_NOSPACE;
const char* const kLeftMaxStr = D_STR_LEFTMAX;
const char* const kLeftMaxNoSpaceStr = D_STR_LEFTMAX_NOSPACE;
const char* const kWideStr = D_STR_WIDE;
const char* const kCentreStr = D_STR_CENTRE;
const char* const kTopStr = D_STR_TOP;
const char* const kBottomStr = D_STR_BOTTOM;

const char* const kEconoToggleStr = D_STR_ECONOTOGGLE;
const char* const kEyeAutoStr = D_STR_EYEAUTO;
const char* const kLightToggleStr = D_STR_LIGHTTOGGLE;
const char* const kOutsideQuietStr = D_STR_OUTSIDEQUIET;
const char* const kPowerToggleStr = D_STR_POWERTOGGLE;
const char* const kPowerButtonStr = D_STR_POWERBUTTON;
const char* const kPreviousPowerStr = D_STR_PREVIOUSPOWER;
const char* const kDisplayTempStr = D_STR_DISPLAYTEMP;
const char* const kSensorTempStr = D_STR_SENSORTEMP;
const char* const kSleepTimerStr = D_STR_SLEEP_TIMER;
const char* const kSwingVModeStr = D_STR_SWINGVMODE;
const char* const kSwingVToggleStr = D_STR_SWINGVTOGGLE;
const char* const kTurboToggleStr = D_STR_TURBOTOGGLE;

const char* kTimeSep = D_CHR_TIME_SEP;
const char* const kSpaceLBraceStr = D_STR_SPACELBRACE;
const char* const kCommaSpaceStr = D_STR_COMMASPACE;
const char* const kColonSpaceStr = D_STR_COLONSPACE;
const char* const kDashStr = D_STR_DASH;

const char* const kDayStr = D_STR_DAY;
const char* const kDaysStr = D_STR_DAYS;
const char* const kHourStr = D_STR_HOUR;
const char* const kHoursStr = D_STR_HOURS;
const char* const kMinuteStr = D_STR_MINUTE;
const char* const kMinutesStr = D_STR_MINUTES;
const char* const kSecondStr = D_STR_SECOND;
const char* const kSecondsStr = D_STR_SECONDS;
const char* const kNowStr = D_STR_NOW;
const char* const kThreeLetterDayOfWeekStr = D_STR_THREELETTERDAYS;
const char* const kYesStr = D_STR_YES;
const char* const kNoStr = D_STR_NO;
const char* const kTrueStr = D_STR_TRUE;
const char* const kFalseStr = D_STR_FALSE;
const char* const kRepeatStr = D_STR_REPEAT;
const char* const kCodeStr = D_STR_CODE;
const char* const kBitsStr = D_STR_BITS;

const char* const kYaw1fStr = D_STR_YAW1F;
const char* const kYbofbStr = D_STR_YBOFB;
const char* const kYx1fsfStr = D_STR_YX1FSF;
const char* const kV9014557AStr = D_STR_V9014557_A;
const char* const kV9014557BStr = D_STR_V9014557_B;
const char* const kRlt0541htaaStr = D_STR_RLT0541HTA_A;
const char* const kRlt0541htabStr = D_STR_RLT0541HTA_B;
const char* const kArrah2eStr = D_STR_ARRAH2E;
const char* const kArdb1Str = D_STR_ARDB1;
const char* const kArreb1eStr = D_STR_ARREB1E;
const char* const kArjw2Str = D_STR_ARJW2;
const char* const kArry4Str = D_STR_ARRY4;
const char* const kArrew4eStr = D_STR_ARREW4E;
const char* const kGe6711ar2853mStr = D_STR_GE6711AR2853M;
const char* const kAkb75215403Str = D_STR_AKB75215403;
const char* const kAkb74955603Str = D_STR_AKB74955603;
const char* const kAkb73757604Str = D_STR_AKB73757604;
const char* const kLg6711a20083vStr = D_STR_LG6711A20083V;
const char* const kKkg9ac1Str = D_STR_KKG9AC1;
const char* const kKkg29ac1Str = D_STR_KKG29AC1;
const char* const kLkeStr = D_STR_LKE;
const char* const kNkeStr = D_STR_NKE;
const char* const kDkeStr = D_STR_DKE;
const char* const kPkrStr = D_STR_PKR;
const char* const kJkeStr = D_STR_JKE;
const char* const kCkpStr = D_STR_CKP;
const char* const kRkrStr = D_STR_RKR;
const char* const kPanasonicLkeStr = D_STR_PANASONICLKE;
const char* const kPanasonicNkeStr = D_STR_PANASONICNKE;
const char* const kPanasonicDkeStr = D_STR_PANASONICDKE;
const char* const kPanasonicPkrStr = D_STR_PANASONICPKR;
const char* const kPanasonicJkeStr = D_STR_PANASONICJKE;
const char* const kPanasonicCkpStr = D_STR_PANASONICCKP;
const char* const kPanasonicRkrStr = D_STR_PANASONICRKR;
const char* const kA907Str = D_STR_A907;
const char* const kA705Str = D_STR_A705;
const char* const kA903Str = D_STR_A903;
const char* const kTac09chsdStr = D_STR_TAC09CHSD;
const char* const kGz055be1Str = D_STR_GZ055BE1;
const char* const k122lzfStr = D_STR_122LZF;
const char* const kDg11j13aStr = D_STR_DG11J13A;
const char* const kDg11j104Str = D_STR_DG11J104;
const char* const kDg11j191Str = D_STR_DG11J191;

#define D_STR_UNSUPPORTED "?"

const char  kAllProtocolNamesStr[kLastDecodeType+1][30]={
    D_STR_UNUSED,
    D_STR_RC5,
    D_STR_RC6,
    D_STR_NEC,
    D_STR_SONY,
    D_STR_PANASONIC,
    D_STR_JVC,
    D_STR_SAMSUNG,
    D_STR_WHYNTER,
    D_STR_AIWA_RC_T501,
    D_STR_LG,
    D_STR_SANYO,
    D_STR_MITSUBISHI,
    D_STR_DISH,
    D_STR_SHARP,
    D_STR_COOLIX,
    D_STR_DAIKIN,
    D_STR_DENON,
    D_STR_KELVINATOR,
    D_STR_SHERWOOD,
    D_STR_MITSUBISHI_AC,
    D_STR_RCMM,
    D_STR_SANYO_LC7461,
    D_STR_RC5X,
    D_STR_GREE,
    D_STR_PRONTO,
    D_STR_NEC_LIKE,
    D_STR_ARGO,
    D_STR_TROTEC,
    D_STR_NIKAI,
    D_STR_RAW,
    D_STR_GLOBALCACHE,
    D_STR_TOSHIBA_AC,
    D_STR_FUJITSU_AC ,
    D_STR_MIDEA ,
    D_STR_MAGIQUEST ,
    D_STR_LASERTAG ,
    D_STR_CARRIER_AC ,
    D_STR_HAIER_AC ,
    D_STR_MITSUBISHI2,
    D_STR_HITACHI_AC,
    D_STR_HITACHI_AC1 ,
    D_STR_HITACHI_AC2 ,
    D_STR_GICABLE ,
    D_STR_HAIER_AC_YRW02 ,
    D_STR_WHIRLPOOL_AC,
    D_STR_SAMSUNG_AC,
    D_STR_LUTRON,
    D_STR_ELECTRA_AC,
    D_STR_PANASONIC_AC ,
    D_STR_PIONEER ,
    D_STR_LG2 ,
    D_STR_MWM ,
    D_STR_DAIKIN2 ,
    D_STR_VESTEL_AC ,
    D_STR_TECO ,
    D_STR_SAMSUNG36 ,
    D_STR_TCL112AC ,
    D_STR_LEGOPF ,
    D_STR_MITSUBISHI_HEAVY_88 ,
    D_STR_MITSUBISHI_HEAVY_152,
    D_STR_DAIKIN216,
    D_STR_SHARP_AC,
    D_STR_GOODWEATHER,
    D_STR_INAX ,
    D_STR_DAIKIN160 ,
    D_STR_NEOCLIMA ,
    D_STR_DAIKIN176 ,
    D_STR_DAIKIN128,
    D_STR_AMCOR ,
    D_STR_DAIKIN152 ,
    D_STR_MITSUBISHI136 ,
    D_STR_MITSUBISHI112 ,
    D_STR_HITACHI_AC424 ,
    D_STR_SONY_38K ,
    D_STR_EPSON ,
    D_STR_SYMPHONY,
    D_STR_HITACHI_AC3 ,
    D_STR_DAIKIN64 ,
    D_STR_AIRWELL ,
    D_STR_DELONGHI_AC ,
    D_STR_DOSHISHA ,
    D_STR_MULTIBRACKETS ,
    D_STR_CARRIER_AC40 ,
    D_STR_CARRIER_AC64 ,
    D_STR_HITACHI_AC344 ,
    D_STR_CORONA_AC ,
    D_STR_MIDEA24 ,
    D_STR_ZEPEAL ,
    D_STR_SANYO_AC ,
    D_STR_VOLTAS ,
    D_STR_METZ ,
    D_STR_TRANSCOLD ,
    D_STR_TECHNIBEL_AC ,
    D_STR_MIRAGE ,
    D_STR_ELITESCREENS ,
    D_STR_PANASONIC_AC32 ,
    D_STR_MILESTAG2 ,
    D_STR_ECOCLIM ,
    D_STR_XMP ,
    D_STR_TRUMA ,
    D_STR_HAIER_AC176 ,
    D_STR_TEKNOPOINT ,
    D_STR_KELON ,
    D_STR_TROTEC_3550 ,
    D_STR_SANYO_AC88 ,
    D_STR_BOSE ,
    D_STR_ARRIS ,
    D_STR_RHOSS ,
    D_STR_AIRTON ,
    D_STR_COOLIX48 ,
    D_STR_HITACHI_AC264 ,
    D_STR_KELON168 ,
    D_STR_HITACHI_AC296 ,
    D_STR_DAIKIN200 ,
    D_STR_HAIER_AC160 ,
    D_STR_CARRIER_AC128 ,
    D_STR_TOTO ,
    D_STR_CLIMABUTLER,
    D_STR_TCL96AC,
    D_STR_BOSCH144,
    D_STR_SANYO_AC152 ,
    D_STR_DAIKIN312 ,

};
