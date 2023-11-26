#include "../../Source.hpp"

Aimbot* myInst = nullptr;
Camera* cam = nullptr;

float closest = 1000;
ReferenceHub* targetPlayer = nullptr;

void Aimbot::Start() {
	aimbotKey = Keybind::CreateKeybind("Aimbot", Keybind::Keys::None, Keybind::KS_Toggle);
	aimbotKey->LinkTo(&IsActive);

	myInst = this;

	CallUpdatePlrs = true;
}
void Aimbot::Update() {
	if (!IsActive)
		return;

	closest = 1000;
	targetPlayer = nullptr;
}
void Aimbot::UpdateWithPlr(ReferenceHub* hub, bool isLocal) {
	if (!IsActive || !cam)
		return;

	if (isLocal || !hub->IsAlive())
		return;

	Vector3 pos = hub->GetTransform()->GetPosition() + Vector3(0, 0.5f, 0);
	Vector3 spos = cam->W2S(pos);
	if (spos.z < 0)
		return;

	float distFromCenter = sqrtf(spos.x * spos.x + spos.y * spos.y);
	if (closest > distFromCenter) {
		closest = distFromCenter;
		targetPlayer = hub;
	}
}

void Aimbot::OnConnect() {
	cam = Camera::GetMain();
}
void Aimbot::OnDisconnect() {
	cam = nullptr;
}

static IDWriteTextFormat* txtFormat = nullptr;
void Aimbot::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst->IsActive)
		return;

	if (!cam)
		return;

	float camFOV = cam->GetFOV();
	float radius = tanf((myInst->aimbotFOV * Deg2Rad) / 2) / tanf((camFOV * Deg2Rad) / 2) * (w / 2);

	D2D1_POINT_2F center = D2D1::Point2F(w / 2, h / 2);
	ID2D1SolidColorBrush* brush = myInst->fovColor->GetBrush(rt);

	D2D1_ELLIPSE ell = D2D1::Ellipse(center, radius, radius);
	rt->DrawEllipse(ell, brush);
}