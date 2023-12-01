#include "../../Source.hpp"

#define CAMERA_FOV 70.f

struct ClosestData {
public:
	float Dist;
	Vector3 spos;
};

Aimbot* myInst = nullptr;
Camera* cam = nullptr;

ClosestData* closest = nullptr;
ReferenceHub* targetPlayer = nullptr;

float CalculateDistance(float x1, float x2, float y1, float y2) {
	float x = abs(x1 - x2);
	float y = abs(y1 - y2);

	return sqrtf(x * x + y * y);
}

void Aimbot::Start() {
	aimbotKey = Keybind::CreateKeybind("Aimbot", Keybind::Keys::K, Keybind::KS_Toggle);
	aimbotKey->LinkTo(&IsActive);

	myInst = this;
	closest = new ClosestData();

	CallUpdatePlrs = true;
}
void Aimbot::Update() {
	if (!IsActive)
		return;

	closest->Dist = INFINITE;
	closest->spos = { (float)INFINITE, (float)INFINITE, (float)INFINITE };

	targetPlayer = nullptr;
}
void Aimbot::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive || !cam)
		return;

	if (isLocal && !data.isAlive)
		return;

	/*Vector3 pos = hub->GetTransform()->GetPosition() + Vector3(0, 0.5f, 0);
	Vector3 spos = cam->W2S(pos);
	if (spos.z < 0)
		return;

	float distFromCenter = roundf(sqrtf(spos.x * spos.x + spos.y * spos.y));
	if (closest->Dist > distFromCenter) {
		closest->Dist = distFromCenter;
		closest->spos = spos;

		targetPlayer = hub;
	}
	if (closest->Dist == distFromCenter && closest->spos.z < spos.z) {
		closest->Dist = distFromCenter;
		closest->spos = spos;

		targetPlayer = hub;
	}*/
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

	/*if (!targetPlayer)
		return;

	Vector3 spos = closest->spos;
	float dist = CalculateDistance(center.x, spos.x, center.y, spos.y);

	if (dist > radius) {
		if (myInst->debugMode) {
			NicknameSync* ns = targetPlayer->GetNicknameSync();
			Il2CppWrapString* nick = ns->GetDisplayName();

			char* name = nick->GetStringAnsi(true);
			std::cout << "Radius: " << radius << ", Dist: " << dist << ", Z: " << closest->spos.z << " Name: " << name << std::endl;
			delete[] name;
		}

		return;
	}

	{
		NicknameSync* ns = targetPlayer->GetNicknameSync();
		Il2CppWrapString* nick = ns->GetDisplayName();

		D2D1_RECT_F box = D2D1::RectF(0, 0, w, 24);
		rt->DrawTextW(nick->GetString(), nick->len, txtFormat, box, brush);
	}*/
}