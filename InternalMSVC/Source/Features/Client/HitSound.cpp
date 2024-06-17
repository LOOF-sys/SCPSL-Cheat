#include "../../Source.hpp"

ResourceFile* tempSound = nullptr;

typedef void(__fastcall* fPlayHitmark)(float size, bool playAudio);
HitSound* myInst = nullptr;
fPlayHitmark ptrMethod = nullptr;
fPlayHitmark oPH = nullptr;

void __fastcall hkPlayHitmark(float size, bool playAudio) {
	if (myInst && myInst->IsActive) {
		PlaySoundA((LPCSTR)tempSound->Data, 0, SND_MEMORY | SND_ASYNC);
	}

	oPH(size, playAudio);
}

void HitSound::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"HitSound"), &IsActive);

	ResourceFolder* sounds = bundler->GetFolder("Sounds");
	tempSound = sounds->GetFile("hitsound.wav");

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* klass = img->GetClass(NS_EMPTY, I2CHS("Hitmarker"));
	if (!klass)
		return;

	Il2CppWrapMethod* meth = klass->GetMethod(I2CHS("PlayHitmarker"), Il2CppWrapMethodSig::CreateAsI64(2));
	if (!meth)
		return;

	ptrMethod = meth->GetAs<fPlayHitmark>();
	if (MH_CreateHook(ptrMethod, hkPlayHitmark, (void**)&oPH) != MH_OK) {
#if !PRODUCTION
		logger->Error("[HS]: Failed");
#else
		logger->Error("[0x2_1]: 0x1");
#endif // !PRODUCTION

		return;
	}
	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[HS]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_1]: 0x1 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION

}