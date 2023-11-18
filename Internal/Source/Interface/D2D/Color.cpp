#include "..\..\Source.hpp"
#include "..\DXUtils.hpp"
#include "imgui/imgui.h"

__forceinline void HSVHelper(float h, float s, float v, float* r, float* g, float* b) {
	// We dont need to check if the float*'s are valid as its
	// an internal function

	if (s == 0)
		*r = *g = *b = v;
	else if (v == 0)
		*r = *g = *b = 0;
	else {
		float num = h * 6;
		int num2 = (int)floor(num);
		float num3 = num - num2;
		float num4 = v * (1 - s);
		float num5 = v * (1 - s * num3);
		float num6 = v * (1 - s * (1 - num3));

		switch (num2)
		{
		case 0: {
			*r = v;
			*g = num4;
			*b = num5;

			break;
		}
		case 1: {
			*r = v;
			*g = num6;
			*b = num4;

			break;
		}
		case 2: {
			*r = num5;
			*g = v;
			*b = num4;
		}
		case 3: {
			*r = num4;
			*g = v;
			*b = num6;

			break;
		}
		case 4: {
			*r = num4;
			*g = num5;
			*b = v;

			break;
		}
		case 5: {
			*r = num6;
			*g = num4;
			*b = v;

			break;
		}
		case 6: {
			*r = v;
			*g = num4;
			*b = num5;

			break;
		}
		case 7: {
			*r = v;
			*g = num6;
			*b = num4;

			break;
		}
		}
	}
}

ID2D1SolidColorBrush* BrushHelper(CustomRenderTarget* rt, Color* c) {
	ID2D1SolidColorBrush* scb = nullptr;
	HRESULT res = rt->CreateSolidColorBrush(c->ToD2D(), &scb);
	if (FAILED(res))
		return nullptr;

	return scb;
}

// Color

Color::Color() {
	r = 0;
	g = 0;
	b = 0;
	a = 1;
}
Color::Color(float r, float g, float b) {
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = 1;
}
Color::Color(float r, float g, float b, float a) {
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = a;
}

__forceinline Color Color::Normalize() {
	return *this;
}
void Color::FromHSV(float h, float s, float v) {
	HSVHelper(h, s, v, &r, &g, &b);
}

__forceinline D2D1_COLOR_F Color::ToD2D() {
	Color c = this->Normalize();
	return D2D1::ColorF(c.r, c.g, c.b, c.a);
}
__forceinline ImVec4 Color::ToImGui() {
	Color c = this->Normalize();
	return ImVec4(c.r, c.g, c.b, c.a);
}

__forceinline void Color::LinkToGradient(ID2D1LinearGradientBrush** brush) {
	m_pGradientBrush = brush;
}
__forceinline void Color::RemoveGradientLink() {
	m_pGradientBrush = nullptr;
}

ID2D1SolidColorBrush* Color::GetBrush(CustomRenderTarget* rt) {
	if (m_pBrush)
		return m_pBrush;

	return m_pBrush = BrushHelper(rt, this);
}
void Color::UpdateBrushes() {
	if (m_pBrush) {
		m_pBrush->SetColor(this->Normalize().ToD2D());
	}

	//TODO: Update the gradient brush
}
void Color::InvalidateBrushes(bool own) {
	if (m_pBrush && own) {
		m_pBrush->Release();
		m_pBrush = nullptr;
	}

	if (m_pGradientBrush) {
		if (!*m_pGradientBrush)
			return;

		(*m_pGradientBrush)->Release();
		(*m_pGradientBrush) = nullptr;
		m_pGradientBrush = nullptr;
	}
}

// Color32

Color32::Color32() {
	this->r = 0;
	this->g = 0;
	this->b = 0;
	this->a = 255;
}
Color32::Color32(byte r, byte g, byte b) {
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = 255;
}
Color32::Color32(byte r, byte g, byte b, byte a) {
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = a;
}

__forceinline Color Color32::Normalize() {
	return Color(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
}
void Color32::FromHSV(float h, float s, float v) {
	float r = 0, g = 0, b = 0;
	HSVHelper(h, s, v, &r, &g, &b);

	this->r = r * 255;
	this->g = g * 255;
	this->b = b * 255;
}

__forceinline D2D1_COLOR_F Color32::ToD2D() {
	Color c = this->Normalize();
	return D2D1::ColorF(c.r, c.g, c.b, c.a);
}
__forceinline ImVec4 Color32::ToImGui() {
	Color c = this->Normalize();
	return ImVec4(c.r, c.g, c.b, c.a);
}

ID2D1SolidColorBrush* Color32::GetBrush(CustomRenderTarget* rt) {
	if (m_pBrush)
		return m_pBrush;

	Color col = this->Normalize();
	return m_pBrush = BrushHelper(rt, &col);
}
void Color32::UpdateBrushes() {
	if (m_pBrush)
		m_pBrush->SetColor(this->Normalize().ToD2D());

	//TODO: The same as previous UpdateBrushes
}