#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* CharacterModel::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("PlayerRoles.FirstPersonControl.Thirdperson"), I2CHS("CharacterModel"));
	return m_cKlass;
}

bool CharacterModel::IsVisible() {
	static Il2CppWrapProperty* iv = GetClass()->GetProperty(I2CHS("IsVisible"));
	return iv->GetValueAs<bool>(this);
}
Il2CppWrapArray* CharacterModel::GetRenderers() {
	static Il2CppWrapField* rends = GetClass()->GetField(I2CHS("_renderers"));
	return rends->GetValueAs<Il2CppWrapArray*>(this);
}