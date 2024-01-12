#include "../../Source.hpp"

typedef bool(__fastcall* fHasFlag)(Il2CppObject* self, int flag);

Noclip* myInst = nullptr;
fHasFlag ptrMethod = nullptr;
fHasFlag oHasFlag = nullptr;

bool __fastcall hkHasFlag(Il2CppObject* self, int flag) {
	if (!myInst || !myInst->IsActive)
		return oHasFlag(self, flag);

	if (flag != 1)
		return oHasFlag(self, flag);

	return true;
}

void Noclip::Start() {
	keybind = Keybind::CreateKeybind("Noclip", Keybind::Keys::B, Keybind::KS_Toggle);
	keybind->LinkTo(&IsActive);

	myInst = this;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("PlayerStatsSystem"), I2CHS("AdminFlagsStat"));
	if (!k)
		return;

	Il2CppWrapMethod* meth = k->GetMethod(I2CHS("HasFlag"), 1);
	if (!meth)
		return;

	ptrMethod = meth->GetAs<fHasFlag>();
	if (MH_CreateHook(ptrMethod, hkHasFlag, (void**)&oHasFlag) != MH_OK) {
#if !PRODUCTION
		logger->Error("[AFSHasFlag]: Failed");
#else
		logger->Error("[0x2_4]: 0x1");
#endif // !PRODUCTION

		return;
	}
	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[AFSHasFlag]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_4]: 0x2 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

}

void Noclip::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
#if !PRODUCTION
			logger->Error("[AFSHasFlag]: Prob doesn't exist");
#else
			logger->Error("[0x2_4]: 0x3");
#endif // !PRODUCTION

			return;
		}
	}
}
void Noclip::OnDisable() {

}