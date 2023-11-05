#pragma once

namespace FeatureManager {
	void RegisterFeatures();
	bool HookUnityEngine();

	void* GetFeature(IID uuid);
	template<typename T>
	T* GetFeature() {
		return (T*)GetFeature(__uuidof(T));
	}
}