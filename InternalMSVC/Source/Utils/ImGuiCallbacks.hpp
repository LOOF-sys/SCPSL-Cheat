#pragma once

namespace Callbacks {
	extern bool ImGuiInteraction;

	void InitImGui();
	void DestroyImGui();

	bool ImGuiPresent(IDXGISwapChain* swap, UINT sync, UINT flags);
	bool ImGuiWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

	void ImGuiD3DCreate(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx);
	void ImGuiD3DDestroy();
}