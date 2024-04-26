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

	MenuUI::AddSpacing();

	MenuUI::AddStreamProofWarn();
	if (ImGui::Checkbox("No fog", &fog->IsActive))
		fog->SetToggle(fog->IsActive);
}
static void Draw_ESP(DRAW_ARGS) {
	static ShowLarryExits* slexits = FeatureManager::GetFeature<ShowLarryExits>();
	static PlayerESP* pesp = FeatureManager::GetFeature<PlayerESP>();

	ImGui::Checkbox("Show PD exits", &slexits->IsActive);

	MenuUI::AddSpacing();

	if (ImGui::Checkbox("Player ESP", &pesp->IsActive))
		pesp->SetToggle(pesp->IsActive);
}
static void Draw_Chams(DRAW_ARGS) {
	ImGui::Text("Comming soon negri!");
}
static void Draw_Misc(DRAW_ARGS) {
	static PlayerList* plist = FeatureManager::GetFeature<PlayerList>();
	static CrosshairManager* cross = FeatureManager::GetFeature<CrosshairManager>();

	ImGui::Text("Panic button");
	ImGui::SameLine();
	ImGui::CKeybind(panicKey);

	MenuUI::AddSpacing();

	ImGui::Checkbox("Player list", &plist->IsActive);
	if (plist->IsActive) {
		MenuUI::AddSubSpacing();

		ImGui::Dummy(ImVec2(4, 0));
		ImGui::SameLine();
		ImGui::Checkbox("Anti-FilmMaker", &plist->antiFilmMaker);
	}

	MenuUI::AddSpacing();

	ImGui::Checkbox("Feature view", &FeatureView::Visible);
	ImGui::Dummy(ImVec2(0, 4));
	ImGui::Checkbox("Show audio features", &FeatureView::ShowAudio);

	MenuUI::AddSpacing();

	// Crosshair
	{
		ImGui::BeginGroupbox();

		ImGui::Dummy(ImVec2(0, 5));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::Checkbox("Enable crosshair", &cross->IsActive);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(4, 0));
		ImGui::SameLine();
		if (ImGui::ColorEdit3("##fov", &cross->crossColor->r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
			cross->crossColor->UpdateBrushes();
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		MenuUI::AddSubSpacing();

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::Checkbox("Enable rotation", &cross->crossDoRotation);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		MenuUI::AddSubSpacing();

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::SliderFloat("Speed", &cross->crossRotateSpeed, 0.1, 10);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		MenuUI::AddSubSpacing();

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::SliderFloat("Size", &cross->crossSize, 1, 100);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		MenuUI::AddSubSpacing();

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::SliderFloat("Thickness", &cross->crossThickness, 1, 10);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		MenuUI::AddSubSpacing();

		// Crosshair types
		/*{
			ImGui::Dummy(ImVec2(5, 0));
			ImGui::SameLine();
			ImGui::BeginGroupbox();

			ImGui::Dummy(ImVec2(0, 5));

			ImGui::EndGroupbox("Types");
			ImGui::SameLine();
			ImGui::Dummy(ImVec2(5, 0));
		}*/

		ImGui::EndGroupbox("Crosshair");
	}

	MenuUI::AddSpacing();

	// Renderer picker
	{
		bool hideOverlay = DXManager::GetHideOverlay();

		if (DXManager::GetUseOverlay()) {
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(250, 220, 0, 255)));
			ImGui::Text("Overlay can be seen if you screen share only the game's window!");
			ImGui::Text("Even when using hide overlay");
			ImGui::PopStyleColor();
		}

		ImGui::BeginGroupbox();

		ImGui::Dummy(ImVec2(0, 5));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (ImGui::RadioButton("Hook", DXManager::GetUseHook()))
			CreateThread(0, 0, (LPTHREAD_START_ROUTINE)DXManager::SetUseHook, (void*)true, 0, 0);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));

		ImGui::Dummy(ImVec2(0, 2));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (ImGui::RadioButton("Overlay", DXManager::GetUseOverlay()))
			CreateThread(0, 0, (LPTHREAD_START_ROUTINE)DXManager::SetUseOverlay, (void*)true, 0, 0);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));

		ImGui::Dummy(ImVec2(0, 2));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (ImGui::Checkbox("Hide overlay", &hideOverlay))
			DXManager::SetHideOverlay(hideOverlay);
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));

		ImGui::Dummy(ImVec2(0, 5));

		ImGui::EndGroupbox("Renderer");
	}
}

#pragma endregion

void VisualsTab::Draw(DRAW_ARGS) {
	switch (selectedTab)
	{
	case 0:
		Draw_World(draw, pos, size, csize);
		break;
	case 1:
		Draw_ESP(draw, pos, size, csize);
		break;
	case 2:
		Draw_Chams(draw, pos, size, csize);
		break;
	case 3:
		Draw_Misc(draw, pos, size, csize);
		break;
	}
}