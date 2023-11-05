#include "../../Source.hpp"

typedef bool(__fastcall* fPlayerInHurtRange)(void* self, GameObject* plr);
bool m_bIsActive = false;
fPlayerInHurtRange ptrMethod = nullptr;
fPlayerInHurtRange oPIHR = nullptr;

bool __fastcall hkPlayerInHurtRange(void* self, GameObject* plr) {
	// this only exists just as a fallback incase someone needs to be extra careful
	return m_bIsActive ? false : oPIHR(self, plr);
}

void Electrician::Start() {
	m_bptrInternal = &m_bIsActive;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* klass = img->GetClass(NS_EMPTY, I2CHS("TeslaGate"));
	if (!klass)
		return;

	Il2CppWrapMethod* meth = klass->GetMethod(I2CHS("PlayerInHurtRange"), 1);
	if (!meth)
		return;

	ptrMethod = meth->GetAs<fPlayerInHurtRange>();
	if (MH_CreateHook(ptrMethod, hkPlayerInHurtRange, (void**)&oPIHR) != MH_OK) {
		logger->Error("[PIHR]: Failed");
	}
}

void Electrician::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
			logger->Error("[PIHR]: Prob doesn't exist");
			return;
		}
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
		logger->Error((std::string("[PIHR]: enb failed: ") + MH_StatusToString(status)).c_str());
}
void Electrician::OnDisable() {
	if (!ptrMethod)
		return;

	MH_DisableHook(ptrMethod);
}