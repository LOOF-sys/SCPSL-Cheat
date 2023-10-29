#pragma once

typedef HRESULT(__stdcall* fPresent)(IDXGISwapChain*, UINT, UINT);
typedef LRESULT(__stdcall* fWNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef HRESULT(__stdcall* fResizeBuffers)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);

namespace Hooks {
	extern fPresent oPresent;
	extern fResizeBuffers oResizeBuffers;
	extern fWNDPROC oWNDPROC;

	HRESULT hkPresent(IDXGISwapChain*, UINT, UINT);
	HRESULT hkResizeBuffers(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
	LRESULT hkWndProc(HWND, UINT, WPARAM, LPARAM);

	void HookDX();
}