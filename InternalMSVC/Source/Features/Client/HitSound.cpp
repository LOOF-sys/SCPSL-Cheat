#include "../../Source.hpp"

#pragma region Types & Definitions

typedef void(__fastcall* fPlayHitmark)(float size, bool playAudio);

#pragma endregion
#pragma region Variables

static HitSound* myInst = nullptr;

static fPlayHitmark ptrMethod = nullptr;
static fPlayHitmark oPH = nullptr;

static size_t m_iFiles = 0;
static ResourceFile** m_Hitsounds = nullptr;
static const char** m_SoundsArray = nullptr;

#pragma endregion

void __fastcall hkPlayHitmark(float size, bool playAudio) {
	if (!m_Hitsounds || m_iFiles <= 0)
		goto EXIT;

	if (myInst && myInst->IsActive) {
		if (myInst->CurrSoundIdx >= m_iFiles)
			goto EXIT;

		PlaySoundA((LPCSTR)m_Hitsounds[myInst->CurrSoundIdx]->Data, 0, SND_MEMORY | SND_ASYNC);
	}

	EXIT:
	oPH(size, playAudio);
}

void HitSound::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"HitSound"), &IsActive);
	Config::AddEntry(hashWideString(L"HitSound_Idx"), &CurrSoundIdx);

	ResourceFolder* sounds = bundler->GetFolder("Sounds");
	m_Hitsounds = sounds->GetFiles(&m_iFiles);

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

const char** HitSound::GetSounds(int* num) {
	if (!m_Hitsounds || !num)
		return nullptr;

	if (!m_SoundsArray) {
		m_SoundsArray = new const char*[m_iFiles];

		for (size_t i = 0; i < m_iFiles; i++)
			m_SoundsArray[i] = m_Hitsounds[i]->Name;
	}

	*num = (int)m_iFiles;
	return m_SoundsArray;
}