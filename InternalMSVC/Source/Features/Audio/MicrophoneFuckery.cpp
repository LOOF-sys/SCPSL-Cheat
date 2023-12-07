#include "../../Source.hpp"

using namespace AudioManager;

void MPFuckery::OnVoice(float* frames, int fcnt, int channels, bool) {
	for (int i = 0; i < fcnt; i++) {
		int s = F2I(frames[i]) * Multiplier;
		frames[i] = I2F(s);
	}
}