#include "../../Source.hpp"

void MicFakecrash::Init() {
	activateKey = Keybind::CreateKeybind("fakecrash", Keybind::Keys::C, Keybind::KS_Hold);
	buffer = new float[buffer_len];
}

void MicFakecrash::OnVoice(float* frames, int fcnt, int channels) {
	if (!changedSize && activateKey->IsKeybindActive()) {
		memcpy(frames, buffer, buffer_len * sizeof(float));
	}
	else {
		memcpy(buffer, frames, buffer_len * sizeof(float));
		if (changedSize)
			changedSize = false;
	}
}