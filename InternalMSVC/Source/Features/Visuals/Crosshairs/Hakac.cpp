#include "../../../Source.hpp"

#include "CrosshairBase.hpp"
#include "Hakac.hpp"

#define CONNECT_POINTS(p1, p2) rt->DrawLine(p1, p2, brush, thickness)

void CrosshairHakac::OnRender(CustomRenderTarget* rt, float cx, float cy) {
	ID2D1SolidColorBrush* brush = manager->crossColor->GetBrush(rt);
	if (!brush)
		return;

	float size = manager->crossSize;
	float thickness = manager->crossThickness;

	D2D1_POINT_2F center = D2D1::Point2F(cx, cy);

	// Left wing
	{
		D2D1_POINT_2F left = D2D1::Point2F(cx - size, cy);
		D2D1_POINT_2F left_thick = D2D1::Point2F(left.x + thickness / 2, cy);
		D2D1_POINT_2F top = D2D1::Point2F(left_thick.x, cy - size);

		CONNECT_POINTS(center, left);
		CONNECT_POINTS(left_thick, top);
	}

	// Top wing
	{
		D2D1_POINT_2F top = D2D1::Point2F(cx, cy - size);
		D2D1_POINT_2F top_thick = D2D1::Point2F(cx, top.y + thickness / 2);
		D2D1_POINT_2F right = D2D1::Point2F(cx + size, top_thick.y);

		CONNECT_POINTS(center, top);
		CONNECT_POINTS(top_thick, right);
	}

	// Right wing
	{
		D2D1_POINT_2F right = D2D1::Point2F(cx + size, cy);
		D2D1_POINT_2F right_thick = D2D1::Point2F(right.x - thickness / 2, cy);
		D2D1_POINT_2F bottom = D2D1::Point2F(right_thick.x, cy + size);

		CONNECT_POINTS(center, right);
		CONNECT_POINTS(right_thick, bottom);
	}

	// Bottom wing
	{
		D2D1_POINT_2F bottom = D2D1::Point2F(cx, cy + size);
		D2D1_POINT_2F bottom_thick = D2D1::Point2F(cx, bottom.y - thickness / 2);
		D2D1_POINT_2F left = D2D1::Point2F(cx - size, bottom_thick.y);

		CONNECT_POINTS(center, bottom);
		CONNECT_POINTS(bottom_thick, left);
	}
}