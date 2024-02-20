#include "../../Source.hpp"

#include "TabBase.hpp"
#include "MovementTab.hpp"

void MovementTab::Init() {
	Name = "Movement";
}

void MovementTab::Draw(DRAW_ARGS) {
	static Noclip* noclip = FeatureManager::GetFeature<Noclip>();
	ImGui::Checkbox("Noclip", &noclip->IsActive);
	ImGui::SameLine();
	ImGui::CKeybind(noclip->keybind);
}