#include "../Source.hpp"
//TODO: Add some map that will contain only features that need to be updated by unity
//TODO: Remake this shit because of what i plan (Adding active features)

using namespace std::chrono;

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
bool FeatureManager::debugMode = false;

template<typename T>
void AddFeature() {
	features[__uuidof(T)] = new T(); 
}

bool m_bIsInLoop = false;
bool m_bIsFirstUpdate = true;
bool m_bIsConnected = false;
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
		// Doing plr updated like this for higher FPS
		// cause no more than one FOR of plr list will be needed
		std::vector<Feature*> plrUpdates;

		bool connected = ReferenceHub::GetLocalHub() != 0 && NetworkClient::IsActive();
		bool changedConnection = false;
		if (connected && !m_bIsConnected) {
			changedConnection = true;
			m_bIsConnected = true;

			_g->IsConnected = true;
			AudioManager::InitManager(); // Call it now as libopus-0 was loaded
		}
		if (!connected && m_bIsConnected) {
			changedConnection = true;
			m_bIsConnected = false;

			_g->MainCamera = nullptr;
			_g->IsConnected = false;

			HashSet::ClearCache(); // Just to free some memory
		}

		for (mapType::iterator it = features.begin(); it != features.end(); it++) {
			auto ft = it->second;
			if (!ft)
				continue;

			if (changedConnection)
				if (connected) 
					ft->OnConnect();
				else ft->OnDisconnect();

			ft->Update();

			if (ft->CallUpdatePlrs)
				plrUpdates.push_back(ft);
		}

		if (connected) {
			HashSet* allHubs = ReferenceHub::GetAllHubs();

			size_t cnt = 0;
			ReferenceHub** hubs = allHubs->GetValues<ReferenceHub*>(&cnt);
			ReferenceHub* localRh = ReferenceHub::GetLocalHub();

			Camera* cam = Camera::GetMain();
			if (!cam) {
#if !PRODUCTION
				logger->Error("Camera not found");
#endif // !PRODUCTION

				goto UPDATE_EXIT;
			}

			_g->MainCamera = cam;

			for (size_t i = 0; i < cnt; i++) {
				ReferenceHub* rh = hubs[i];
				bool isLocal = rh == localRh;

				FT_UpdateData data{ 0 };
				data.hub = rh;
				data.inv = rh->GetInventory();

				ETeam team = rh->GetTeam();
				data.team = team;
				data.isAlive = team != ETeam_Dead;

				// Screen position stuff
				{
					Transform* tr = rh->GetTransform();
					Vector3 position = tr->GetPosition();
					data.pos = position;

					Vector3 spos = cam->W2S(position);
					if (spos.z >= 0)
						data.isVisible = true;
					data.spos = spos;
				}

				for (Feature* ft : plrUpdates)
					ft->UpdateWithPlr(data, isLocal);
			}
		}
	}

	UPDATE_EXIT:

	oExecPlrLoop(npls);
	m_bIsInLoop = false;
}

void FeatureManager::RegisterFeatures() {
	// Internal
	{
		AddFeature<PlayerSettings>();
	}

	// Client
	{
		AddFeature<Electrician>();
		AddFeature<HitSound>();
		AddFeature<VoiceToggle>();
		AddFeature<NegativeBypass>();
	}

	// Movement
	{
		AddFeature<Noclip>();
		AddFeature<BHop>();
		//AddFeature<DoorNoclip>();
		AddFeature<BigStep>();
	}

	// Combat
	{
		AddFeature<RecoilReducer>();
		AddFeature<Aimbot>();
		AddFeature<Backtrack>();
	}

	// Visuals
	{
		AddFeature<Ambient>();
		AddFeature<ShowLarryExits>();
		AddFeature<PlayerESP>();
		AddFeature<NoFog>();
		AddFeature<PlayerList>();
		AddFeature<ItemESP>();
		AddFeature<CrosshairManager>();
	}

	// Debug
	{
#if !PRODUCTION
		AddFeature<DebugFeature>();
#endif
	}
}
bool FeatureManager::HookUnityEngine() {
	HMODULE up = i2c_ctx->GetUnityPlayer(); // needs to be valid

	// Points to ExecuteMainPlayerLoop/ExecutePlayerLoop
	void* ptr = (void*)Memory::ScanForPattern(up, "48 89 5C 24 ? 55 56 57 48 81 EC ? ? ? ? 48 8B E9");
	if (!ptr) {
#if !PRODUCTION
		logger->Error("Failed to find EPL");
#else
		logger->Error("[0x2]: 0x1");
#endif // !PRODUCTION

		return false;
	}

	if (MH_CreateHook(ptr, OnUnityUpdate, (void**)&oExecPlrLoop) != MH_OK) {
#if !PRODUCTION
		logger->Error("EPL failed to create");
#else
		logger->Error("[0x2]: 0x2");
#endif // !PRODUCTION

		return false;
	}
	if (MH_EnableHook(ptr) != MH_OK) {
#if !PRODUCTION
		logger->Error("EPL failed to enable");
#else
		logger->Error("[0x2]: 0x3");
#endif // !PRODUCTION

		return false;
	}

	return true;
}

void* FeatureManager::GetFeature(IID uuid) {
	if (features.contains(uuid))
		return features[uuid];

	return nullptr;
}

Feature** FeatureManager::GetFeatures(size_t* cnt) {
	if (!cnt)
		return nullptr;

	*cnt = features.size();
	Feature** result = new Feature*[*cnt];

	size_t cntr = 0;
	for (mapType::iterator it = features.begin(); it != features.end(); it++)
		result[cntr++] = it->second; // bullshit warning

	return result;
}

bool FeatureManager::InvokeD2DInit() {
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;

		if (!ft->D2DInit())
			return false;
	}

	return true;
}
void FeatureManager::InvokeRTInit(CustomRenderTarget* rt) {
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;

		ft->RTInit(rt);
	}
}
void FeatureManager::InvokeRTDestroy() {
	Feature::InvalidateColors();

	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;

		ft->RTDestroy();
	}
}
void FeatureManager::InvokeD2DDestroy() {
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;

		ft->D2DDestroy();
	}
}

bool FeatureManager::InvokeOnKeyDown(uint32_t keycode) {
	bool intercepted = false;

	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft || !ft->UsesUnityInput)
			continue;

		if (ft->OnKeyDown(keycode))
			intercepted = true;
	}

	return intercepted;
}
bool FeatureManager::InvokeOnKey(uint32_t keycode) {
	bool intercepted = false;

	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft || !ft->UsesUnityInput)
			continue;

		if (ft->OnKey(keycode))
			intercepted = true;
	}

	return intercepted;
}
bool FeatureManager::InvokeOnKeyUp(uint32_t keycode) {
	bool intercepted = false;

	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft || !ft->UsesUnityInput)
			continue;

		if (ft->OnKeyUp(keycode))
			intercepted = true;
	}

	return intercepted;
}