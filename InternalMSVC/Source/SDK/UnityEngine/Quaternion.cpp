#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* Quaternion::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Quaternion"));
	return m_cKlass;
}

Quaternion Quaternion::LookRotation(Vector3 vec) {
	static Il2CppWrapMethod* lr = nullptr;
	if (!lr) {
		Il2CppWrapMethod* m = GetClass()->GetMethod(I2CHS("LookRotation"), 1);
		if (!m)
			return { 0, 0, 0, 0 };

		lr = m;
	}

	return lr->GetAs<Quaternion(__fastcall*)(Vector3)>()(vec);
}