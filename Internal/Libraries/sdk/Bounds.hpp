#if (!INCLUDED_INTO_MAIN)
#include "..\Source\Source.hpp"
#include "sdk/Include.hpp"
#endif

struct Bounds {
public:
	Vector3 m_Center;
	Vector3 m_Extents;
};

struct Vector2
{
	float x = 0;
	float y = 0;

	Vector2() {}
	Vector2(float x, float y) { this->x = x; this->y = y; }
};