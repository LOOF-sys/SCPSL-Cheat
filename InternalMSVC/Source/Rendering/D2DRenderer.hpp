#pragma once

using std::chrono::high_resolution_clock;
#define CAlC_DELTA(fps) 1.f / (float)fps

namespace D2DRenderer {
	extern high_resolution_clock::time_point lastTime;
	extern float deltaTime;

	bool InitD2D();
	void DestroyD2D();

	void CreateSwapResources(IDXGISwapChain* swap, ID3D11RenderTargetView* rt, UINT w, UINT h);

	bool Present(IDXGISwapChain* swap, UINT sync, UINT flags);

	void DestroySwapResources();

	ID2D1Factory* GetD2DFactory();
	IDWriteFactory* GetWriteFactory();

	// Formats that have been received from this function should not be released
	bool CreateFormat(uint64_t fontHash, UINT fontsize, IDWriteTextFormat** format, const wchar_t* fontname, DWRITE_FONT_WEIGHT fw = DWRITE_FONT_WEIGHT_NORMAL);
	__forceinline bool CreateFormat(const wchar_t* font, UINT fontsize, IDWriteTextFormat** format, DWRITE_FONT_WEIGHT fw = DWRITE_FONT_WEIGHT_NORMAL) {
		return CreateFormat(hashWideString(font), fontsize, format, font, fw);
	}

	void ClearFormatCache();
}