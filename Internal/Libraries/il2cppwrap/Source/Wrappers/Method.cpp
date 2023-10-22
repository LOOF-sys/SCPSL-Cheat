#include "../Source.hpp"

static int16_t m_iOffset = -1;
static il2cpp_method_get_name mGetName = nullptr;

template<typename T>
T GetAlignedValue(MethodInfo* method, T* ptr) {
	if (m_iOffset != -1)
		return *(T*)((uint64_t)ptr - m_iOffset);

	if (!mGetName) 
		mGetName = getExport(Il2CppContext::GetInstance(), il2cpp_method_get_name);
	
	const char* name = mGetName(method);
	if (name != (char*)method->invoker) {
		m_iOffset = 0;
		return *ptr;
	}

	m_iOffset = sizeof(void*); // Support for x86 and x64
	return *(T*)((uint64_t)ptr - m_iOffset);
}

const char* Il2CppWrapMethod::GetName() {
	return GetAlignedValue<const char*>(this, &name);
}
Il2CppClass* Il2CppWrapMethod::GetClass() {
	return GetAlignedValue<Il2CppClass*>(this, &klass);
}
Il2CppType* Il2CppWrapMethod::GetReturnType() {
	return (Il2CppType*)GetAlignedValue<const Il2CppType*>(this, &return_type);
}

uint32_t Il2CppWrapMethod::GetToken() {
	return GetAlignedValue<uint32_t>(this, &token);
}
uint16_t Il2CppWrapMethod::GetFlags(uint16_t* i_flags) {
	if (i_flags)
		*i_flags = GetAlignedValue<uint16_t>(this, &iflags);
		
	return GetAlignedValue<uint16_t>(this, &flags);
}
uint16_t Il2CppWrapMethod::GetSlot() {
	return GetAlignedValue<uint16_t>(this, &slot);
}
uint8_t Il2CppWrapMethod::GetParamCount() {
	return GetAlignedValue<uint8_t>(this, &param_count);
}

bool Il2CppWrapMethod::IsGeneric() {
	uint8_t data = GetAlignedValue<uint8_t>(this, &param_count + 1);
	return (bool)(data & 1);
}
bool Il2CppWrapMethod::IsInflated() {
	uint8_t data = GetAlignedValue<uint8_t>(this, &param_count + 1);
	return (bool)((data >> 1) & 1);
}
bool Il2CppWrapMethod::IsNative() {
	uint8_t data = GetAlignedValue<uint8_t>(this, &param_count + 1);
	return (bool)((data >> 3) & 1);
}
bool Il2CppWrapMethod::IsFullyGenericShared() {
	uint8_t data = GetAlignedValue<uint8_t>(this, &param_count + 1);
	return (bool)((data >> 3) & 1);
}