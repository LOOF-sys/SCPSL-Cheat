#include "../../Source.hpp"

typedef float(__fastcall* fGetAmbientLight)(Il2CppObject* self);

Ambient* myInst = nullptr;
fGetAmbientLight ptrMethod = nullptr;
fGetAmbientLight oGetAmbient = nullptr;

float __fastcall hkGetAmbientLight(Il2CppObject* self) {
	return (myInst->IsActive ? 1.f : oGetAmbient(self));
}

void Ambient::Start() {
	keybind = Keybind::CreateKeybind("Ambient", Keybind::Keys::L, Keybind::KS_Toggle);
	keybind->LinkTo(&IsActive);

	myInst = this;

	Config::AddEntry(hashWideString(L"Ambient_active"), &IsActive);
	Config::AddKeybindEntry(hashWideString(L"Ambient_key"), keybind);
	
	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("PlayerRoles.FirstPersonControl"), I2CHS("FpcStandardRoleBase"));
	if (!k)
		return;

	Il2CppWrapProperty* prop = k->GetProperty(I2CHS("AmbientLight"));
	if (!prop)
		return;

	ptrMethod = (fGetAmbientLight)prop->get->methodPtr;
	if (MH_CreateHook(ptrMethod, hkGetAmbientLight, (void**)&oGetAmbient) != MH_OK) {
#if !PRODUCTION
		logger->Error("[FpcAmbient]: Failed");
#else
		logger->Error("[0x2_5]: 0x1");
#endif // !PRODUCTION

		return;
	}
	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[FpcAmbient]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_5]: 0x2 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

}