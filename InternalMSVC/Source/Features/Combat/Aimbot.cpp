#include "../../Source.hpp"

#pragma region Types & Definitions

#define CAMERA_FOV 70.f
typedef bool(__stdcall* fClientCalcHit)(Il2CppObject* self, ShotMessage* message, void* vmeth);
typedef void(__stdcall* fGetRot)(Transform*, Quaternion*);

struct ClosestData {
public:
	ReferenceHub* hub;
	Il2CppWrapString* nick;
	ETeam team;

	float dist;
	float z;
};
struct DebugPoint {
public:
	Vector3 wpos;
	Vector3 spos;
};

#pragma endregion
#pragma region Variables

// Rendering stuff
static IDWriteTextFormat* m_txtFormat = nullptr; // Format for the layout
static IDWriteTextLayout* m_txtLayout = nullptr; // This displays the current target
static ReferenceHub* m_lastRenderedHub = nullptr;

#pragma endregion

Aimbot* myInst = nullptr;
float lastRadius = 0.f;
Vector2* lastCenter = nullptr;
ClosestData* closest = nullptr;

fClientCalcHit ptrMethod = nullptr;
fClientCalcHit oCCH = nullptr;

fGetRot fptrMethod = nullptr;
fGetRot oRot = nullptr;

Color* startCol = nullptr;
Color* angleCol = nullptr;
Color* endCol = nullptr;
DebugPoint* start = new DebugPoint();
DebugPoint* angle = new DebugPoint();
DebugPoint* end = new DebugPoint();

static ReferenceHub* myReferenceHub = nullptr;
RoundSummary* summary = nullptr;

bool modifyRot = false;
Transform* targetTransform = nullptr;
bool __stdcall hkClientCalcHit(Il2CppObject* self, ShotMessage* msg, void* vm) {
	if (!myInst || !myInst->IsActive)
		return oCCH(self, msg, vm);

	targetTransform = myReferenceHub->GetCamRef();
	modifyRot = true;
	bool res = oCCH(self, msg, vm);
	Vector3 forward = targetTransform->Forward(); // Debug thing
	modifyRot = false;

#pragma region Debug stuff

	if (myInst->debugMode) {
		start->wpos = msg->ShooterPosition.GetPosition(start->wpos);
		angle->wpos = targetTransform->GetPosition() + (msg->ShooterCamRot * Vector3(0, 0, myInst->angleLen));
		Vector3 rp2 = msg->TargetPosition.GetPosition(Vector3());
		if ((rp2.x + rp2.y + rp2.z) <= 0) {
			end->wpos = forward + targetTransform->GetPosition();
		}
		else {
			end->wpos = rp2;
		}
	}

#pragma endregion

	return res;
}
Vector3 GetHitboxOf(ReferenceHub* hub) {
	HitboxType hitbox = myInst->hitbox;
	if (hitbox == HitboxType_Body)
		return hub->GetTransform()->GetPosition();

	PlayerRoleManager* mngr = hub->GetRoleManager();
	if (mngr) {
		PlayerRoleBase* role = mngr->GetRole();
		if (role && role->GetRoleType() == ERoleType_SCP0492)
			return hub->GetTransform()->GetPosition();
	}

	Il2CppWrapArray* hitboxes = hub->GetGameObject()->GetComponents(HitboxIdentity::GetClass());
	if (!hitboxes)
		return hub->GetTransform()->GetPosition();

	for (size_t i = 0; i < hitboxes->max_len; i++) {
		HitboxIdentity* hb = hitboxes->GetValue<HitboxIdentity*>(i, nullptr);
		if (!hb)
			continue;

		if (hb->GetType() == hitbox)
			return hb->GetPosition();
	}

	return hub->GetTransform()->GetPosition();
}
void __stdcall hkGetRot(Transform* t, Quaternion* ret) {
	if (!myInst || !myInst->IsActive) {
		oRot(t, ret);
		return;
	}

	if (t == targetTransform && modifyRot) {
		if (!closest || !closest->hub) {
#if !PRODUCTION
			if (myInst && myInst->debugMode)
				logger->Error("No hub selected");
#endif // !PRODUCTION


			oRot(t, ret);
			return;
		}

		Quaternion rot = Quaternion::LookRotation(Quaternion(), GetHitboxOf(closest->hub) - targetTransform->GetPosition());
		
		ret->x = rot.x;
		ret->y = rot.y;
		ret->z = rot.z;
		ret->w = rot.w;
		return;
	}

	oRot(t, ret);
}

float CalculateDistance(float x1, float x2, float y1, float y2) {
	float x = abs(x1 - x2);
	float y = abs(y1 - y2);

	return sqrtf(x * x + y * y);
}

ETeam myTeamThisUpdate = ETeam_Dead;
void Aimbot::Start() {
	aimbotKey = Keybind::CreateKeybind("Aimbot", Keybind::Keys::K, Keybind::KS_Toggle);
	aimbotKey->LinkTo(&IsActive);

	myInst = this;
	if (!lastCenter)
		lastCenter = new Vector2();
	closest = new ClosestData();

	CallUpdatePlrs = true;

	startCol = Color32::ToNormal(255, 0, 0);
	angleCol = Color32::ToNormal(0, 255, 0);
	endCol = Color32::ToNormal(0, 0, 255);

	Config::AddEntry(hashWideString(L"Aimbot_active"), &IsActive);
	Config::AddKeybindEntry(hashWideString(L"Aimbot_key"), aimbotKey);
	Config::AddEntry(hashWideString(L"Aimbot_fov"), &aimbotFOV);
	Config::AddEntry(hashWideString(L"Aimbot_dclassteam8"), &dclassAsTeammate);
	Config::AddEntry(hashWideString(L"Aimbot_ff"), &friendlyFire);
	Config::AddEntry(hashWideString(L"Aimbot_silent"), &silentAim);
	Config::AddEntry<int>(hashWideString(L"Aimbot_hitbox"), (int*)&hitbox);
	Config::AddColorEntry(hashWideString(L"Aimbot_fovCol"), fovColor);
	Config::AddColorEntry(hashWideString(L"Aimbot_fovColSelected"), fovSelectedColor);

#pragma region Hooking Transform::forward

	//UnityEngine.Transform::get_rotation_Injected(UnityEngine.Quaternion&)
	/*Il2CppWrapImage* eu = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!eu)
		return;

	Il2CppWrapClass* transform = eu->GetClass(I2CHS("UnityEngine"), I2CHS("Transform"));
	if (!transform)
		return;

	Il2CppWrapProperty* rot = transform->GetProperty(I2CHS("rotation"));
	if (!rot)
		return;

	Il2CppWrapMethod* getRot = (Il2CppWrapMethod*)rot->get;
	fptrMethod = getRot->GetAs<fGetRot>();*/
	fptrMethod = (fGetRot)i2c_ctx->ResolveICall(I2CHS("UnityEngine.Transform"), I2CHS("get_rotation_Injected"));
	if (MH_CreateHook(fptrMethod, hkGetRot, (void**)&oRot) != MH_OK) {
#if !PRODUCTION
		logger->Error("[CCHR]: Failed");
#else
		logger->Error("[0x2_2]: 0x1");
#endif // !PRODUCTION

		return;
	}
	MH_STATUS status = MH_UNKNOWN;
	if ((status = MH_EnableHook(fptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[CCHR]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_2]: 0x2 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION


#pragma endregion

#pragma region Hooking client calc hit

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("InventorySystem.Items.Firearms.Modules"), I2CHS("StandardHitregBase"));
	if (!k)
		return;

	Il2CppWrapMethod* m = k->GetMethod(I2CHS("ClientCalculateHit"), Il2CppWrapMethodSig::CreateAsI64(1));
	if (!m)
		return;

	ptrMethod = m->GetAs<fClientCalcHit>();
	if (MH_CreateHook(ptrMethod, hkClientCalcHit, (void**)&oCCH) != MH_OK) {
#if !PRODUCTION
		logger->Error("[CCH]: Failed");
#else
		logger->Error("[0x2_2]: 0x3");
#endif // !PRODUCTION

		return;
	}
	if ((status = MH_EnableHook(ptrMethod)) != MH_OK && status != MH_ERROR_ENABLED)
#if !PRODUCTION
		logger->Error((std::string("[CCH]: enb failed: ") + MH_StatusToString(status)).c_str());
#else
		logger->Error((std::string("[0x2_2]: 0x4 - ") + MH_StatusToString(status)).c_str());
#endif // !PRODUCTION


#pragma endregion
}
void Aimbot::Update() {
	if (!IsActive || !_g->IsConnected)
		return;

	if (debugMode) {
		Camera* cam = Camera::GetMain();
		start->spos = cam->W2S(start->wpos);
		angle->spos = cam->W2S(angle->wpos);
		end->spos = cam->W2S(end->wpos);
	}

	myTeamThisUpdate = myReferenceHub->GetTeam();

	closest->hub = nullptr;
	closest->nick = nullptr;
	closest->dist = INFINITE;
	closest->z = INFINITE;
	closest->team = ETeam_Dead;
}
void Aimbot::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive)
		return;

	if (isLocal || !data.isAlive || !data.isVisible)
		return;

	ETeam team = data.team;
	if (!summary->IsRoundEnd())
		if (!friendlyFire && Feature::IsFriendly(myTeamThisUpdate, team, dclassAsTeammate))
			return;

	Vector3 spos = data.spos;
	float dist = CalculateDistance(spos.x, lastCenter->x, spos.y, lastCenter->y);
	if (dist > lastRadius)
		return;

	if ((closest->dist + closest->z) > (dist + spos.z)) {
		closest->dist = dist;
		closest->z = spos.z;
		closest->hub = data.hub;

		closest->nick = data.hub->GetNicknameSync()->GetDisplayName();
		closest->team = team;
	}
}
void Aimbot::OnConnect() {
	myReferenceHub = ReferenceHub::GetLocalHub();
	summary = RoundSummary::GetSingleton();
}

#pragma region Rendering

bool Aimbot::D2DInit() {
	if (!D2DRenderer::CreateFormat(L"Verdana", 20, &m_txtFormat)) {
#if !PRODUCTION
		logger->Error("[Aim]: Failed to creatre format");
#else
		logger->Error("[0x2_2]: 0x5");
#endif // !PRODUCTION
		return false;
	}

	return true;
}
void Aimbot::RTInit(CustomRenderTarget* rt) {
	if (!lastCenter)
		lastCenter = new Vector2();

	D2D1_SIZE_F size = rt->GetSize();

	lastCenter->x = size.width / 2.f;
	lastCenter->y = size.height / 2.f;
}

void Aimbot::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive)
		return;

	Color* col = myInst->fovColor;
	if (closest && closest->hub && closest->nick) {
		col = myInst->fovSelectedColor;

		IDWriteFactory* fac = D2DRenderer::GetWriteFactory();
		Il2CppWrapString* nick = closest->nick;

		HRESULT hr = S_OK;
		if (!m_txtLayout || m_lastRenderedHub != closest->hub) {
			if (m_txtLayout) {
				m_txtLayout->Release();
				m_txtLayout = nullptr;
			}

			hr = fac->CreateTextLayout(
				nick->GetString(),
				nick->len,
				m_txtFormat,
				w,
				h,
				&m_txtLayout
			);
		}

		Color* team = TeamToColor(closest->team);
		team->InvalidateBrushes();

		if (FAILED(hr))
			rt->DrawTextW(
				nick->GetString(),
				nick->len,
				m_txtFormat,
				D2D1::RectF(
					lastCenter->x - (nick->len * 15) / 2,
					h - 200,
					w,
					h
				),
				team->GetBrush(rt)
			);
		else {
			D2D1_POINT_2F origin = D2D1::Point2F(
				lastCenter->x,
				h - 200
			);
			DWRITE_TEXT_METRICS m{ 0 };
			m_txtLayout->GetMetrics(&m);
			origin.x -= m.width / 2;

			rt->DrawTextLayout(origin, m_txtLayout, team->GetBrush(rt));
		}
	}
SKIP_TARGET_TEXT:

	lastRadius = tanf((myInst->aimbotFOV * Deg2Rad) / 2) / tanf((CAMERA_FOV * Deg2Rad) / 2) * lastCenter->x;

	D2D1_POINT_2F center = D2D1::Point2F(
		lastCenter->x,
		lastCenter->y
	);
	D2D1_ELLIPSE circle = D2D1::Ellipse(center, lastRadius, lastRadius);
	rt->DrawEllipse(circle, col->GetBrush(rt));

#if !PRODUCTION
	if (myInst->debugMode) {
#define DEBUG_SIZE 15.f
		Vector3 s = start->spos;
		Vector3 e = end->spos;
		Vector3 a = angle->spos;
		if (s.z < 0 && e.z < 0)
			return;

		if (s.z < 0) {
			s.x = w - s.x;
			s.y = h - s.y;
		}
		if (e.z < 0) {
			e.x = w - e.x;
			e.y = h - e.y;
		}

		D2D1_POINT_2F p = D2D1::Point2F(s.x, h - s.y);
		D2D1_POINT_2F p2 = D2D1::Point2F(e.x, h - e.y);
		D2D1_POINT_2F p3 = D2D1::Point2F(a.x, h - a.y);

		rt->DrawLine(p, p2, col->GetBrush(rt), 2);
		if (s.z > e.z) {
			if (s.z > 0)
				rt->FillEllipse(D2D1::Ellipse(p, DEBUG_SIZE, DEBUG_SIZE), startCol->GetBrush(rt));
			if (e.z > 0)
				rt->FillEllipse(D2D1::Ellipse(p2, DEBUG_SIZE, DEBUG_SIZE), endCol->GetBrush(rt));
		}
		else {
			if (e.z > 0)
				rt->FillEllipse(D2D1::Ellipse(p2, DEBUG_SIZE, DEBUG_SIZE), endCol->GetBrush(rt));
			if (s.z > 0)
				rt->FillEllipse(D2D1::Ellipse(p, DEBUG_SIZE, DEBUG_SIZE), startCol->GetBrush(rt));
		}

		if (a.z > 0) {
			rt->DrawLine(p, p3, angleCol->GetBrush(rt));
			rt->DrawEllipse(D2D1::Ellipse(p3, DEBUG_SIZE, DEBUG_SIZE), angleCol->GetBrush(rt), 3);
		}
	}
#endif // !PRODUCTION
}

void Aimbot::RTDestroy() {
	if (fovColor)
		fovColor->InvalidateBrushes();
	if (fovSelectedColor)
		fovSelectedColor->InvalidateBrushes();
	if (angleCol)
		angleCol->InvalidateBrushes();
	if (startCol)
		startCol->InvalidateBrushes();
	if (endCol)
		endCol->InvalidateBrushes();
}
void Aimbot::D2DDestroy() {
	RTDestroy();

	if (m_txtLayout) {
		m_txtLayout->Release();
		m_txtLayout = nullptr;
	}

	if (fovColor) {
		delete fovColor;
		fovColor = nullptr;
	}
	if (fovSelectedColor) {
		delete fovSelectedColor;
		fovSelectedColor = nullptr;
	}
}

#pragma endregion
