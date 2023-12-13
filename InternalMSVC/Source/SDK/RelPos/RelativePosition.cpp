#include "../../Source.hpp"

#define ACCURACY 256.f
#define InverseAccuracy 0.00390625f;

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* RelativePosition::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("RelativePositioning"), I2CHS("RelativePosition"));
	return m_cKlass;
}
bool RelativePosition::TryCompress(float val, int16_t* compressed) {
	if (!compressed)
		return false;

	float num = val * ACCURACY;
	if (num < -32768) {
		*compressed = 0x8000;
		return false;
	}
	if (num > 32767) {
		*compressed = 0x7FFF;
		return false;
	}
	*compressed = (int16_t)num;
	return true;
}

RelativePosition::RelativePosition(Vector3 target) {
	Vector3 vec = Vector3(); 
	WaypointBase::GetRelativePosition(&target, &WaypointId, &vec);

	bool f1 = TryCompress(vec.x, &PosX);
	bool f2 = TryCompress(vec.y, &PosY);
	bool f3 = TryCompress(vec.z, &PosZ);
	OutOfRange = !f1 || !f2 || !f3;
}

Vector3 RelativePosition::GetPosition(Vector3 ret) {
	static Il2CppWrapMethod* gp = nullptr;
	if (!gp) {
		auto k = GetClass()->GetProperty(I2CHS("Position"));
		if (!k)
			return { 0, 0, 0 };

		gp = (Il2CppWrapMethod*)k->set;
	}

	return *gp->GetAs<Vector3*(__fastcall*)(Vector3*, RelativePosition)>()(&ret, *this);
}
Vector3 RelativePosition::GetRelative(Vector3 ret) {
	static Il2CppWrapMethod* gr = nullptr;
	if (!gr) {
		auto k = GetClass()->GetProperty(I2CHS("Relative"));
		if (!k)
			return { 0, 0, 0 };

		gr = (Il2CppWrapMethod*)k->set;
	}

	return *gr->GetAs<Vector3* (__fastcall*)(Vector3*, RelativePosition)>()(&ret, *this);
}