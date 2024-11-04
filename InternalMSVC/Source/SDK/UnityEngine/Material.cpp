#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* Material::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Material"));
	return m_cKlass;
}

void Material::SetColor(Color* col) {
	SetPropValue<Color*>(I2CHS("color"), col);
}
void Material::SetTexture(void* tex) {
	SetPropValue<void*>(I2CHS("mainTexture"), tex);
}

void* Material::GetShader() {
	return GetPropValue<void*>(I2CHS("shader"));
}