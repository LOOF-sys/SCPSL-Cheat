#include "../../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* FPMModule::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("PlayerRoles.FirstPersonControl"), I2CHS("FirstPersonMovementModule"));
	return m_cKlass;
}

CharacterModel* FPMModule::GetCharModel() {
	static Il2CppWrapProperty* cm = GetClass()->GetProperty(I2CHS("CharacterModelInstance"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)cm->get;
	return meth->GetAs<CharacterModel*(__fastcall*)(void*)>()(this);
}
CharacterController* FPMModule::GetCharController() {
	static Il2CppWrapProperty* cc = GetClass()->GetProperty(I2CHS("CharController"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)cc->get;
	return meth->GetAs<CharacterController*(__fastcall*)(void*)>()(this);
}