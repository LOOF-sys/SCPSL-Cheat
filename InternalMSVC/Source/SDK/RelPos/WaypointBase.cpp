#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* WaypointBase::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("RelativePositioning"), I2CHS("WaypointBase"));
	return m_cKlass;
}
void WaypointBase::GetRelativePosition(Vector3* vec, uint8_t* closest, Vector3* rel) {
	if (!vec || !closest || !rel)
		return;

	static Il2CppWrapMethod* grp = nullptr;
	if (!grp) {
		auto k = GetClass()->GetMethod(I2CHS("GetRelativePosition"), Il2CppWrapMethodSig::CreateAsI64(3));
		if (!k)
			return;

		grp = k;
	}

	return grp->GetAs<void(__fastcall*)(Vector3*, uint8_t*, Vector3*)>()(vec, closest, rel);
}