#pragma once

typedef HRESULT(WINAPI* fPresent)(IDXGISwapChain*, UINT, UINT);
typedef LRESULT(WINAPI* fWNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef HRESULT(WINAPI* fResizeBuffers)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);

namespace Hooks {
	extern Keybind* panic;

	extern fPresent oPresent;
	extern fResizeBuffers oResizeBuffers;
	extern fWNDPROC oWNDPROC;

	HRESULT WINAPI hkPresent(IDXGISwapChain*, UINT, UINT);
	HRESULT WINAPI hkResizeBuffers(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
	LRESULT WINAPI hkWndProc(HWND, UINT, WPARAM, LPARAM);

	void HookDX();
}