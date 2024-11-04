#include "../Source.hpp"

fGetKeyX Hooks::oGetKeyDown = nullptr;
fGetKeyX Hooks::oGetKey = nullptr;
fGetKeyX Hooks::oGetKeyUp = nullptr;

#pragma region Inited

static fGetKeyX init_gkdi = nullptr;
static fGetKeyX init_gki = nullptr;
static fGetKeyX init_gkui = nullptr;

#pragma endregion

bool __fastcall Hooks::hkGetKeyDown(uint32_t keycode, void* method) {
	if (FeatureManager::InvokeOnKeyDown(keycode))
		return true;

	return oGetKeyDown(keycode, method);
}
bool __fastcall Hooks::hkGetKey(uint32_t keycode, void* method) {
	if (FeatureManager::InvokeOnKey(keycode))
		return true;

	return oGetKey(keycode, method);
}
bool __fastcall Hooks::hkGetKeyUp(uint32_t keycode, void* method) {
	if (FeatureManager::InvokeOnKeyUp(keycode))
		return true;

	return oGetKeyUp(keycode, method);
}

bool Hooks::InitUnity() {
	init_gki = (fGetKeyX)i2c_ctx->ResolveICall(I2CHS("UnityEngine.Input"), I2CHS("GetKeyInt"));
	if (!init_gki)
		return false;

	init_gkdi = (fGetKeyX)i2c_ctx->ResolveICall(I2CHS("UnityEngine.Input"), I2CHS("GetKeyDownInt"));
	if (!init_gkdi)
		return false;

	init_gkui = (fGetKeyX)i2c_ctx->ResolveICall(I2CHS("UnityEngine.Input"), I2CHS("GetKeyUpInt"));
	if (!init_gkui)
		return false;

	return true;
}
bool Hooks::HookUnity() {
	if (MH_CreateHook(init_gki, hkGetKey, (void**)&oGetKey) != MH_OK) {
#if !PRODUCTION
		logger->Error("[InitUnity]: GetKey hook failed");
#else
		logger->Error("Err: 0x7_1");
#endif // !PRODUCTION
		return false;
	}
	if (MH_CreateHook(init_gkdi, hkGetKeyDown, (void**)&oGetKeyDown) != MH_OK) {
#if !PRODUCTION
		logger->Error("[InitUnity]: GetKeyDown hook failed");
#else
		logger->Error("Err: 0x7_2");
#endif // !PRODUCTION
		return false;
	}
	if (MH_CreateHook(init_gkui, hkGetKeyUp, (void**)&oGetKeyUp) != MH_OK) {
#if !PRODUCTION
		logger->Error("[InitUnity]: GetKeyUp hook failed");
#else
		logger->Error("Err: 0x7_3");
#endif // !PRODUCTION
		return false;
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(init_gki)) != MH_OK && status != MH_ERROR_ENABLED) {
#if !PRODUCTION
		logger->Error((std::string("[GKI]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error("Err: 0x7_4");
#endif // !PRODUCTION

		return false;
	}
	if ((status = MH_EnableHook(init_gkdi)) != MH_OK && status != MH_ERROR_ENABLED) {
#if !PRODUCTION
		logger->Error((std::string("[GKDI]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error("Err: 0x7_5");
#endif // !PRODUCTION

		return false;
	}
	if ((status = MH_EnableHook(init_gkui)) != MH_OK && status != MH_ERROR_ENABLED) {
#if !PRODUCTION
		logger->Error((std::string("[GKUI]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error("Err: 0x7_6");
#endif // !PRODUCTION

		return false;
	}

	return true;
}