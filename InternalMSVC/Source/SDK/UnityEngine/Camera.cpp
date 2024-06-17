#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* Camera::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Camera"));
	return m_cKlass;
}

Camera* Camera::GetMain() {
	static Il2CppWrapProperty* main = GetClass()->GetProperty(I2CHS("main"));
	return main->GetValueAs<Camera*>(nullptr);
}
Camera* Camera::GetCurrent() {
	static Il2CppWrapProperty* curr = GetClass()->GetProperty(I2CHS("current"));
	return curr->GetValueAs<Camera*>(nullptr);
}
Il2CppWrapArray* Camera::GetAllCameras() {
	static Il2CppWrapProperty* allCams = GetClass()->GetProperty(I2CHS("allCameras"));
	return allCams->GetValueAs<Il2CppWrapArray*>(nullptr);
}

float Camera::GetFOV() {
	return GetPropValue<float>(I2CHS("fieldOfView"));
}
void Camera::SetFOV(float fov) {
	SetPropValue<float>(I2CHS("fieldOfView"), fov);
}

Vector3 Camera::W2VP(Vector3 wrldPos) {
	static Il2CppWrapMethod* w2vp = GetClass()->GetMethod(I2CHS("WorldToViewportPoint"), Il2CppWrapMethodSig::CreateAsI64(1));
	return w2vp->GetAs<Vector3(__fastcall*)(Camera*, Vector3)>()(this, wrldPos);
}
Vector3 Camera::W2S(Vector3 wrldPos) {
	static Il2CppWrapMethod* w2s = GetClass()->GetMethod(I2CHS("WorldToScreenPoint"), Il2CppWrapMethodSig::CreateAsI64(1));
	return w2s->GetAs<Vector3(__fastcall*)(Camera*, Vector3)>()(this, wrldPos);
}

Vector3 Camera::GetPosition() {
	return GetTransform()->GetPosition();
}