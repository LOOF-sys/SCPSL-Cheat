#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* NetworkClient::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS("Mirror.dll"));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("Mirror"), I2CHS("NetworkClient"));
	return m_cKlass;
}

bool NetworkClient::IsActive() {
	static Il2CppWrapProperty* isActive = GetClass()->GetProperty(I2CHS("active"));
	return isActive->GetValueAs<bool>(nullptr);
}