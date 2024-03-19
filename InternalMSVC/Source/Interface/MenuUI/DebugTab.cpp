#include "../../Source.hpp"

#include "TabBase.hpp"
#include "DebugTab.hpp"

#if !PRODUCTION

void DebugTab::Init() {
	Name = "Debug";
}

void DebugTab::Draw(DRAW_ARGS) {
	if (ImGui::Button("Clear caches")) {
		Il2CppWrapClass::Dispose();
		HashSet::ClearCache();
	}

	ImGui::Dummy(ImVec2(0, 8));

	ImGui::Checkbox("FM Debug", &FeatureManager::debugMode);
	ImGui::Dummy(ImVec2(0, 4));
	ImGui::Checkbox("AM Debug", &AudioManager::debugMode);

	ImGui::Dummy(ImVec2(0, 8));

	static Aimbot* aim = FeatureManager::GetFeature<Aimbot>();
	ImGui::Checkbox("Aim debug", &aim->debugMode);
	ImGui::Dummy(ImVec2(0, 4));
	ImGui::SliderFloat("Len", &aim->angleLen, 1, 50);

	ImGui::Dummy(ImVec2(0, 8));

	ImGui::Checkbox("Turn off icons", &MenuUI::turnOffIcons);
}

#endif