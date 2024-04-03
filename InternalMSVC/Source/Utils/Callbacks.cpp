#include "../Source.hpp"

#define RGBToNormal(r, g, b) r / 255.f, g / 255.f, b / 255.f

#pragma region ImGui callbacks

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
bool Callbacks::ImGuiInteraction = false;

void Callbacks::InitImGui() {
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();
	
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
	io.SetPlatformImeDataFn = nullptr; // Fixes ImGui freezing the whole game

	// Style
	{
		style.WindowRounding = 5.f;
		style.FrameRounding = 3.f;
		style.PopupRounding = 2.f;

		style.ChildBorderSize = 0;
		style.FrameBorderSize = 1;
		style.WindowBorderSize = 2;
		style.ScrollbarSize = 5.f;

		style.ItemSpacing = ImVec2(0, 0);

		//3, 7, 252
		style.Colors[ImGuiCol_Border] = ImVec4(RGBToNormal(91, 24, 184), 1);
		style.Colors[ImGuiCol_TitleBg] = ImVec4(RGBToNormal(125, 37, 247), 1);

		// Slider
		style.Colors[ImGuiCol_SliderGrab] = ImVec4(RGBToNormal(120, 120, 120), 1);
		style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(RGBToNormal(200, 200, 200), 1);

		// Button
		style.Colors[ImGuiCol_Button] = ImVec4(0, 0, 0, 0);
		style.Colors[ImGuiCol_ButtonActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_ButtonHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		// Listbox
		style.Colors[ImGuiCol_Header] = ImVec4(RGBToNormal(70, 70, 70), 1);
		style.Colors[ImGuiCol_HeaderActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		// Elements
		style.Colors[ImGuiCol_FrameBg] = ImVec4(RGBToNormal(30, 30, 30), 1);
		style.Colors[ImGuiCol_FrameBgActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		style.Colors[ImGuiCol_CheckMark] = ImVec4(RGBToNormal(200, 200, 200), 1);
	}
}
void Callbacks::DestroyImGui() {
	ImGui::DestroyContext();
}

bool Callbacks::ImGuiPresent(IDXGISwapChain* swap, UINT sync, UINT flags) {
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	MenuUI::Render();
	ExplorerUI::Render();

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return false;
}
bool Callbacks::ImGuiWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	if (ImGui::GetCurrentContext() == 0)
		return false;
	ImGuiIO& io = ImGui::GetIO();
	if (!io.BackendPlatformUserData)
		return false;

	if (!ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp) && ImGuiInteraction) {
		ImGuiInteraction = false;
		return true;
	}

	return false;
}

void Callbacks::ImGuiD3DCreate(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx) {
	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(device, ctx);
}
void Callbacks::ImGuiD3DDestroy() {
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
}

#pragma endregion
