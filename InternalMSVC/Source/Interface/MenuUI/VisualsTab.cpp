#include "../../Source.hpp"

#include "TabBase.hpp"
#include "VisualsTab.hpp"

static const char* tabs[] = { "World", "ESP", "Chams", "Misc" };
void VisualsTab::Init() {
	Name = "Visuals";

	subTabsCnt = 4;
	subTabs = tabs;
}

#pragma region Tabs

static void Draw_World(DRAW_ARGS) {
	static Ambient* amb = FeatureManager::GetFeature<Ambient>();
	static NoFog* fog = FeatureManager::GetFeature<NoFog>();

	MenuUI::AddStreamProofWarn();
	if (ImGui::Checkbox("Ambient", &amb->IsActive))
		amb->SetToggle(amb->IsActive);

	ImGui::Dummy(ImVec2(0, 4));

	MenuUI::AddStreamProofWarn();
	if (ImGui::Checkbox("No fog", &fog->IsActive))
		fog->SetToggle(fog->IsActive);
}

static void Draw_ESP(DRAW_ARGS) {
	static PlayerESP* pesp = FeatureManager::GetFeature<PlayerESP>();

	if (ImGui::Checkbox("Player ESP", &pesp->IsActive))
		pesp->SetToggle(pesp->IsActive);
}

static void Draw_Chams(DRAW_ARGS) {
	ImGui::Text("Comming soon negri!");
}

static void Draw_Misc(DRAW_ARGS) {
	static PlayerList* plist = FeatureManager::GetFeature<PlayerList>();

	ImGui::Text("Panic button");
	ImGui::SameLine();
	ImGui::CKeybind(Hooks::panic);

	ImGui::Dummy(ImVec2(0, 4));

	ImGui::Checkbox("Player list", &plist->IsActive);
	if (plist->IsActive) {
		ImGui::Dummy(ImVec2(4, 0));
		ImGui::SameLine();
		ImGui::Checkbox("Anti-FilmMaker", &plist->antiFilmMaker);
	}

	ImGui::Dummy(ImVec2(0, 4));
	ImGui::Checkbox("Feature view", &FeatureView::Visible);
	ImGui::Dummy(ImVec2(0, 4));
	ImGui::Checkbox("Show audio features", &FeatureView::ShowAudio);
}

#pragma endregion

void VisualsTab::Draw(DRAW_ARGS) {
	switch (selectedTab)
	{
	case 0:
		Draw_World(draw, pos, size);
		break;
	case 1:
		Draw_ESP(draw, pos, size);
		break;
	case 2:
		Draw_Chams(draw, pos, size);
		break;
	case 3:
		Draw_Misc(draw, pos, size);
		break;
	}
}