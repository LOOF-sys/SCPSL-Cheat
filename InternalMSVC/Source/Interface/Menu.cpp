#include "../Source.hpp"

Keybind* menuKey = nullptr;
bool MenuUI::Visible = true;

void MenuUI::Init() {
	menuKey = Keybind::CreateKeybind("MenuKey", Keybind::Keys::Insert, Keybind::KS_Toggle, true);
	menuKey->LinkTo(&Visible);
}

DWORD windowFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse;
void MenuUI::Render() {
	if (!Visible)
		return;

	ImGui::Begin("Chlapik Cheetos.pop", nullptr, windowFlags);
	ImGui::SetWindowSize(ImVec2(600, 600));

	ImGui::End();
}