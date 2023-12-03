#include "../../Source.hpp"

#define mapType std::map<int, float*>

static mapType buffers;

void MicFakecrash::Init() {
	activateKey = Keybind::CreateKeybind("fakecrash", Keybind::Keys::C, Keybind::KS_Hold);
}

static bool isInside = false;
static int bufferIdx = 0;
void MicFakecrash::OnVoice(float* frames, int fcnt, int channels, bool started) {
	isInside = true;

	int idx = bufferIdx % buffersCnt;
	float* buffer = buffers[idx];
	if (idx == 0)
		bufferIdx = 1; // Just so we dont even hit overflow
	else bufferIdx++;

	if (!buffer) {
		buffer = new float[MAX_ENCODER_BUFFER];
		memcpy(buffer, frames, MAX_ENCODER_BUFFER * sizeof(float));
		buffers[idx] = buffer;
	}
	else {
		if (activateKey->IsKeybindActive()) {
			memcpy(frames, buffer, MAX_ENCODER_BUFFER * sizeof(float));
		}
		else {
			memcpy(buffer, frames, MAX_ENCODER_BUFFER * sizeof(float)); // replace old data
		}
	}

	isInside = false;

	/*
	if (!changedSize && activateKey->IsKeybindActive()) {
		memcpy(frames, buffer, buffer_len * sizeof(float));
	}
	else {
		memcpy(buffer, frames, buffer_len * sizeof(float));
		if (changedSize)
			changedSize = false;
	}*/
}

void MicFakecrash::Clear() {
	while (isInside)
		Sleep(1);

	bufferIdx = 0;
	for (mapType::iterator it = buffers.begin(); it != buffers.end(); it++) {
		delete[] it->second;
	}
	buffers.clear();
}