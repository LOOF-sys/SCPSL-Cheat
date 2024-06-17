#include "../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* NewInput::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(NS_EMPTY, I2CHS("NewInput"));
	return m_cKlass;
}

uint32_t NewInput::GetKey(ActionName action, uint32_t f) {
	static Il2CppWrapMethod* k = nullptr;
	if (!k) {
		auto m = GetClass()->GetMethod(I2CHS("GetKey"), Il2CppWrapMethodSig::CreateAsI64(2));
		if (!m)
			return 0;

		k = m;
	}

	return k->GetAs<uint32_t(__fastcall*)(ActionName, uint32_t, const MethodInfo*)>()(action, f, nullptr);
}