#include "../../Source.hpp"

#include "TabBase.hpp"
#include "CombatTab.hpp"

static const char* tabs[] = { "Aimbot", "Recoil" };
void CombatTab::Init() {
	Name = "Combat";

	subTabsCnt = 2;
	subTabs = tabs;
}

#pragma region Tabs

static const char* hitboxes[] = { "Body", "Limb", "Head" };
static void Draw_Aimbot(DRAW_ARGS) {
    static Aimbot* aim = FeatureManager::GetFeature<Aimbot>();

    ImGui::Checkbox("Aimbot", &aim->IsActive);
    ImGui::SameLine();
    ImGui::CKeybind(aim->aimbotKey);

    ImGui::Dummy(ImVec2(0, 4));
    {
        if (ImGui::BeginCombo("Hitbox", hitboxes[(int)aim->hitbox])) {
            ImGui::Dummy(ImVec2(0, 4));

            bool changed = false;
            for (int i = 0; i < 3; i++) {
                ImGui::PushID(i);

                bool selected = i == (int)aim->hitbox;
                if (ImGui::Selectable(hitboxes[i], selected)) {
                    changed = true;
                    aim->hitbox = (HitboxType)i;
                }

                if (selected)
                    ImGui::SetItemDefaultFocus();

                ImGui::PopID();
            }

            ImGui::Dummy(ImVec2(0, 4));

            ImGui::EndCombo();

            if (changed)
                ImGui::MarkItemEdited(ImGui::GetCurrentContext()->LastItemData.ID);
        }
    }

    ImGui::Dummy(ImVec2(0, 4));
    ImGui::Checkbox("D-Class as team", &aim->dclassAsTeammate);

    ImGui::Dummy(ImVec2(0, 4));
    ImGui::Checkbox("Team kill", &aim->friendlyFire);

    ImGui::Dummy(ImVec2(0, 4));
    ImGui::SliderInt("FOV", &aim->aimbotFOV, 1, 90, "%d", ImGuiSliderFlags_NoInput);

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(4, 0));
    ImGui::SameLine();
    if (ImGui::ColorEdit3("##fov", &aim->fovColor->r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
        aim->fovColor->UpdateBrushes();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(4, 0));
    ImGui::SameLine();
    if (ImGui::ColorEdit3("##fovselected", &aim->fovSelectedColor->r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
        aim->fovSelectedColor->UpdateBrushes();
}

static void Draw_Recoil(DRAW_ARGS) {
    static RecoilReducer* reducer = FeatureManager::GetFeature<RecoilReducer>();

    if (ImGui::Checkbox("Recoil reducer", &reducer->IsActive))
        reducer->SetToggle(reducer->IsActive);

    if (!reducer->IsActive)
        ImGui::BeginDisabled();

    ImGui::Dummy(ImVec2(0, 4));
    ImGui::Checkbox("No Recoil", &reducer->noRecoil);
    ImGui::Dummy(ImVec2(0, 4));
    if (reducer->noRecoil)
        ImGui::BeginDisabled();
    ImGui::SliderFloat("Reduction", &reducer->reduction, 1, 10, "%.3f", ImGuiSliderFlags_NoInput);
    if (reducer->noRecoil)
        ImGui::EndDisabled();

    if (!reducer->IsActive)
        ImGui::EndDisabled();
}

#pragma endregion

void CombatTab::Draw(DRAW_ARGS) {
	switch (selectedTab)
	{
	case 0:
		Draw_Aimbot(draw, pos, size);
		break;
	case 1:
		Draw_Recoil(draw, pos, size);
		break;
	}
}