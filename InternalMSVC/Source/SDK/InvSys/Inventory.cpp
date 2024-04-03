#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* Inventory::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("InventorySystem"), I2CHS("Inventory"));
	return m_cKlass;
}

ItemBase* Inventory::GetCurrentItem() {
	return GetFieldValue<ItemBase*>(I2CHS("_curInstance"));
}
ItemIdentifier Inventory::GetNetworkItem() {
	return GetPropValue<ItemIdentifier>(I2CHS("NetworkCurItem"));
}