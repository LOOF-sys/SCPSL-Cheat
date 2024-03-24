#pragma once

namespace D2DRenderer {
	static bool InitD2D();
	static void DestroyD2D();

	static void CreateD3DResources(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx);
	static void CreateSwapResources(IDXGISwapChain* swap, ID3D11RenderTargetView* rt, UINT w, UINT h);

	static bool Present(IDXGISwapChain* swap, UINT sync, UINT flags);
	//static bool WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // Unused

	static void DestroyD3DResources();
	static void DestroySwapResources();
}