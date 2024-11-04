#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* AuthManager::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("CentralAuth"), I2CHS("PlayerAuthenticationManager"));
	return m_cKlass;
}

bool AuthManager::HasDNT() {
	return GetPropValue<bool>(I2CHS("DoNotTrack"));
}
Il2CppWrapString* AuthManager::GetSteamID() {
	Il2CppWrapString* rid = nullptr;
	rid = GetFieldValue<Il2CppWrapString*>(I2CHS("RealUserId"));

	if (rid && rid->len > 0)
		return rid;

	return GetPropValue<Il2CppWrapString*>(I2CHS("UserId"));
}