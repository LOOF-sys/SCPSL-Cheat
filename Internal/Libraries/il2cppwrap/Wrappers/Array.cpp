#include "../Source.hpp"

static il2cpp_array_new arrNew = nullptr;

Il2CppWrapArray* Il2CppWrapArray::NewSZ(Il2CppClass* klass, uintptr_t size) {
	if (!arrNew) {
		arrNew = getExport(Il2CppContext::GetInstance(), il2cpp_array_new);
		if (!arrNew)
			return nullptr;
	}

	return (Il2CppWrapArray*)arrNew(klass, size);
}