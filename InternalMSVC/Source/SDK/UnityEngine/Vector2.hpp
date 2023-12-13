#pragma once

struct Vector2 {
public:
	float x = 0;
	float y = 0;

	Vector2() {}
	Vector2(float x, float y) { this->x = x; this->y = y; }

	float Magnitude() {
		return sqrt(x * x + y * y);
	}
};