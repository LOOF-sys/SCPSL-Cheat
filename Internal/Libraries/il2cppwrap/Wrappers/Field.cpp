#include "../Source.hpp"

static il2cpp_field_set_value fSetVal = nullptr;
static il2cpp_field_static_set_value fsSetVal = nullptr;

static il2cpp_field_get_value fGetVal = nullptr;
static il2cpp_field_static_get_value fsGetVal = nullptr;

void Il2CppWrapField::SetValue(Il2CppObject* inst, void* val) {
	if (!fSetVal || !fsSetVal) {
		Il2CppContext* ctx = Il2CppContext::GetInstance();

		fSetVal = getExport(ctx, il2cpp_field_set_value);
		fsSetVal = getExport(ctx, il2cpp_field_static_set_value);

		if (!fSetVal || !fsSetVal)
			return;
	}

	if (inst)
		fSetVal(inst, this, val);
	else fsSetVal(this, val);
}
void Il2CppWrapField::GetValue(Il2CppObject* inst, void* val) {
	if (!fGetVal || !fsGetVal) {
		Il2CppContext* ctx = Il2CppContext::GetInstance();

		fGetVal = getExport(ctx, il2cpp_field_get_value);
		fsGetVal = getExport(ctx, il2cpp_field_static_get_value);

		if (!fGetVal || !fsGetVal)
			return;
	}

	if (inst)
		fGetVal(inst, this, val);
	else fsGetVal(this, val);
}