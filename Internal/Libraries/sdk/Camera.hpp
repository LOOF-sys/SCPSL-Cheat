#if (!INCLUDED_INTO_MAIN)
#include "..\Source\Source.hpp"
#include "sdk/Include.hpp"
#endif

class Camera : public Component {
public:
	static Il2CppWrapClass* GetClass();

	static Camera* GetMain();
	static Camera* GetCurrent();

	float GetFOV();
	void SetFOV(float fov);

	// World to Viewport
	Vector3 W2VP(Vector3 worldPos);
	// World to Screen
	Vector3 W2S(Vector3 worldPos);

	Vector3 GetPosition();
};
void CMSetIl2CppContext(Il2CppContext* Context);