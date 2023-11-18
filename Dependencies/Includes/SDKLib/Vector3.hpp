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

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v) {
		return os << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
	}
	// Needs more functions
};