#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* Renderer::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Renderer"));
	return m_cKlass;
}

void Renderer::GetBounds(Bounds* b) {
	typedef Bounds* (__fastcall* fGetWorldBounds)(Renderer*, Bounds*);
	static fGetWorldBounds gwb = nullptr;
	if (!gwb) {
		void* gbi = i2c_ctx->ResolveICall(I2CHS("UnityEngine.Renderer"), I2CHS("get_bounds_Injected"));
		if (!gbi)
			return;

		gwb = reinterpret_cast<fGetWorldBounds>(gbi);
	}

	gwb(this, b);
}
bool Renderer::IsEnabled() {
	return GetPropValue<bool>(I2CHS("enabled"));
}
bool Renderer::IsVisible() {
	return GetPropValue<bool>(I2CHS("isVisible"));
}

Il2CppWrapArray* Renderer::GetMaterials() {
	typedef Il2CppWrapArray*(__fastcall* fGetMats)(Renderer*);
	static fGetMats gma = nullptr;
	if (!gma) {
		void* gmi = i2c_ctx->ResolveICall(I2CHS("UnityEngine.Renderer"), I2CHS("GetMaterialArray"));
		if (!gmi)
			return nullptr;

		gma = reinterpret_cast<fGetMats>(gmi);
	}

	return gma(this);
}