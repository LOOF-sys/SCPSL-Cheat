#include "../../Source.hpp"

#include "TabBase.hpp"
#include "AudioTab.hpp"

static const char* tabs[] = { "General", "Misc" };
void AudioTab::Init() {
	Name = "Audio";

	subTabsCnt = 2;
	subTabs = tabs;
}

#pragma region Tabs

static void Draw_General(DRAW_ARGS) {
	static MPFuckery* dist = AudioManager::GetFeature<MPFuckery>();
	static MicFakecrash* fcrash = AudioManager::GetFeature<MicFakecrash>();

	ImGui::Checkbox("Hear my self", &AudioManager::hearMySelf);
	ImGui::SameLine();
	ImGui::CKeybind(AudioManager::hearMySelfKeybind);
	MenuUI::AddSpacing();

	ImGui::Checkbox("Mic distortion", &dist->IsActive);
	MenuUI::AddSubSpacing();
	ImGui::SliderFloat("Distortion", &dist->Multiplier, 1, 1000, "%.3f", ImGuiSliderFlags_NoInput);

	MenuUI::AddSpacing();

	ImGui::Checkbox("Fake crash", &fcrash->IsActive);
	ImGui::SameLine();
	ImGui::CKeybind(fcrash->activateKey);

	MenuUI::AddSubSpacing();
	if (ImGui::SliderInt("Buffer count", &fcrash->buffersCnt, 1, 100, "%d", ImGuiSliderFlags_NoInput))
		fcrash->Clear();
}
static void Draw_Misc(DRAW_ARGS) {
	ImGui::Text("Add something here...");
}

#pragma endregion

void AudioTab::Draw(DRAW_ARGS) {
	switch (selectedTab)
	{
	case 0:
		Draw_General(draw, pos, size, csize);
		break;
	case 1:
		Draw_Misc(draw, pos, size, csize);
		break;
	}
}