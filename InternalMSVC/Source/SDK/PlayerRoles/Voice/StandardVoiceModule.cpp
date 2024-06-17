#include "../../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* StandardVoiceModule::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("PlayerRoles.Voice"), I2CHS("StandardVoiceModule"));
	return m_cKlass;
}

Il2CppWrapMethod* StandardVoiceModule::GetProcessKeyMethod() {
	static Il2CppWrapMethod* m = nullptr;
	if (!m) {
		auto k = GetClass()->GetMethod(I2CHS("ProcessKey"), Il2CppWrapMethodSig::CreateAsI64(3));
		if (!k)
			return nullptr;

		m = k;
	}

	return m;
}
bool StandardVoiceModule::ProcessKey(uint32_t k, bool* prev, Il2CppObject* watch) {
	static Il2CppWrapMethod* m = nullptr;
	if (!m)
		if (!(m = GetProcessKeyMethod()))
			return false;

	return m->GetAs<bool(__fastcall*)(void*, uint32_t, bool*, Il2CppObject*)>()(this, k, prev, watch);
}