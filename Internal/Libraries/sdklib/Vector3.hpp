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

	// Needs more functions
};