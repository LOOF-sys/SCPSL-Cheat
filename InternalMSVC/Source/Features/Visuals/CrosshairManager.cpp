#include "../../Source.hpp"

#include "Crosshairs/CrosshairBase.hpp"
#include "Crosshairs/Hakac.hpp"

#pragma region Types & Definitions

#define mapType std::map<uint32_t, CrosshairBase*>
#define iterCrosses for (mapType::iterator it = crosshairs.begin(); it != crosshairs.end(); it++)

#pragma endregion
#pragma region Variables

static CrosshairManager* myInst = nullptr;

static uint32_t m_iCrossCount = 0;
static uint32_t m_iSelectedCrosshair = 0;
static mapType crosshairs;

static float m_fRotation = 45.f;

#pragma endregion
#pragma region Functions

__forceinline void AddCrosshair(CrosshairBase* c) {
	c->manager = myInst;
	crosshairs[m_iCrossCount++] = c;
}

#pragma endregion



void CrosshairManager::Start() {
	myInst = this;

	AddCrosshair(new CrosshairHakac());

	Config::AddEntry<bool>(hashWideString(L"Crosshair_active"), &IsActive);
	Config::AddEntry<bool>(hashWideString(L"Crosshair_rotation"), &crossDoRotation);
	Config::AddEntry<float>(hashWideString(L"Crosshair_speed"), &crossRotateSpeed);
	Config::AddColorEntry(hashWideString(L"Crosshair_color"), crossColor);
	Config::AddEntry<float>(hashWideString(L"Crosshair_size"), &crossSize);
	Config::AddEntry<float>(hashWideString(L"Crosshair_thickness"), &crossThickness);
}


#pragma region Rendering

void CrosshairManager::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive)
		return;

	iterCrosses {
		CrosshairBase* c = it->second;
		if (!c)
			continue;

		if (it->first == m_iSelectedCrosshair) {
			if (!myInst->crossDoRotation)
				m_fRotation = 0.f;
			else {
				m_fRotation += myInst->crossRotateSpeed * D2DRenderer::deltaTime * 100;
				if (m_fRotation >= 360)
					m_fRotation -= 360.f;
			}

			D2D1_POINT_2F center = D2D1::Point2F(w / 2, h / 2);

			D2D1_MATRIX_3X2_F oldMatrix;
			rt->GetTransform(&oldMatrix);
			if (myInst->crossDoRotation)
				rt->SetTransform(
					D2D1::Matrix3x2F::Rotation(
						m_fRotation,
						center
					)
				);

			c->OnRender(rt, center.x, center.y);
			if (myInst->crossDoRotation)
				rt->SetTransform(oldMatrix);

			break;
		}
	}
}
void CrosshairManager::RTDestroy() {
	if (crossColor)
		crossColor->InvalidateBrushes();

	iterCrosses {
		CrosshairBase* c = it->second;
		if (!c)
			continue;

		c->OnReset();
	}
}

#pragma endregion
