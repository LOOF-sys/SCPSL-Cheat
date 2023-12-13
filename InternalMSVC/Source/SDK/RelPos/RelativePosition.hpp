#pragma once

struct RelativePosition {
public:
	int16_t PosX;
	int16_t PosY;
	int16_t PosZ;
	uint8_t WaypointId;
	bool OutOfRange;

	static Il2CppWrapClass* GetClass();
	static bool TryCompress(float val, int16_t* compressed);

	RelativePosition(Vector3 vec);

	Vector3 GetPosition(Vector3 ret);
	Vector3 GetRelative(Vector3 ret);
};