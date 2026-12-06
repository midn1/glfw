// JoyShockLibrary.h - Contains declarations of functions
#pragma once

#define JS_TYPE_JOYCON_LEFT 1
#define JS_TYPE_JOYCON_RIGHT 2
#define JS_TYPE_PRO_CONTROLLER 3
#define JS_TYPE_DS4 4
#define JS_TYPE_DS 5

#define JS_SPLIT_TYPE_LEFT 1
#define JS_SPLIT_TYPE_RIGHT 2
#define JS_SPLIT_TYPE_FULL 3

#define JSMASK_UP 0x000001
#define JSMASK_DOWN 0x000002
#define JSMASK_LEFT 0x000004
#define JSMASK_RIGHT 0x000008
#define JSMASK_PLUS 0x000010
#define JSMASK_OPTIONS 0x000010
#define JSMASK_MINUS 0x000020
#define JSMASK_SHARE 0x000020
#define JSMASK_LCLICK 0x000040
#define JSMASK_RCLICK 0x000080
#define JSMASK_L 0x000100
#define JSMASK_R 0x000200
#define JSMASK_ZL 0x000400
#define JSMASK_ZR 0x000800
#define JSMASK_S 0x001000
#define JSMASK_E 0x002000
#define JSMASK_W 0x004000
#define JSMASK_N 0x008000
#define JSMASK_HOME 0x010000
#define JSMASK_PS 0x010000
#define JSMASK_CAPTURE 0x020000
#define JSMASK_TOUCHPAD_CLICK 0x020000
#define JSMASK_MIC 0x040000
#define JSMASK_SL 0x080000
#define JSMASK_SR 0x100000
#define JSMASK_FNL 0x200000
#define JSMASK_FNR 0x400000

#define JSOFFSET_UP 0
#define JSOFFSET_DOWN 1
#define JSOFFSET_LEFT 2
#define JSOFFSET_RIGHT 3
#define JSOFFSET_PLUS 4
#define JSOFFSET_OPTIONS 4
#define JSOFFSET_MINUS 5
#define JSOFFSET_SHARE 5
#define JSOFFSET_LCLICK 6
#define JSOFFSET_RCLICK 7
#define JSOFFSET_L 8
#define JSOFFSET_R 9
#define JSOFFSET_ZL 10
#define JSOFFSET_ZR 11
#define JSOFFSET_S 12
#define JSOFFSET_E 13
#define JSOFFSET_W 14
#define JSOFFSET_N 15
#define JSOFFSET_HOME 16
#define JSOFFSET_PS 16
#define JSOFFSET_CAPTURE 17
#define JSOFFSET_TOUCHPAD_CLICK 17
#define JSOFFSET_MIC 18
#define JSOFFSET_SL 19
#define JSOFFSET_SR 20
#define JSOFFSET_FNL 21
#define JSOFFSET_FNR 22

// PS5 Player maps for the DS Player Lightbar
#define DS5_PLAYER_1 4
#define DS5_PLAYER_2 10
#define DS5_PLAYER_3 21
#define DS5_PLAYER_4 27
#define DS5_PLAYER_5 31

#include<stdbool.h>
#include<stddef.h>

typedef struct JOY_SHOCK_STATE {
	int buttons;
	float lTrigger;
	float rTrigger;
	float stickLX;
	float stickLY;
	float stickRX;
	float stickRY;
} JOY_SHOCK_STATE;

typedef struct IMU_STATE {
	float accelX;
	float accelY;
	float accelZ;
	float gyroX;
	float gyroY;
	float gyroZ;
} IMU_STATE;

typedef struct MOTION_STATE {
	float quatW;
	float quatX;
	float quatY;
	float quatZ;
	float accelX;
	float accelY;
	float accelZ;
	float gravX;
	float gravY;
	float gravZ;
} MOTION_STATE;

typedef struct TOUCH_STATE {
	int t0Id;
	int t1Id;
	bool t0Down;
	bool t1Down;
	float t0X;
	float t0Y;
	float t1X;
	float t1Y;
} TOUCH_STATE;

typedef struct JSL_AUTO_CALIBRATION {
	float confidence;
	bool autoCalibrationEnabled;
	bool isSteady;
} JSL_AUTO_CALIBRATION;

typedef struct JSL_SETTINGS {
	int gyroSpace;
	int colour;
	int playerNumber;
	int controllerType;
	int splitType;
	bool isCalibrating;
	bool autoCalibrationEnabled;
	bool isConnected;
} JSL_SETTINGS;

int JslConnectDevices();
int JslGetConnectedDeviceHandles(int* deviceHandleArray, int size);
void JslDisconnectAndDisposeAll();
bool JslStillConnected(int deviceId);

// get buttons as bits in the following order, using North South East West to name face buttons to avoid ambiguity between Xbox and Nintendo layouts:
// 0x00001: up
// 0x00002: down
// 0x00004: left
// 0x00008: right
// 0x00010: plus
// 0x00020: minus
// 0x00040: left stick click
// 0x00080: right stick click
// 0x00100: L
// 0x00200: R
// ZL and ZR are reported as analogue inputs (GetLeftTrigger, GetRightTrigger), because DS4 and XBox controllers use analogue triggers, but we also have them as raw buttons
// 0x00400: ZL
// 0x00800: ZR
// 0x01000: S
// 0x02000: E
// 0x04000: W
// 0x08000: N
// 0x10000: home / PS
// 0x20000: capture / touchpad-click
// 0x40000: SL
// 0x80000: SR
// These are the best way to get all the buttons/triggers/sticks, gyro/accelerometer (IMU), orientation/acceleration/gravity (Motion), or touchpad
JOY_SHOCK_STATE JslGetSimpleState(int deviceId);
IMU_STATE JslGetIMUState(int deviceId);
MOTION_STATE JslGetMotionState(int deviceId);
TOUCH_STATE JslGetTouchState(int deviceId, bool previous);
bool JslGetTouchpadDimension(int deviceId, int *sizeX, int *sizeY);

int JslGetButtons(int deviceId);

// get thumbsticks
float JslGetLeftX(int deviceId);
float JslGetLeftY(int deviceId);
float JslGetRightX(int deviceId);
float JslGetRightY(int deviceId);

// get triggers. Switch controllers don't have analogue triggers, but will report 0.0 or 1.0 so they can be used in the same way as others
float JslGetLeftTrigger(int deviceId);
float JslGetRightTrigger(int deviceId);

// get gyro
float JslGetGyroX(int deviceId);
float JslGetGyroY(int deviceId);
float JslGetGyroZ(int deviceId);

// get accumulated average gyro since this function was last called or last flushed values
void JslGetAndFlushAccumulatedGyro(int deviceId, float* gyroX, float* gyroY, float* gyroZ);

// set gyro space. JslGetGyro*, JslGetAndFlushAccumulatedGyro, JslGetIMUState, and the IMU_STATEs reported in the callback functions will use one of 3 transformations:
// 0 = local space -> no transformation is done on gyro input
// 1 = world space -> gyro input is transformed based on the calculated gravity direction to account for the player's preferred controller orientation
// 2 = player space -> a simple combination of local and world space that is as adaptive as world space but is as robust as local space
void JslSetGyroSpace(int deviceId, int gyroSpace);

// get accelerometor
float JslGetAccelX(int deviceId);
float JslGetAccelY(int deviceId);
float JslGetAccelZ(int deviceId);

// get touchpad
int JslGetTouchId(int deviceId, bool secondTouch);
bool JslGetTouchDown(int deviceId, bool secondTouch);

float JslGetTouchX(int deviceId, bool secondTouch);
float JslGetTouchY(int deviceId, bool secondTouch);

// analog parameters have different resolutions depending on device
float JslGetStickStep(int deviceId);
float JslGetTriggerStep(int deviceId);
float JslGetPollRate(int deviceId);
float JslGetTimeSinceLastUpdate(int deviceId);

// calibration
void JslResetContinuousCalibration(int deviceId);
void JslStartContinuousCalibration(int deviceId);
void JslPauseContinuousCalibration(int deviceId);
void JslSetAutomaticCalibration(int deviceId, bool enabled);
void JslGetCalibrationOffset(int deviceId, float* xOffset, float* yOffset, float* zOffset);
void JslSetCalibrationOffset(int deviceId, float xOffset, float yOffset, float zOffset);
JSL_AUTO_CALIBRATION JslGetAutoCalibrationStatus(int deviceId);

// this function will get called for each input event from each controller
void JslSetCallback(void(*callback)(int, JOY_SHOCK_STATE, JOY_SHOCK_STATE, IMU_STATE, IMU_STATE, float));
// this function will get called for each input event, even if touch data didn't update
void JslSetTouchCallback(void(*callback)(int, TOUCH_STATE, TOUCH_STATE, float));
// this function will get called for each device when it is newly connected
void JslSetConnectCallback(void(*callback)(int));
// this function will get called for each device when it is disconnected
void JslSetDisconnectCallback(void(*callback)(int, bool));

// super-getter for reading a whole lot of state at once
JSL_SETTINGS JslGetControllerInfoAndSettings(int deviceId);
// what kind of controller is this?
int JslGetControllerType(int deviceId);
// is this a left, right, or full controller?
int JslGetControllerSplitType(int deviceId);
// what colour is the controller (not all controllers support this; those that don't will report white)
int JslGetControllerColour(int deviceId);
// set controller light colour (not all controllers have a light whose colour can be set, but that just means nothing will be done when this is called -- no harm)
void JslSetLightColour(int deviceId, int colour);
// set controller rumble
void JslSetRumble(int deviceId, int smallRumble, int bigRumble);
// set controller player number indicator (not all controllers have a number indicator which can be set, but that just means nothing will be done when this is called -- no harm)
void JslSetPlayerNumber(int deviceId, int number);

int JslGetPath(int deviceId, char* buffer, size_t maxSize);