#pragma once

class Color;
class CustomRenderTarget : public ID2D1RenderTarget {
public:
	enum GradientFlow {
		LEFT_RIGHT = 1,
		TOP_BOTTOM = 2
	};

	bool CreateGradient(Color* color_arr, size_t color_len, ID2D1LinearGradientBrush** brush, GradientFlow flow);
};

namespace D2DUtils {
	void Present(IDXGISwapChain*, UINT, UINT);
	bool WndProc(HWND, UINT, WPARAM, LPARAM);

	CustomRenderTarget* GetRenderTarget();
}

namespace D3DUtils {
	enum Status {
		UnknownError = -1,
		NotSupportedError = -2,
		ModuleNotFound = -3,

		AlreadyInitializedError = -4,
		NotInitializedError = -5,

		Success = 0
	};

	Status Init();
	void Shutdown();

	Status Bind(uint16_t idx, void* func, void** orig);
	void Unbind(uint16_t idx);

	uint64_t* GetMethodsTable();
}