#pragma once

class Color {
public:
	float r;
	float g;
	float b;
	float a;

	Color();
	Color(float r, float g, float b);
	Color(float r, float g, float b, float a);

	__forceinline virtual Color Normalize();
	virtual void FromHSV(float h, float s, float v);

	__forceinline virtual D2D1_COLOR_F ToD2D();
	__forceinline virtual ImVec4 ToImGui();

	// Should be used on colors that are used for gradients
	// so the gradient can be invalidated
	__forceinline void LinkToGradient(ID2D1LinearGradientBrush** brush);
	__forceinline void RemoveGradientLink();

	// Used for getting the D2D brush of the color
	virtual ID2D1SolidColorBrush* GetBrush(CustomRenderTarget* rt);
	virtual void UpdateBrushes();

	void InvalidateBrushes(bool invalidateOwn = true);

protected:
	ID2D1SolidColorBrush* m_pBrush = nullptr;
	ID2D1LinearGradientBrush** m_pGradientBrush = nullptr;
};

class Color32 : public Color {
public:
	static Color* ToNormal(byte r, byte g, byte b, byte a = 255) {
		return new Color(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
	}

	Color32();
	Color32(byte r, byte g, byte b);
	Color32(byte r, byte g, byte b, byte a);

	__forceinline Color Normalize() override;
	void FromHSV(float h, float s, float v) override;

	__forceinline D2D1_COLOR_F ToD2D() override;
	__forceinline ImVec4 ToImGui() override;

	ID2D1SolidColorBrush* GetBrush(CustomRenderTarget* rt) override;
	void UpdateBrushes() override;
};