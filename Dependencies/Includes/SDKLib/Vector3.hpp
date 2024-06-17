#pragma once

struct Vector3 {
public:
	float x = 0, y = 0, z = 0;

	Vector3() {}
	Vector3(float x, float y) {
		this->x = x;
		this->y = y;
	}
	Vector3(float x, float y, float z) {
		this->x = x;
		this->y = y;
		this->z = z;
	}

	Vector3 operator+(Vector3 b) { return Vector3(x + b.x, y + b.y, z + b.z); }
	Vector3 operator-(Vector3 b) { return Vector3(x - b.x, y - b.y, z - b.z); }
	Vector3 operator-() { return Vector3(-x, -y, -z); }
	Vector3 operator*(float d) { return Vector3(x * d, y * d, z * d); }
	Vector3 operator/(float d) { return Vector3(x / d, y / d, z / d); }

	Vector3& operator+=(const Vector3& rhs) {

		this->x += rhs.x;
		this->y += rhs.y;
		this->z += rhs.z;

		return *this;
	}
	Vector3& operator-=(const Vector3& rhs) {

		this->x -= rhs.x;
		this->y -= rhs.y;
		this->z -= rhs.z;

		return *this;
	}

	__forceinline float GetSqrMagnitude() {
		return x * x + y * y + z * z;
	}
	__forceinline float GetMagnitude() {
		return sqrtf(GetSqrMagnitude());
	}

	__forceinline static float Dot(Vector3 lhs, Vector3 rhs) {
		return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
	}
	__forceinline static Vector3 Cross(Vector3 lhs, Vector3 rhs) {
		return Vector3(lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z, lhs.x * rhs.y - lhs.y * rhs.x);
	}

	__forceinline static Vector3 Min(Vector3 l, Vector3 r) {
		return Vector3(min(l.x, r.x), min(l.y, r.y), min(l.z, r.z));
	}
	__forceinline static Vector3 Max(Vector3 l, Vector3 r) {
		return Vector3(max(l.x, r.x), max(l.y, r.y), max(l.z, r.z));
	}

	static float Angle(Vector3 from, Vector3 to) {
		float a = sqrtf(from.GetSqrMagnitude());
		float b = sqrtf(to.GetSqrMagnitude());

		return acosf(Clamp(Dot(from, to) / (a * b), -1.f, 1.f)) * Rad2Deg;

		/*double num = sqrt(from.GetSqrMagnitude() * to.GetSqrMagnitude());
		if (num < 1E-15f)
			return 0;

		float num2 = Clamp(Dot(from, to) / num, -1.f, 1.f);
		return (acosf(num2) * Rad2Deg);*/
	}
	static Vector3 Normalize(Vector3 vec) {
		float mag = vec.GetMagnitude();
		if (mag > 1e-05f)
			return vec / mag;

		return Vector3(0, 0, 0);
	}

#ifdef SDKLIB_IOSTREAM
	friend std::ostream& operator<<(std::ostream& os, const Vector3& v) {
		return os << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
	}
#endif

	// Needs more functions
};