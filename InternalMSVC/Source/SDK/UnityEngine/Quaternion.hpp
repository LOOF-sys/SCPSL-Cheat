#pragma once

struct Quaternion {
public:
	float x = 0, y = 0, z = 0, w = 0;

	friend std::ostream& operator<<(std::ostream& os, const Quaternion& q) {
		return os << "Quat(" << q.x << ", " << q.y << ", " << q.z << ", " << q.w << ")";
	}

	Vector3 operator*(Vector3 v) {
		float n = x * 2.f;
		float n2 = y * 2.f;
		float n3 = z * 2.f;

		float n4 = x * n;
		float n5 = y * n2;
		float n6 = z * n3;

		float n7 = x * n2;
		float n8 = x * n3;
		float n9 = y * n3;

		float n10 = w * n;
		float n11 = w * n2;
		float n12 = w * n3;

		Vector3 res = Vector3();
		res.x = (1.f - (n5 + n6)) * v.x + (n7 - n12) * v.y + (n8 + n11) * v.z;
		res.y = (n7 + n12) * v.x + (1.f - (n4 + n6)) * v.y + (n9 - n10) * v.z;
		res.z = (n8 - n11) * v.x + (n9 + n10) * v.y + (1.f - (n4 + n5)) * v.z;
		return res;
	}

	static Il2CppWrapClass* GetClass();
	static Quaternion LookRotation(Quaternion ret, Vector3 vec);
};