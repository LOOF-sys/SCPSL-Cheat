#include "../Source.hpp"

Keybind* explorerKey = nullptr;
bool ExplorerUI::Visible = false;

void ExplorerUI::Init() {
	explorerKey = Keybind::CreateKeybind("ExplorerKey", Keybind::Keys::Home, Keybind::KS_Toggle, false);
	explorerKey->LinkTo(&Visible);
}
void ExplorerUI::Render() {
	if (!Visible)
		return;

	ImGui::Begin("Explorer", nullptr, ImGuiWindowFlags_NoSavedSettings);
	ImGui::SetWindowSize(ImVec2(600, 600));

	ImGui::End();
}