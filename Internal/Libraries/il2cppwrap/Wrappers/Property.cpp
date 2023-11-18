#include "../Source.hpp"

void Il2CppWrapProperty::SetValue(Il2CppObject* inst, void* val) {
	if (!set)
		return;

	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)set;

	if (!inst)
		meth->GetAs<void(__fastcall*)(void*)>()(val);
	else meth->GetAs<void(__fastcall*)(Il2CppObject*, void*)>()(inst, val);
}
void* Il2CppWrapProperty::GetValue(Il2CppObject* inst) {
	if (!get)
		return nullptr;

	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)get;

	if (!inst)
		return meth->GetAs<void* (__fastcall*)()>()();
	else return meth->GetAs<void* (__fastcall*)(Il2CppObject*)>()(inst);
}