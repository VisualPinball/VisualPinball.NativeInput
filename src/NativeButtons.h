// license:GPLv3+
#pragma once

#include "NativeInput.h"

#include <cmath>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace NativeButtons {
	// An axis that is also listed as a button, like a gamepad trigger.
	struct AxisButton {
		int axisId;
		int buttonId;
	};

	class State {
	public:
		void Connect(int deviceIndex, const std::string& stableId, std::vector<VpeInputButtonInfo> buttons,
			const std::vector<int>& axisIds = {}, const std::vector<AxisButton>& axisButtons = {});
		void Disconnect(int deviceIndex);
		void Configure(const VpeInputButtonBinding* bindings, int count);
		void ConfigureControls(const VpeInputControlBinding* controls, int count);
		void StartCapture(int mode, int kinds = VPE_CAPTURE_BUTTONS | VPE_CAPTURE_AXES, const char* deviceId = nullptr);
		int ReadCapture(VpeInputControlBinding* controls, int maxControls);
		int ReadPendingCapture(VpeInputControlBinding* controls, int maxControls);
		int ReadIgnoredCapture(VpeInputControlBinding* control);
		int List(int deviceIndex, VpeInputButtonInfo* buttons, int maxButtons, bool requireSample = false);
		uint64_t PressedActions();

		template <typename Sample>
		bool Update(int deviceIndex, Sample sample) {
			return Update(deviceIndex, sample, [](int, float previous) { return previous; });
		}

		template <typename SampleButton, typename SampleAxis>
		bool Update(int deviceIndex, SampleButton sampleButton, SampleAxis sampleAxis) {
			std::lock_guard<std::mutex> lock(m_mutex);
			for (auto& device : m_devices) {
				if (device.index != deviceIndex) continue;
				bool changed = false;
				for (size_t i = 0; i < device.buttons.size(); ++i) {
					auto& button = device.buttons[i];
					const std::optional<bool> pressed = sampleButton(button);
					if (!pressed.has_value()) continue;
					const bool wasPressed = button.isPressed != 0;
					changed |= *pressed != wasPressed;
					if (m_captureMode && device.buttonSampled[i] && *pressed && !wasPressed) {
						// A capture that takes no buttons sees the button of an axis as that axis.
						if (device.buttonAxes[i] >= 0 && !(m_captureKinds & VPE_CAPTURE_BUTTONS))
							CaptureCandidate(device.id, VPE_CONTROL_AXIS_ABOVE, device.buttonAxes[i], AxisButtonThreshold);
						else
							CaptureCandidate(device.id, VPE_CONTROL_BUTTON, button.buttonId, 0.0f);
					}
					button.isPressed = *pressed;
					if (!device.buttonSampled[i]) {
						device.buttonSampled[i] = true;
						--device.unsampledButtons;
					}
				}
				for (auto& axis : device.axes) {
					const float value = sampleAxis(axis.id, axis.value);
					changed |= m_hasAxisBindings && value != axis.value
						&& (std::isfinite(value) || std::isfinite(axis.value));
					if (m_captureMode && !(m_captureKinds & VPE_CAPTURE_AXES)) {
						// No axis can be captured. Say that one moved long before it gets to the capture threshold: a
						// plunger pushed in from where it rests doesn't travel that far.
						if (!axis.buttonBacked && std::isfinite(value)) {
							if (!std::isfinite(axis.captureRest)) {
								axis.captureRest = value;
							} else if (!axis.captureMoved && std::fabs(value - axis.captureRest) >= CaptureMoved) {
								axis.captureMoved = true;
								const bool above = value > axis.captureRest;
								CaptureCandidate(device.id, above ? VPE_CONTROL_AXIS_ABOVE : VPE_CONTROL_AXIS_BELOW, axis.id,
									above ? CaptureMoved : -CaptureMoved);
							}
						}
					} else if (m_captureMode && !axis.buttonBacked && std::isfinite(axis.value)) {
						if (value >= CaptureThreshold && axis.value < CaptureThreshold)
							CaptureCandidate(device.id, VPE_CONTROL_AXIS_ABOVE, axis.id, CaptureThreshold);
						if (value <= -CaptureThreshold && axis.value > -CaptureThreshold)
							CaptureCandidate(device.id, VPE_CONTROL_AXIS_BELOW, axis.id, -CaptureThreshold);
					}
					axis.value = value;
				}
				if (m_captureMode) AdvanceCapture();
				return changed;
			}
			return false;
		}

	private:
		static constexpr float CaptureThreshold = 0.65f;
		// How far an axis leaves where it was when the capture started to count as moved.
		static constexpr float CaptureMoved = 0.1f;
		// An axis captured through its button is past this when the button is down.
		static constexpr float AxisButtonThreshold = 0.5f;

		struct Axis {
			int id;
			bool buttonBacked;
			float value = std::numeric_limits<float>::quiet_NaN();
			float captureRest = std::numeric_limits<float>::quiet_NaN();
			bool captureMoved = false;
		};

		struct Device {
			int index;
			std::string id;
			std::vector<VpeInputButtonInfo> buttons;
			std::vector<Axis> axes;
			std::vector<bool> buttonSampled;
			size_t unsampledButtons;
			std::vector<int> buttonAxes;
		};

		struct Binding {
			int action;
			int group;
			struct Member {
				VpeInputControlBinding control;
				bool pressed = false;
			};
			std::vector<Member> controls;
			bool wasPressed = false;
			bool pressed = false;
			bool suppressed = false;
		};

		bool ControlPressed(const VpeInputControlBinding& control, bool wasPressed) const;
		void CaptureCandidate(const std::string& id, int kind, int controlId, float threshold);
		void IgnoreCapture(const VpeInputControlBinding& control);
		void AdvanceCapture();

		std::mutex m_mutex;
		std::vector<Device> m_devices;
		std::vector<Binding> m_bindings;
		bool m_hasAxisBindings = false;
		int m_captureMode = 0;
		int m_captureKinds = VPE_CAPTURE_BUTTONS | VPE_CAPTURE_AXES;
		std::string m_captureDevice;
		int m_captureIgnoredCount = 0;
		VpeInputControlBinding m_captureIgnored{};
		bool m_captureReleased = false;
		std::vector<VpeInputControlBinding> m_capture;
		std::vector<VpeInputControlBinding> m_captureCandidates;
	};

	State& GetState();
	std::vector<VpeInputButtonInfo> OpdGenericButtons();
}
