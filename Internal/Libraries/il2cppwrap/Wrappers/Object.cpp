#include "../Source.hpp"

static il2cpp_value_box vBox = nullptr;
static il2cpp_object_unbox oUnbox = nullptr;

static Il2CppWrapClass* sysObject = nullptr;

Il2CppWrapObject* Il2CppWrapObject::Box(Il2CppClass* klass, void* data) {
	if (!vBox) {
		vBox = getExport(Il2CppContext::GetInstance(), il2cpp_value_box);
		if (!vBox)
			return nullptr;
	}

	return (Il2CppWrapObject*)vBox(klass, data);
}
Il2CppWrapClass* Il2CppWrapObject::GetObjectClass() {
	if (!sysObject) {
		Il2CppWrapImage* msc = Il2CppContext::GetInstance()->GetImage(i2cHashStr("mscorlib.dll"));
		if (!msc)
			return nullptr;

		sysObject = msc->GetClass(i2cHashStr("System"), i2cHashStr("Object"));
	}

	return sysObject;
}

void* Il2CppWrapObject::Unbox() {
	if (!oUnbox) {
		oUnbox = getExport(Il2CppContext::GetInstance(), il2cpp_object_unbox);
		if (!oUnbox)
			return nullptr;
	}

	return oUnbox(this);
}