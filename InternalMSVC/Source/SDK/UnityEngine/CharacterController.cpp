#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* CharacterController::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UEPhysics));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("CharacterController"));
	return m_cKlass;
}

void CharacterController::SetStepOffset(float off) {
	static Il2CppWrapProperty* so = GetClass()->GetProperty(I2CHS("stepOffset"));
	so->SetValueImm<float>(this, off);
}
float CharacterController::GetStepOffset() {
	return GetPropValue<float>(I2CHS("stepOffset"));
}

void CharacterController::SetHeight(float h) {
	static Il2CppWrapProperty* so = GetClass()->GetProperty(I2CHS("height"));
	so->SetValueImm<float>(this, h);
}
float CharacterController::GetHeight() {
	return GetPropValue<float>(I2CHS("height"));
}