#include "../Source.hpp"

static int16_t m_iOffsetFromGeneric = -1;
static il2cpp_class_instance_size getInstSize = nullptr;

static std::map<Il2CppImage*, std::map<uint64_t, ClassStorage*>> m_mImageClasses;
static Il2CppImage* lastImage = nullptr;
static std::map<uint64_t, ClassStorage*> m_mClassData;
static uint64_t lastClass = 0;
static ClassStorage* lastStr = nullptr;

static il2cpp_type_get_object tGetObj = nullptr;
static il2cpp_value_box vBox = nullptr;

template<typename T>
T* GetAlignedValue(Il2CppClass* klass, T* ptr) {
#ifndef _M_X64
	return ptr;
#endif

	if (m_iOffsetFromGeneric != -1) {
		// doing SUB is faster than CMP/TEST
		return (T*)((uint64_t)ptr - m_iOffsetFromGeneric);
		//return (T)*((char*)ptr - m_iOffsetFromGeneric);
	}

	if (!getInstSize)
		getInstSize = getExport(Il2CppContext::GetInstance(), il2cpp_class_instance_size);

	int32_t instSize = getInstSize(klass);
	char* g_ptr = (char*)&klass->generic;

	if (*(uint32_t*)(g_ptr + sizeof(uint32_t)) == instSize) {
		m_iOffsetFromGeneric = 4;
		return (T*)((uint64_t)ptr - 4);
		//return (T)*((char*)ptr - 4);
	}

	// sizeof(void*) will be 8 :100:
	if (*(uint32_t*)(g_ptr + sizeof(void*)) != instSize)
		return nullptr;

	m_iOffsetFromGeneric = 0;
	return ptr;
}

// This should produce a unique ID for every class in the Assembly and collision should be very very unlikelly
uint64_t GetClassID(Il2CppClass* klass) {
	uint64_t nameHash = i2cHashStr(klass->name);
	uint64_t nsHash = i2cHashStr(klass->namespaze);

	uint32_t half = nameHash;
	
	uint64_t result = (half ^ (nameHash >> 32)) << 32;
	result |= *GetAlignedValue<uint32_t>(klass, &klass->token);

	return result ^ nsHash;
}
ClassStorage* GetStorage(Il2CppImage* img, Il2CppClass* klass, bool create = true) {
	uint64_t klassId = GetClassID(klass);

	if (klassId == lastClass && img == lastImage)
		return lastStr;

	std::map<uint64_t, ClassStorage*> data;
	if (img == lastImage)
		data = m_mClassData;
	else if (m_mImageClasses.contains(img))
		data = m_mImageClasses[img];
	else if (!create)
		return nullptr;

	ClassStorage* str = nullptr;
	if (!data.contains(klassId)) {
		str = new ClassStorage(klass);
		data[klassId] = str;

		m_mImageClasses[img] = data;
	}
	else str = data[klassId];

	lastImage = img;
	m_mClassData = data; // forgot to set this nigga bitch of a variable

	lastClass = klassId;
	return lastStr = str;
}

Il2CppObject* Il2CppWrapClass::GetTypeObject() {
	if (!tGetObj) {
		tGetObj = getExport(Il2CppContext::GetInstance(), il2cpp_type_get_object);
		if (!tGetObj)
			return nullptr;
	}

	return tGetObj(GetType());
}

#pragma region Class stuff that requires offset

void Il2CppWrapClass::SetOffset(int16_t off) {
	m_iOffsetFromGeneric = off;
}

uint32_t Il2CppWrapClass::GetInstanceSize() {
	return *GetAlignedValue<uint32_t>(this, &instance_size);
}
uint32_t Il2CppWrapClass::GetElementSize() {
	return *GetAlignedValue<uint32_t>(this, &element_size);
}
int32_t Il2CppWrapClass::GetNativeSize() {
	return *GetAlignedValue<int32_t>(this, &native_size);
}
uint32_t Il2CppWrapClass::GetFlags() {
	return *GetAlignedValue<uint32_t>(this, &flags);
}
uint32_t Il2CppWrapClass::GetToken() {
	return *GetAlignedValue<uint32_t>(this, &token);
}

uint16_t Il2CppWrapClass::GetMethodCount() {
	return *GetAlignedValue<uint16_t>(this, &method_count);
}
uint16_t Il2CppWrapClass::GetPropertyCount() {
	return *GetAlignedValue<uint16_t>(this, &property_count);
}
uint16_t Il2CppWrapClass::GetFieldCount() {
	return *GetAlignedValue<uint16_t>(this, &field_count);
}
uint16_t Il2CppWrapClass::GetEventCount() {
	return *GetAlignedValue<uint16_t>(this, &event_count);
}
uint16_t Il2CppWrapClass::GetNestedCount() {
	return *GetAlignedValue<uint16_t>(this, &nested_type_count);
}
uint16_t Il2CppWrapClass::GetVTCount() {
	return *GetAlignedValue<uint16_t>(this, &vtable_count);
}
uint16_t Il2CppWrapClass::GetInterfaceCount() {
	return *GetAlignedValue<uint16_t>(this, &interfaces_count);
}
uint16_t Il2CppWrapClass::GetInterfaceOffsetCount() {
	return *GetAlignedValue<uint16_t>(this, &interface_offset_count);
}

VirtualInvokeData* Il2CppWrapClass::GetVTable() {
	return GetAlignedValue<VirtualInvokeData>(this, &vtable);
}

#pragma endregion
#pragma region Class stuff

Il2CppWrapField* Il2CppWrapClass::GetField(uint64_t id) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetField(id);
}
Il2CppWrapField** Il2CppWrapClass::GetFields(size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetFields(cnt);
}

Il2CppWrapProperty* Il2CppWrapClass::GetProperty(uint64_t id) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetProperty(id);
}
Il2CppWrapProperty** Il2CppWrapClass::GetProperties(size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetProperties(cnt);
}

Il2CppWrapEvent* Il2CppWrapClass::GetEvent(uint64_t id) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetEvent(id);
}
Il2CppWrapEvent** Il2CppWrapClass::GetEvents(size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetEvents(cnt);
}

Il2CppWrapMethod* Il2CppWrapClass::GetMethod(uint64_t id, int argCnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetMethod(id, argCnt);
}
Il2CppWrapMethod** Il2CppWrapClass::GetMethods(uint64_t id, size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetMethods(id, cnt);
}
Il2CppWrapMethod** Il2CppWrapClass::GetMethods(size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetMethods(cnt);
}

Il2CppWrapClass* Il2CppWrapClass::GetNested(uint64_t id) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetNested(id);
}
Il2CppWrapClass** Il2CppWrapClass::GetNested(size_t* cnt) {
	ClassStorage* str = GetStorage((Il2CppImage*)image, this);
	if (!str)
		return nullptr;

	return str->GetNested(cnt);
}

#pragma endregion

Il2CppWrapObject* Il2CppWrapClass::Box(void* data) {
	if (!vBox) {
		vBox = getExport(Il2CppContext::GetInstance(), il2cpp_value_box);
		if (!vBox)
			return nullptr;
	}

	return (Il2CppWrapObject*)vBox(this, data);
}
Il2CppWrapArray* Il2CppWrapClass::NewSZArray(uintptr_t size) {
	return Il2CppWrapArray::NewSZ(this, size);
}

void Il2CppWrapClass::Clear(bool clearStrs) {
	if (clearStrs) {
		for (std::map<Il2CppImage*, std::map<uint64_t, ClassStorage*>>::iterator it = m_mImageClasses.begin(); it != m_mImageClasses.end(); it++) {
			std::map<uint64_t, ClassStorage*> classes = it->second;
			for (std::map<uint64_t, ClassStorage*>::iterator it2 = classes.begin(); it2 != classes.end(); it2++)
				it2->second->Cleanup();
		}
	}

	lastImage = nullptr;
	lastClass = 0;
	lastStr = nullptr;
}
void Il2CppWrapClass::Dispose() {
	Clear(false);

	for (std::map<Il2CppImage*, std::map<uint64_t, ClassStorage*>>::iterator it = m_mImageClasses.begin(); it != m_mImageClasses.end(); it++) {
		std::map<uint64_t, ClassStorage*> classes = it->second;
		for (std::map<uint64_t, ClassStorage*>::iterator it2 = classes.begin(); it2 != classes.end(); it2++)
			it2->second->Dispose();
	}

	m_mImageClasses.clear();
}
void Il2CppWrapClass::Dispose(Il2CppImage* img) {
	if (!m_mImageClasses.contains(img))
		return;

	std::map<uint64_t, ClassStorage*> classes = m_mImageClasses[img];
	for (std::map<uint64_t, ClassStorage*>::iterator it = classes.begin(); it != classes.end(); it++)
		it->second->Dispose();

	m_mImageClasses.erase(img);
}