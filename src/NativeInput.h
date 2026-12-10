// license:GPLv3+
// Visual Pinball Engine - Native Input Polling
// Provides OS-level input polling for sub-millisecond latency

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Platform detection
#if defined(_WIN32) || defined(_WIN64)
#define VPE_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#define VPE_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#define VPE_PLATFORM_MACOS 1
#endif

// Export macros
#if defined(VPE_PLATFORM_WINDOWS)
#define VPE_API __declspec(dllexport)
#elif defined(__GNUC__)
#define VPE_API __attribute__((visibility("default")))
#else
#define VPE_API
#endif

// Input action enum (must match C# enum)
typedef enum {
	VPE_INPUT_LEFT_FLIPPER = 0,
	VPE_INPUT_RIGHT_FLIPPER = 1,
	VPE_INPUT_UPPER_LEFT_FLIPPER = 2,
	VPE_INPUT_UPPER_RIGHT_FLIPPER = 3,
	VPE_INPUT_LEFT_MAGNASAVE = 4,
	VPE_INPUT_RIGHT_MAGNASAVE = 5,
	VPE_INPUT_START = 6,
	VPE_INPUT_PLUNGE = 7,
	VPE_INPUT_PLUNGER_ANALOG = 8,
	VPE_INPUT_COIN_INSERT_1 = 9,
	VPE_INPUT_COIN_INSERT_2 = 10,
	VPE_INPUT_COIN_INSERT_3 = 11,
	VPE_INPUT_COIN_INSERT_4 = 12,
	VPE_INPUT_EXIT_GAME = 13,
	VPE_INPUT_SLAM_TILT = 14,
	VPE_INPUT_LEFT_STAGED_FLIPPER = 15,
	VPE_INPUT_RIGHT_STAGED_FLIPPER = 16,
	VPE_INPUT_LEFT_NUDGE = 17,
	VPE_INPUT_RIGHT_NUDGE = 18,
	VPE_INPUT_CENTER_NUDGE = 19,
	VPE_INPUT_TILT = 20,
	VPE_INPUT_EXTRA_BALL = 21,
	VPE_INPUT_LOCKBAR = 22,
	VPE_INPUT_PAUSE_GAME = 23,
	VPE_INPUT_COIN_DOOR = 24,
	VPE_INPUT_RESET = 25,
	VPE_INPUT_SERVICE_1 = 26,
	VPE_INPUT_SERVICE_2 = 27,
	VPE_INPUT_SERVICE_3 = 28,
	VPE_INPUT_SERVICE_4 = 29,
	VPE_INPUT_SERVICE_5 = 30,
	VPE_INPUT_SERVICE_6 = 31,
	VPE_INPUT_SERVICE_7 = 32,
	VPE_INPUT_SERVICE_8 = 33,
	VPE_INPUT_MAX = 64  // Reserve space for future actions
} VpeInputAction;

// ABI protocol version. Increment when struct layouts change.
#define VPE_INPUT_PROTOCOL_VERSION 2

// Input binding type
typedef enum {
	VPE_BINDING_KEYBOARD = 0,
	VPE_BINDING_GAMEPAD = 1,
	VPE_BINDING_MOUSE = 2
} VpeBindingType;

typedef enum {
	VPE_INPUT_EVENT_ACTION = 0,
	VPE_INPUT_EVENT_AXIS = 1,
	// The set of available devices changed (hotplug); consumers should refresh
	// their device list. Carries no payload besides the timestamp.
	VPE_INPUT_EVENT_DEVICES_CHANGED = 2
} VpeInputEventType;

typedef enum {
	VPE_AXIS_KIND_POSITION = 0,
	VPE_AXIS_KIND_VELOCITY = 1,
	VPE_AXIS_KIND_ACCELERATION = 2
} VpeAxisKind;

// Key codes (Windows virtual key codes, mapped on other platforms)
typedef enum {
	VPE_KEY_LSHIFT = 0xA0,
	VPE_KEY_RSHIFT = 0xA1,
	VPE_KEY_LCONTROL = 0xA2,
	VPE_KEY_RCONTROL = 0xA3,
	VPE_KEY_LALT = 0xA4,
	VPE_KEY_RALT = 0xA5,
	VPE_KEY_ESCAPE = 0x1B,
	VPE_KEY_SPACE = 0x20,
	VPE_KEY_PAGEUP = 0x21,
	VPE_KEY_PAGEDOWN = 0x22,
	VPE_KEY_END = 0x23,
	VPE_KEY_HOME = 0x24,
	VPE_KEY_RETURN = 0x0D,
	VPE_KEY_F1 = 0x70,
	VPE_KEY_F2 = 0x71,
	VPE_KEY_F3 = 0x72,
	VPE_KEY_F4 = 0x73,
	VPE_KEY_F5 = 0x74,
	VPE_KEY_F6 = 0x75,
	VPE_KEY_F7 = 0x76,
	VPE_KEY_F8 = 0x77,
	VPE_KEY_F9 = 0x78,
	VPE_KEY_F10 = 0x79,
	VPE_KEY_F11 = 0x7A,
	VPE_KEY_F12 = 0x7B,
	VPE_KEY_D0 = 0x30,
	VPE_KEY_D1 = 0x31,
	VPE_KEY_NUM1 = 0x31,
	VPE_KEY_D2 = 0x32,
	VPE_KEY_D3 = 0x33,
	VPE_KEY_D4 = 0x34,
	VPE_KEY_D5 = 0x35,
	VPE_KEY_NUM5 = 0x35,
	VPE_KEY_D6 = 0x36,
	VPE_KEY_D7 = 0x37,
	VPE_KEY_D8 = 0x38,
	VPE_KEY_D9 = 0x39,
	VPE_KEY_O = 0x4F,
	VPE_KEY_P = 0x50,
	VPE_KEY_T = 0x54,
	VPE_KEY_Y = 0x59,
	VPE_KEY_Z = 0x5A,
	VPE_KEY_NUMPAD1 = 0x61,
	VPE_KEY_A = 0x41,
	VPE_KEY_B = 0x42,
	VPE_KEY_S = 0x53,
	VPE_KEY_D = 0x44,
	VPE_KEY_W = 0x57,
	VPE_KEY_MINUS = 0xBD, // VK_OEM_MINUS
	VPE_KEY_SLASH = 0xBF, // VK_OEM_2
	VPE_KEY_QUOTE = 0xDE, // VK_OEM_7
	VPE_KEY_CARET = 0xC0, // VK_OEM_3 (layout dependent)
} VpeKeyCode;

#define VPE_INPUT_DEVICE_ID_SIZE 260
#define VPE_INPUT_DEVICE_NAME_SIZE 128
#define VPE_INPUT_AXIS_NAME_SIZE 32
#define VPE_INPUT_BUTTON_NAME_SIZE 32

// Vendor-defined metadata page for SDL's standardized gamepad axes.
#define VPE_GAMEPAD_AXIS_USAGE_PAGE 0xff00

// Input device descriptor (matches C# struct layout)
typedef struct {
	int32_t deviceIndex;
	int32_t axisCount;
	int32_t isConnected;
	int32_t _padding;
	char stableId[VPE_INPUT_DEVICE_ID_SIZE];
	char displayName[VPE_INPUT_DEVICE_NAME_SIZE];
} VpeInputDeviceInfo;

// Input axis descriptor (matches C# struct layout)
typedef struct {
	int32_t axisId;
	int32_t usagePage;
	int32_t usage;
	int32_t kind;
	float rawValue;
	int32_t _padding;
	int64_t timestampUsec;
	char name[VPE_INPUT_AXIS_NAME_SIZE];
} VpeInputAxisInfo;

// Input event structure (matches C# struct layout)
typedef struct {
	int64_t timestampUsec;  // Microsecond timestamp
	int32_t eventType;      // VpeInputEventType
	int32_t action;         // VpeInputAction for action events
	int32_t deviceIndex;    // device index for axis events
	int32_t axisId;         // axis id for axis events
	float value;            // 0.0/1.0 for buttons, -1.0..1.0 for axes
	int32_t _padding;
} VpeInputEvent;

// Input binding structure
typedef struct {
	int32_t action;         // VpeInputAction
	int32_t bindingType;    // VpeBindingType
	int32_t keyCode;        // VpeKeyCode or gamepad button index
	int32_t _padding;
} VpeInputBinding;

typedef struct {
	int32_t buttonId;
	int32_t isPressed;
	char name[VPE_INPUT_BUTTON_NAME_SIZE];
} VpeInputButtonInfo;

typedef struct {
	int32_t action;
	int32_t buttonId;
	char deviceId[VPE_INPUT_DEVICE_ID_SIZE]; // UTF-8 stable ID from VpeInputListDevices
} VpeInputButtonBinding;

typedef enum {
	VPE_CONTROL_BUTTON = 0,
	VPE_CONTROL_AXIS_ABOVE = 1,
	VPE_CONTROL_AXIS_BELOW = 2
} VpeInputControlKind;

// The kinds of control a filtered capture takes. Flags.
typedef enum {
	VPE_CAPTURE_BUTTONS = 1,
	VPE_CAPTURE_AXES = 2
} VpeInputCaptureKinds;

// Rows sharing an action and group form a combo. Groups are alternatives.
typedef struct {
	int32_t action;
	int32_t group;
	int32_t kind;
	int32_t controlId;
	float threshold;
	char deviceId[VPE_INPUT_DEVICE_ID_SIZE];
} VpeInputControlBinding;

// Callback for input events
typedef void (*VpeInputEventCallback)(const VpeInputEvent* event, void* userData);

// Initialize input system
// Returns 1 on success, 0 on failure
VPE_API int VpeInputInit(void);

// Native ABI protocol version. Call after VpeInputInit and verify the returned
// value before starting polling; VpeInputStartPolling fails until this has been
// acknowledged.
VPE_API int VpeInputGetProtocolVersion(void);

// Shutdown input system
VPE_API void VpeInputShutdown(void);

// Set input bindings
// bindings: Array of VpeInputBinding
// count: Number of bindings
VPE_API void VpeInputSetBindings(const VpeInputBinding* bindings, int count);

#if defined(VPE_PLATFORM_WINDOWS) || defined(VPE_PLATFORM_LINUX) || defined(VPE_PLATFORM_MACOS)
// Optional desktop entry point. Suppressed actions retain their published state and
// reconcile releases on resume. New presses during suppression are ignored.
VPE_API void VpeInputSetGameplayInputEnabled(int enabled);
#endif

// Start polling thread
// callback: Function called for each input event
// userData: User data passed to callback
// pollIntervalUs: Polling interval in microseconds (default 500)
VPE_API int VpeInputStartPolling(VpeInputEventCallback callback, void* userData, int pollIntervalUs);

// Stop polling thread
VPE_API void VpeInputStopPolling(void);

// List HID joystick/gamepad-style devices and Open Pinball Device collections.
// Returns the total available device count. Copies up to maxDevices entries when devices is non-null.
VPE_API int VpeInputListDevices(VpeInputDeviceInfo* devices, int maxDevices);

// List axes for a device index returned by VpeInputListDevices.
// Returns the total available axis count. Copies up to maxAxes entries when axes is non-null.
VPE_API int VpeInputListDeviceAxes(int deviceIndex, VpeInputAxisInfo* axes, int maxAxes);

// Optional desktop extension. These mappings supplement keyboard and
// predefined OPD mappings. Replace them atomically, even while polling.
VPE_API void VpeInputSetButtonBindings(const VpeInputButtonBinding* bindings, int count);
VPE_API int VpeInputListDeviceButtons(int deviceIndex, VpeInputButtonInfo* buttons, int maxButtons);
// Copies sampled button levels. Returns zero until the device sends its first report.
VPE_API int VpeInputReadDeviceButtons(int deviceIndex, VpeInputButtonInfo* buttons, int maxButtons);
VPE_API void VpeInputSetControlBindings(const VpeInputControlBinding* controls, int count);
// 0 cancels, 1 captures a single control, 2 captures controls held together.
VPE_API void VpeInputStartControlCapture(int mode);
// Returns the completed combo's size once all its controls have been released.
VPE_API int VpeInputReadControlCapture(VpeInputControlBinding* controls, int maxControls);
// Optional desktop extension. Starts a capture for the kinds of control in kinds (VpeInputCaptureKinds
// flags) on the device with the stable ID deviceId, or on every device when that is null or empty. Any
// other control never takes part in the capture, so it can't keep a wanted control out of it. Without
// VPE_CAPTURE_BUTTONS, an axis that is also listed as a button (a gamepad trigger) is captured as the axis
// when that button goes down.
VPE_API void VpeInputStartFilteredControlCapture(int mode, int kinds, const char* deviceId);
// The controls a running capture holds so far: they are captured once they have all been released.
// Returns their number, zero when no capture is running.
VPE_API int VpeInputReadControlCapturePending(VpeInputControlBinding* controls, int maxControls);
// Counts the controls that became active since the last capture started and were not captured: those
// its filter leaves out and, in combo mode, a control released on its own. A capture without
// VPE_CAPTURE_AXES counts an axis once, as soon as it has moved a tenth of its half range from where it was
// when the capture started. Copies the latest of them when control is non-null. Stays readable after the
// capture ended or was cancelled.
VPE_API int VpeInputReadControlCaptureIgnored(VpeInputControlBinding* control);

// Get high-resolution timestamp in microseconds
VPE_API int64_t VpeGetTimestampUsec(void);

// Set thread priority to time-critical (best effort)
VPE_API void VpeSetThreadPriority(void);

#ifdef __cplusplus
}
#endif
