#pragma once

class WaypointBase : public Component {
public:
	static Il2CppWrapClass* GetClass();
	static void GetRelativePosition(Vector3* point, uint8_t* closest, Vector3* rel);
};