#pragma once

namespace FeatureManager {
	extern bool debugMode;

	void RegisterFeatures();
	bool HookUnityEngine();

	void* GetFeature(IID uuid);
	template<typename T>
	T* GetFeature() {
		return (T*)GetFeature(__uuidof(T));
	}

	Feature** GetFeatures(size_t* cnt);

	void InvokeD2DInit();
	void InvokeRTInit(CustomRenderTarget* rt);
	void InvokeRTDestroy();
	void InvokeD2DDestroy();

	bool InvokeOnKeyDown(uint32_t keycode);
	bool InvokeOnKey(uint32_t keycode);
	bool InvokeOnKeyUp(uint32_t keycode);
}