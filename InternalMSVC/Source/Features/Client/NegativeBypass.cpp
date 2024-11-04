#include "../../Source.hpp"

// PlayerEffectsController$$get
// Slot = "7"

#pragma region Types & Defintions

typedef bool(__fastcall* fIsEnabled)(void*, void*);
typedef void(__fastcall* fSetTime)(void*, float, void*);

#pragma endregion
#pragma region Variables

static NegativeBypass* myInst = nullptr;

static fIsEnabled ptrMethod = nullptr;
static fSetTime ptrMethod2 = nullptr;

static fIsEnabled oIsEnabled = nullptr;
static fSetTime oSetTime = nullptr;

#pragma endregion
#pragma region Functions

static void OnConfigLoaded() {
	myInst->SetToggle(myInst->IsActive);
}

#pragma endregion
#pragma region Hooks

bool __fastcall hkIsEnabled(StatusEffectBase* self, void* meth) {
	if (!myInst)
		return oIsEnabled(self, meth);
	if (!myInst->IsActive)
		return oIsEnabled(self, meth);

	if (self->GetClassification() == EffectClassification_Negative) {
		return false;
	}

	return oIsEnabled(self, meth);
}
void __fastcall hkSetTime(StatusEffectBase* self, float time, void* meth) {
	if (!myInst) {
		oSetTime(self, time, meth);
		return;
	}
	if (!myInst->IsActive) {
		oSetTime(self, time, meth);
		return;
	}

	if (self->GetClassification() == EffectClassification_Negative)
		return;

	oSetTime(self, time, meth);
}

#pragma endregion


void NegativeBypass::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"NegativeBypass"), &IsActive, OnConfigLoaded);

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* klass = img->GetClass(I2CHS("CustomPlayerEffects"), I2CHS("StatusEffectBase"));
	if (!klass)
		return;

	Il2CppWrapProperty* prop = klass->GetProperty(I2CHS("IsEnabled"));
	Il2CppWrapProperty* prop2 = klass->GetProperty(I2CHS("TimeLeft"));
	if (!prop || !prop2)
		return;

	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)prop->get;
	Il2CppWrapMethod* meth2 = (Il2CppWrapMethod*)prop2->set;

	ptrMethod = meth->GetAs<fIsEnabled>();
	ptrMethod2 = meth2->GetAs<fSetTime>();

	if (MH_CreateHook(ptrMethod, hkIsEnabled, (void**)&oIsEnabled) != MH_OK) {
#if !PRODUCTION
		logger->Error("[NBypass]: Failed");
#else
		logger->Error("[0x2_10]: 0x1");
#endif
	}
	if (MH_CreateHook(ptrMethod2, hkSetTime, (void**)&oSetTime) != MH_OK) {
#if !PRODUCTION
		logger->Error("[NBypass]: Failed2");
#else
		logger->Error("[0x2_10]: 0x2");
#endif
	}
}

void NegativeBypass::OnEnable() {
	if (!ptrMethod) {
		Start();

		if (!ptrMethod) {
#if !PRODUCTION
			logger->Error("[NBypass]: Prob doesn't exist");
#else
			logger->Error("[0x2_10]: 0x3");
#endif
		}
	}

	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[NBypass]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_10]: 0x4 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

	if ((status = MH_EnableHook(ptrMethod2)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[NBypass]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_10]: 0x5 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION
}
void NegativeBypass::OnDisable() {
	if (!ptrMethod)
		return;

	MH_DisableHook(ptrMethod);
	MH_DisableHook(ptrMethod2);
}