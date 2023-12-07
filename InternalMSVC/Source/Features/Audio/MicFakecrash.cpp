#include "../../Source.hpp"

#define mapType std::map<int, float*>

static MicFakecrash* myInst = nullptr;
static Color32* txtColor = nullptr;
static mapType buffers;

void MicFakecrash::Init() {
	activateKey = Keybind::CreateKeybind("fakecrash", Keybind::Keys::C, Keybind::KS_Hold);
	txtColor = new Color32(170, 80, 230);

	myInst = this;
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
void MicFakecrash::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst)
		return;
	if (!myInst->IsActive)
		return;
	if (!myInst->activateKey->IsKeybindActive())
		return;

	if (!rt->CreateFormat(L"Verdana", 16, &txtFormat)) {
		logger->Error("MFC: Failed to create format");
		return;
	}

	wchar_t txt[] = L"Fakecrash!!!";

	float startY = h - (h / 4);
	D2D1_RECT_F box = D2D1::RectF((w / 2) - (6 * 16), startY, w, startY + 18);

	rt->DrawTextW(txt, 13, txtFormat, box, txtColor->GetBrush(rt));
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