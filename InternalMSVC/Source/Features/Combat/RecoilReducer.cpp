#include "../../Source.hpp"

#pragma region Types & Denitions

struct RecoilSettings {
public:
	float AnimTime;
	float ZAxis;
	float FOVKick;
	float UpKick;
	float SideKick;
};

typedef void(__fastcall* fCtor)(Il2CppObject*, RecoilSettings, Il2CppObject*, float);

#pragma endregion
#pragma region Variables

static RecoilReducer* myInst = nullptr;

static fCtor ptrMethod = nullptr;
static fCtor oCtor = nullptr;

#pragma endregion
#pragma region Functions

static void __stdcall OnConfigLoaded() {
	myInst->SetToggle(myInst->IsActive);
}

#pragma endregion
#pragma region Hooks

void __fastcall hkCtor(Il2CppObject* self, RecoilSettings settings, Il2CppObject* weapon, float scale) {
	if (!myInst || !myInst->IsActive) {
		oCtor(self, settings, weapon, scale);
		return;
	}

	if (myInst->noRecoil)
		scale = 0.f;
	else
		scale = scale / myInst->reduction;

	oCtor(self, settings, weapon, scale);
}

#pragma endregion


bool valLastPull = false;
bool RecoilReducer::StatusUpdated() {
	bool val = valLastPull;
	valLastPull = noRecoil;

	return val != noRecoil;
}

void RecoilReducer::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"NoRecoil_active"), &IsActive, OnConfigLoaded);
	Config::AddEntry(hashWideString(L"NoRecoil_norec"), &noRecoil);
	Config::AddEntry(hashWideString(L"NoRecoil_reduction"), &reduction);
		
	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("CameraShaking"), I2CHS("RecoilShake"));
	if (!k)
		return;

	Il2CppWrapMethod* meth = k->GetMethod(I2CHS(".ctor"), Il2CppWrapMethodSig::CreateAsI64(3));
	if (!meth)
		return;

	ptrMethod = (fCtor)meth->methodPtr;
	if (MH_CreateHook(ptrMethod, hkCtor, (void**)&oCtor) != MH_OK)
#if !PRODUCTION
		logger->Error("[RecShake]: Failed");
#else
		logger->Error("[0x2_3]: 0x1");
#endif // !PRODUCTION

}

void RecoilReducer::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
#if !PRODUCTION
			logger->Error("[RecShake]: Prob doesn't exist");
#else
			logger->Error("[0x2_3]: 0x2");
#endif // !PRODUCTION

			return;
		}
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[RecShake]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_3]: 0x3 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

}
void RecoilReducer::OnDisable() {
	if (!ptrMethod)
		return;

	MH_DisableHook(ptrMethod);
}