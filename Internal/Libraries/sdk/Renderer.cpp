#include "il2cpp_sdk.hpp"

Il2CppWrapClass* RendererClass = nullptr;
Il2CppContext* RendererContext = nullptr;

void RDSetIl2CppContext(Il2CppContext* Context)
{
	RendererContext = Context;
}

Il2CppWrapClass* Renderer::GetClass() {
	if (RendererClass)
		return RendererClass;

	Il2CppWrapImage* img = RendererContext->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return nullptr;

	RendererClass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Renderer"));
	return RendererClass;
}

Bounds Renderer::GetBounds() {
	static Il2CppWrapMethod* get = nullptr;
	if (!get) {
		auto k = GetClass()->GetProperty(I2CHS("bounds"));
		if (!k)
			return {};

		get = (Il2CppWrapMethod*)k->get;
	}

	return get->GetAs<Bounds(__fastcall*)(Renderer*)>()(this);
}
bool Renderer::IsVisible() {
	return GetPropValue<bool>(I2CHS("isVisible"));
}