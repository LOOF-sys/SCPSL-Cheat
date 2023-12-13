#include "../../Source.hpp"

struct ClosestData {
public:
	ReferenceHub* hub;
	Il2CppWrapString* nick;

	float dist;
	float z;
};

#define CAMERA_FOV 70.f
typedef bool(__fastcall* fClientCalcHit)(Il2CppObject* self, ShotMessage* message, void* vmeth);

Aimbot* myInst = nullptr;
Vector2* lastCenter = nullptr;
ClosestData* closest = nullptr;

fClientCalcHit ptrMethod = nullptr;
fClientCalcHit oCCH = nullptr;

bool __fastcall hkClientCalcHit(Il2CppObject* self, ShotMessage* msg, void* vm) {
	std::cout << "Shot a bullet" << std::endl;

	if (!myInst || !myInst->IsActive)
		return oCCH(self, msg, vm);

	return oCCH(self, msg, vm);
}

float CalculateDistance(float x1, float x2, float y1, float y2) {
	float x = abs(x1 - x2);
	float y = abs(y1 - y2);

	return sqrtf(x * x + y * y);
}

void Aimbot::Start() {
	aimbotKey = Keybind::CreateKeybind("Aimbot", Keybind::Keys::K, Keybind::KS_Toggle);
	aimbotKey->LinkTo(&IsActive);

	myInst = this;
	lastCenter = new Vector2();
	closest = new ClosestData();

	CallUpdatePlrs = true;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("InventorySystem.Items.Firearms.Modules"), I2CHS("StandardHitregBase"));
	if (!k)
		return;

	Il2CppWrapMethod* m = k->GetMethod(I2CHS("ClientCalculateHit"), 1);
	if (!m)
		return;

	ptrMethod = m->GetAs<fClientCalcHit>();
	if (MH_CreateHook(ptrMethod, hkClientCalcHit, (void**)&oCCH) != MH_OK) {
		logger->Error("[CCH]: Failed");
		return;
	}
	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
		logger->Error((std::string("[CCH]: enb failed: ") + MH_StatusToString(status)).c_str());
}
void Aimbot::Update() {
	if (!IsActive)
		return;

	closest->hub = nullptr;
	closest->nick = nullptr;
	closest->dist = INFINITE;
	closest->z = INFINITE;
}
void Aimbot::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive)
		return;

	if (isLocal || !data.isAlive || !data.isVisible)
		return;

	Vector3 spos = data.spos;
	float dist = CalculateDistance(spos.x, lastCenter->x, spos.y, lastCenter->y);
	if ((closest->dist + closest->z) > (dist + spos.z)) {
		closest->dist = dist;
		closest->z = spos.z;
		closest->hub = data.hub;

		closest->nick = data.hub->GetNicknameSync()->GetDisplayName();
	}
}

static IDWriteTextFormat* txtFormat = nullptr;
void Aimbot::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst->IsActive)
		return;

	if (!rt->CreateFormat(L"Verdana", 20, &txtFormat)) {
		logger->Error("PE: Failed to create format");
		return;
	}

	float radius = tanf((myInst->aimbotFOV * Deg2Rad) / 2) / tanf((CAMERA_FOV * Deg2Rad) / 2) * (w / 2);

	D2D1_POINT_2F center = D2D1::Point2F(lastCenter->x = (w / 2), lastCenter->y = (h / 2));
	ID2D1SolidColorBrush* brush = myInst->fovColor->GetBrush(rt);

	D2D1_ELLIPSE ell = D2D1::Ellipse(center, radius, radius);
	rt->DrawEllipse(ell, brush);

	if (!myInst->debugMode)
		return;

	if (!closest || closest->dist > radius)
		return;
	if (!closest->hub || !closest->nick)
		return;

	Il2CppWrapString* nick = closest->nick;
	rt->DrawTextW(nick->GetString(), nick->len, txtFormat, D2D1::RectF((w / 2) - ((nick->len * 15) / 2), h - 200, w, h), brush);
}