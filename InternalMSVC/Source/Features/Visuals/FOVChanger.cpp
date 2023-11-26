#include "../../Source.hpp"

Il2CppWrapClass* klass = nullptr;
Il2CppObject* instance = nullptr;

void FOVChanger::Start() {
	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("CameraShaking"), I2CHS("CameraShakeController"));
	if (!k)
		return;

	klass = k;

	// We cant get the fields and properties cause they aren't initialized yet
	//instFld = k->GetField(I2CHS("Singleton"));
	//fovProp = k->GetProperty(I2CHS("CamerasFOV"));
}

void FOVChanger::Update() {
	if (!_g->IsConnected()) {
		if (instance)
			instance = nullptr;

		return;
	}

	Il2CppWrapArray* arr = Camera::GetAllCameras();
	for (size_t i = 0; i < arr->max_len; i++) {
		Camera* cam = arr->GetValue<Camera*>(i);
		if (!cam)
			continue;

		cam->SetFOV(targetFOV);
	}
	
	/*static Il2CppWrapField* instFld = klass->GetField(I2CHS("Singleton"));

	if (!instance)
		instance = instFld->GetValueAs<Il2CppObject*>(nullptr);
	if (!instance) {
		std::cout << "Instance is invalid" << std::endl;
		return;
	}

	if (targetFOV > 69.5f && targetFOV < 70.5f)
		return;

	static Il2CppWrapProperty* fovProp = klass->GetProperty(I2CHS("CamerasFOV"));*/

	/*std::cout << "Called the police" << std::endl;
	fovProp->SetValueImm<float>(instance, targetFOV);*/
}