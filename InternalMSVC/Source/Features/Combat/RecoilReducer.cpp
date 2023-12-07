#include "../../Source.hpp"

struct RecoilSettings {
public:
	float AnimTime;
	float ZAxis;
	float FOVKick;
	float UpKick;
	float SideKick;
};

typedef void(__fastcall* fCtor)(Il2CppObject*, RecoilSettings, Il2CppObject*, float);

RecoilReducer* myInst = nullptr;
fCtor ptrMethod = nullptr;
fCtor oCtor = nullptr;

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

bool valLastPull = false;
bool RecoilReducer::StatusUpdated() {
	bool val = valLastPull;
	valLastPull = noRecoil;

	return val != noRecoil;
}

void RecoilReducer::Start() {
	myInst = this;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("CameraShaking"), I2CHS("RecoilShake"));
	if (!k)
		return;

	Il2CppWrapMethod* meth = k->GetMethod(I2CHS(".ctor"), 3);
	if (!meth)
		return;

	ptrMethod = (fCtor)meth->methodPtr;
	if (MH_CreateHook(ptrMethod, hkCtor, (void**)&oCtor) != MH_OK)
		logger->Error("[RecShake]: Failed");
}

void RecoilReducer::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
			logger->Error("[RecShake]: Prob doesn't exist");
			return;
		}
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
		logger->Error((std::string("[RecShake]: enb failed: ") + MH_StatusToString(status)).c_str());
}
void RecoilReducer::OnDisable() {
	if (!ptrMethod)
		return;

	MH_DisableHook(ptrMethod);
}