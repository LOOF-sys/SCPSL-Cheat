#include "../../Source.hpp"

#pragma region Types & Defitions

typedef bool(__fastcall* fPlayerInHurtRange)(void* self, GameObject* plr);

#pragma endregion
#pragma region Variables

static Electrician* myInst = nullptr;

static fPlayerInHurtRange ptrMethod = nullptr;
static fPlayerInHurtRange oPIHR = nullptr;

#pragma endregion
#pragma region Functions

static void OnConfigLoaded() {
	myInst->SetToggle(myInst->IsActive);
}

#pragma endregion
#pragma region Hooks

static bool __fastcall hkPlayerInHurtRange(void* self, GameObject* plr) {
	if (!myInst || !myInst->IsActive)
		return oPIHR(self, plr);

	// this only exists just as a fallback incase someone needs to be extra careful
	return myInst->IsActive ? false : oPIHR(self, plr);
}

#pragma endregion


void Electrician::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"Electrician"), &IsActive, OnConfigLoaded);

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* klass = img->GetClass(NS_EMPTY, I2CHS("TeslaGate"));
	if (!klass)
		return;

	Il2CppWrapMethod* meth = klass->GetMethod(I2CHS("PlayerInHurtRange"), Il2CppWrapMethodSig::CreateAsI64(1));
	if (!meth)
		return;

	ptrMethod = meth->GetAs<fPlayerInHurtRange>();
	if (MH_CreateHook(ptrMethod, hkPlayerInHurtRange, (void**)&oPIHR) != MH_OK) {
#if !PRODUCTION
		logger->Error("[PIHR]: Failed");
#else
		logger->Error("[0x2_0]: 0x1");
#endif // !PRODUCTION
	}
}

void Electrician::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
#if !PRODUCTION
			logger->Error("[PIHR]: Prob doesn't exist");
#else
			logger->Error("[0x2_0]: 0x2");
#endif // !PRODUCTION

			return;
		}
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[PIHR]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_0]: 0x3 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

}
void Electrician::OnDisable() {
	if (!ptrMethod)
		return;

	MH_DisableHook(ptrMethod);
}