#pragma once

struct Quaternion {
public:
	float x = 0, y = 0, z = 0, w = 0;

	friend std::ostream& operator<<(std::ostream& os, const Quaternion& q) {
		return os << "Quat(" << q.x << ", " << q.y << ", " << q.z << ", " << q.w << ")";
	}

	static Il2CppWrapClass* GetClass();
	static Quaternion LookRotation(Vector3 vec);
};