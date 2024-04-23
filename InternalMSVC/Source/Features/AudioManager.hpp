#pragma once

namespace AudioManager {
	extern bool debugMode;

	extern bool hearMySelf;
	extern Keybind* hearMySelfKeybind;

	void RegisterFeatures();
	void InitManager();

	void* GetFeature(IID uuid);
	template<typename T>
	T* GetFeature() {
		return (T*)GetFeature(__uuidof(T));
	}

	AudioFeature** GetFeatures(size_t* cnt);

	int F2I(float f);
	float I2F(int i);
}