#include "../../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* ItemBase::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("InventorySystem.Items"), I2CHS("ItemBase"));
	return m_cKlass;
}

ItemDescriptionType ItemBase::GetDescType() {
	VirtualInvokeData data = (&klass->vtable)[4];
	typedef ItemDescriptionType(__fastcall* fGetDesc)(void*, const MethodInfo*);
	fGetDesc meth = (fGetDesc)data.methodPtr;

	return meth(this, data.method);
}
ItemCategory ItemBase::GetCategory() {
	return (ItemCategory)GetFieldValue<uint8_t>(I2CHS("Category"));
}
int ItemBase::GetItemType() {
	return GetFieldValue<int>(I2CHS("ItemTypeId"));
}
bool ItemBase::GetFirearmStatus(FirearmStatus* status) {
	if (!status)
		return false;

	// The item is not a firearm
	ItemDescriptionType type = GetDescType();
	if (type != ItemDescriptionType_Firearm)
		return false;

	/*VirtualInvokeData data = (&klass->vtable)[46];
	typedef FirearmStatus(__fastcall* fGetStatus)(void*, const MethodInfo*);
	fGetStatus meth = (fGetStatus)data.methodPtr;
	FirearmStatus fs = meth(this, data.method);*/
	
	return false;
}

void* ItemBase::GetIcon() {
	typedef ID3D11Texture2D* (__fastcall* fGetTexture)(Il2CppObject* tex);
	static fGetTexture getTex = nullptr;

	if (!getTex) {
		// .rdata:00000001816AD638	00000029	C	UnityEngine.Texture::GetNativeTexturePtr
		auto icall = i2c_ctx->ResolveICall(I2CHS("UnityEngine.Texture"), I2CHS("GetNativeTexturePtr"));
		if (!icall)
			return nullptr;

		getTex = (fGetTexture)icall;
	}

	return (void*)GetFieldValue<Il2CppObject*>(I2CHS("Icon"));

	/*
	// Doing this due to C4703
	Il2CppObject* icon = nullptr;
	icon = GetFieldValue<Il2CppObject*>(I2CHS("Icon"));
	if (!icon)
		return nullptr;

	return getTex(icon);*/
}