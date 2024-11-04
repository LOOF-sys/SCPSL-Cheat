#include "../../Source.hpp"

#include "TabBase.hpp"
#include "MovementTab.hpp"

void MovementTab::Init() {
	Name = "Movement";
}

void MovementTab::Draw(DRAW_ARGS) {
	static Noclip* noclip = FeatureManager::GetFeature<Noclip>();
	static BHop* bhop = FeatureManager::GetFeature<BHop>();
	static BigStep* step = FeatureManager::GetFeature<BigStep>();

	MenuUI::AddStreamProofWarn();
	ImGui::Checkbox("Noclip", &noclip->IsActive);
	ImGui::SameLine();
	ImGui::CKeybind(noclip->keybind);

	MenuUI::AddSpacing();

	ImGui::Checkbox("BHop", &bhop->IsActive);

	MenuUI::AddSpacing();
	
	if (ImGui::Checkbox("Big Step", &step->IsActive))
		if (step->IsActive)
			step->OnEnable();
		else step->OnDisable();
	ImGui::SameLine();
	ImGui::CKeybind(step->keybind);
}