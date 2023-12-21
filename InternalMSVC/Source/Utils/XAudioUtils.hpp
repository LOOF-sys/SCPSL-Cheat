#pragma once

namespace XAudioUtils {
	IXAudio2* GetXAudio();
	IXAudio2MasteringVoice* GetMaster();

	void SetVolume(float vol);

	bool Init();
}