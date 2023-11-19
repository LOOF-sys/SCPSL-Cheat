#include "il2cpp_sdk.hpp"

Il2CppWrapClass* CameraClass = nullptr;
Il2CppContext* CameraContext = nullptr;

void CMSetIl2CppContext(Il2CppContext* Context)
{
	CameraContext = Context;
}

Il2CppWrapClass* Camera::GetClass() {
	if (CameraClass)
		return CameraClass;

	Il2CppWrapImage* img = CameraContext->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	CameraClass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Camera"));
	return CameraClass;
}

Camera* Camera::GetMain() {
	static Il2CppWrapProperty* main = GetClass()->GetProperty(I2CHS("main"));
	return main->GetValueAs<Camera*>(nullptr);
}
Camera* Camera::GetCurrent() {
	static Il2CppWrapProperty* curr = GetClass()->GetProperty(I2CHS("current"));
	return curr->GetValueAs<Camera*>(nullptr);
}

float Camera::GetFOV() {
	// Biggest fucking work around i have ever made
	float* flt = GetPropValue<float*>(I2CHS("fieldOfView"));
	return *((float*)&flt);
}
void Camera::SetFOV(float fov) {
	SetPropValue<float>(I2CHS("fieldOfView"), fov);
}

Vector3 Camera::W2VP(Vector3 wrldPos) {
	static Il2CppWrapMethod* w2vp = GetClass()->GetMethod(I2CHS("WorldToViewportPoint"), 1);
	return w2vp->GetAs<Vector3(__fastcall*)(Camera*, Vector3)>()(this, wrldPos);
}
Vector3 Camera::W2S(Vector3 wrldPos) {
	static Il2CppWrapMethod* w2s = GetClass()->GetMethod(I2CHS("WorldToScreenPoint"), 1);
	return w2s->GetAs<Vector3(__fastcall*)(Camera*, Vector3)>()(this, wrldPos);
}

Vector3 Camera::GetPosition() {
	return GetTransform()->GetPosition();
}