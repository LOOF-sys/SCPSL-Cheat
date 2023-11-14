#include "../Source.hpp"
//TODO: Add some map that will contain only features that need to be updated by unity
//TODO: Remake this shit because of what i plan (Adding active features)

struct guidcomparer
{
	bool operator()(const IID& left, const IID& right) const
	{
		return memcmp(&left, &right, sizeof(right)) < 0;
	}
};

#define mapType std::map<const IID, Feature*, guidcomparer>

typedef void(__fastcall* ExecPlrLoop)(void* npls);
static ExecPlrLoop oExecPlrLoop = nullptr;

static mapType features;

template<typename T>
void AddFeature() {
	features[__uuidof(T)] = new T();
}

bool m_bIsInLoop = false;
bool m_bIsFirstUpdate = true;
void __fastcall OnUnityUpdate(void* npls) {
	if (m_bIsInLoop) {
		oExecPlrLoop(npls);
		return;
	}

	m_bIsInLoop = true;

	if (m_bIsFirstUpdate) {
		for (mapType::iterator it = features.begin(); it != features.end(); it++) {
			auto ft = it->second;
			if (!ft)
				continue;

			ft->Start();
			ft->Update();
		}

		m_bIsFirstUpdate = false;
	}
	else {
		for (mapType::iterator it = features.begin(); it != features.end(); it++) {
			auto ft = it->second;
			if (!ft)
				continue;

			ft->Update();
		}
	}

	oExecPlrLoop(npls);
	m_bIsInLoop = false;
}

void FeatureManager::RegisterFeatures() {
	// Client
	{
		AddFeature<Electrician>();
	}

	// Movement
	{

	}

	// Combat
	{

	}

	// Visuals
	{
		AddFeature<Ambient>();
	}

	// Audio
	{

	}

	// Debug
	{
		AddFeature<PlayerGetter>();
	}
}
bool FeatureManager::HookUnityEngine() {
	HMODULE up = i2c_ctx->GetUnityPlayer(); // needs to be valid

	// Points to ExecuteMainPlayerLoop/ExecutePlayerLoop
	void* ptr = (void*)Memory::ScanForPattern(up, "48 89 5C 24 ? 55 56 57 48 81 EC ? ? ? ? 48 8B E9");
	if (!ptr) {
		logger->Error("Failed to find EPL");
		return false;
	}

	if (MH_CreateHook(ptr, OnUnityUpdate, (void**)&oExecPlrLoop) != MH_OK) {
		logger->Error("EPL failed to create");
		return false;
	}
	if (MH_EnableHook(ptr) != MH_OK) {
		logger->Error("EPL failed to enable");
		return false;
	}

	return true;
}

void* FeatureManager::GetFeature(IID uuid) {
	if (features.contains(uuid))
		return features[uuid];

	return nullptr;
}