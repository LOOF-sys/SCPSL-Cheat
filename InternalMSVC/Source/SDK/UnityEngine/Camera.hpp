#pragma once

class Camera : public Component {
public:
	static Il2CppWrapClass* GetClass();

	static Camera* GetMain();
	static Camera* GetCurrent();
	static Il2CppWrapArray* GetAllCameras();

	float GetFOV();
	void SetFOV(float fov);

	// World to Viewport
	Vector3 W2VP(Vector3 worldPos);
	// World to Screen
	Vector3 W2S(Vector3 worldPos);

	Vector3 GetPosition();
};