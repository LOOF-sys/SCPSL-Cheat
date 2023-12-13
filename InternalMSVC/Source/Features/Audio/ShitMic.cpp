#include "../../Source.hpp"

using namespace AudioManager;

void ShitMic::OnVoice(float* frames, int fcnt, int channels, bool) {
	for (int i = 0; i < fcnt; i++) {
		frames[i] = I2F(F2I(frames[i]) >> (16 - bits));
	}
}