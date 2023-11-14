#include "../Source.hpp"

#pragma region Custom render target



#pragma endregion

ID2D1Factory* m_d2dFactory = nullptr;
CustomRenderTarget* m_d2dRenderTarget = nullptr;

__forceinline HRESULT CreateFactoryAndRenderTarget(IDXGISurface* surf) {
	HRESULT hr = S_OK;

	if (!m_d2dFactory) {
		hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory);
		if (FAILED(hr)) {
			logger->Error("Failed to create d2d factory");
			return -1;
		}
	}

	if (!m_d2dRenderTarget) {
		if (!surf)
			return -2;

		float dpiX = 0, dpiY = 0;
		//m_d2dFactory->GetDesktopDpi(&dpiX, &dpiY);
		dpiX = dpiY = GetDpiForWindow(_g->window);

		D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
			D2D1_RENDER_TARGET_TYPE_DEFAULT,
			D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED),
			dpiX,
			dpiY
		);

		hr = m_d2dFactory->CreateDxgiSurfaceRenderTarget(
			surf,
			&props,
			(ID2D1RenderTarget**)&m_d2dRenderTarget
		);

		if (FAILED(hr)) {
			return -3;
		}
	}

	return hr;
}

void D2DUtils::Present(IDXGISwapChain* swap, UINT sync, UINT flags) {
	static IDXGISurface* surface = nullptr;
	if (!surface) {
		HRESULT res = swap->GetBuffer(0, IID_PPV_ARGS(&surface));

		if (FAILED(res)) {
			logger->Error("Failed to get surface");
			return;
		}
	}

	if (FAILED(CreateFactoryAndRenderTarget(surface)))
		return;

	D2D1_SIZE_F size = m_d2dRenderTarget->GetSize();

	m_d2dRenderTarget->BeginDraw();
	m_d2dRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());

	int W = static_cast<int>(size.width);
	int H = static_cast<int>(size.height);

	//TODO: Call d2d renders

	HRESULT hr = m_d2dRenderTarget->EndDraw();

	if (hr == D2DERR_RECREATE_TARGET) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}
}
bool D2DUtils::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (!m_d2dRenderTarget)
		return false;

	return false;
}

CustomRenderTarget* D2DUtils::GetRenderTarget() {
	return m_d2dRenderTarget;
}