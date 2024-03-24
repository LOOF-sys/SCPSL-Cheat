#pragma once

class Color;
class CustomRenderTarget : public ID2D1RenderTarget {
public:
	enum GradientFlow {
		LEFT_RIGHT = 1,
		TOP_BOTTOM = 2
	};

	bool CreateGradient(Color* color_arr, size_t color_len, ID2D1LinearGradientBrush** brush, GradientFlow flow);
	bool CreateFormat(const wchar_t* font, UINT fontSize, IDWriteTextFormat** format, DWRITE_FONT_WEIGHT fw = DWRITE_FONT_WEIGHT_NORMAL);
	void CalcTextSize(const wchar_t* str, IDWriteTextFormat* format, IDWriteTextLayout** layout, DWRITE_TEXT_METRICS* out);

	void UpdateCamera();
	Camera* GetCamera();
};

namespace D2DUtils {
	bool D2DPresent(IDXGISwapChain*, UINT, UINT);
	bool D2DWndProc(HWND, UINT, WPARAM, LPARAM);

	ID2D1Factory* GetFactory();
	IDWriteFactory* GetWriteFactory();
	CustomRenderTarget* GetRenderTarget();

	// This function should be called from the same thread as Present
	// otherwise crashes or something else can happen
	void InvalidateSurface();
}