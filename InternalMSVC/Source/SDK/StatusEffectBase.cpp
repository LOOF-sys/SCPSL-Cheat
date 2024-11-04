#include "../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* StatusEffectBase::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("CustomPlayerEffects"), I2CHS("StatusEffectBase"));
	return m_cKlass;
}

EffectClassification_ StatusEffectBase::GetClassification() {
	VirtualInvokeData data = (&klass->vtable)[7];
	typedef EffectClassification_(__fastcall* fGetCl)(StatusEffectBase*, const MethodInfo*);
	fGetCl meth = (fGetCl)data.methodPtr;

	return meth(this, data.method);
}