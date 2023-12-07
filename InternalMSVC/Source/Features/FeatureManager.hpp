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
}