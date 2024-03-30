#include "../../Source.hpp"

#define mapType std::map<int, float*>

static MicFakecrash* myInst = nullptr;
static Color32* txtColor = nullptr;
static mapType buffers;

bool MicFakecrash::Active() {
	if (!myInst)
		return false;
	if (!myInst->IsActive || !myInst->activateKey)
		return false;

	return myInst->activateKey->IsKeybindActive();
}
void MicFakecrash::Init() {
	activateKey = Keybind::CreateKeybind("fakecrash", Keybind::Keys::C, Keybind::KS_Hold);
	txtColor = new Color32(170, 80, 230);

	myInst = this;

	Config::AddEntry(hashWideString(L"FakeCrash_active"), &IsActive);
	Config::AddEntry(hashWideString(L"FakeCrash_buffers"), &buffersCnt);
	Config::AddKeybindEntry(hashWideString(L"FakeCrash_key"), activateKey);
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
}

static IDWriteTextFormat* txtFormat = nullptr;

void MicFakecrash::Clear() {
	while (isInside)
		Sleep(1);

	bufferIdx = 0;
	for (mapType::iterator it = buffers.begin(); it != buffers.end(); it++) {
		delete[] it->second;
	}
	buffers.clear();
}