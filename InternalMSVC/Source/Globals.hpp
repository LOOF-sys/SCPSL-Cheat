#pragma once

struct Globals {
public:
	HANDLE myThread = 0; // Might be used for caller checks on hooked funcs
	HMODULE myModule = 0; // Can be used for the same reason

	ID3D11Device* device;
	IDXGISwapChain* swapChain;
	ID3D11DeviceContext* context;
	ID3D11RenderTargetView* renderTarget;

	bool IsConnected = false;
	Camera* MainCamera = nullptr;

	HWND GetWindow() {
		if (DXManager::GetUseHook())
			return DXManager::GetTargetWindow();
		else return DXManager::GetOverlayWindow();
	}
};

extern Globals* _g;