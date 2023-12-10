#include "../../Source.hpp"

#define CAMERA_FOV 70.f

Aimbot* myInst = nullptr;
Camera* cam = nullptr;

float CalculateDistance(float x1, float x2, float y1, float y2) {
	float x = abs(x1 - x2);
	float y = abs(y1 - y2);

	return sqrtf(x * x + y * y);
}

void Aimbot::Start() {
	aimbotKey = Keybind::CreateKeybind("Aimbot", Keybind::Keys::K, Keybind::KS_Toggle);
	aimbotKey->LinkTo(&IsActive);

	myInst = this;

	CallUpdatePlrs = true;
}
void Aimbot::Update() {
	if (!IsActive)
		return;
}
void Aimbot::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive || !cam)
		return;

	if (isLocal && !data.isAlive)
		return;

	
}

static IDWriteTextFormat* txtFormat = nullptr;
void Aimbot::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst->IsActive)
		return;

	if (!rt->CreateFormat(L"Verdana", 22, &txtFormat)) {
		logger->Error("PE: Failed to create format");
		return;
	}

	float radius = tanf((myInst->aimbotFOV * Deg2Rad) / 2) / tanf((CAMERA_FOV * Deg2Rad) / 2) * (w / 2);

	D2D1_POINT_2F center = D2D1::Point2F(w / 2, h / 2);
	ID2D1SolidColorBrush* brush = myInst->fovColor->GetBrush(rt);

	D2D1_ELLIPSE ell = D2D1::Ellipse(center, radius, radius);
	rt->DrawEllipse(ell, brush);

	
}