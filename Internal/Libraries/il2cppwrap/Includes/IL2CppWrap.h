// This library so far only supports x64

#pragma once
#include <Windows.h>
#include <vector>
#include <map>

#ifndef Il2CppChar

#if _MSC_VER
#define Il2CppChar wchar_t
#else
#define Il2CppChar uint16_t
#endif

#endif // !Il2CppChar

namespace Functions
{
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);
	HMODULE GetModuleHandleA(LPCSTR ModuleName);
	HMODULE GetModuleHandleW(LPCWSTR ModuleName);
}

using fGetModuleHandle = HMODULE(WINAPI*)(LPCSTR lpModuleName);
static int32_t il2cpp_version;

namespace Il2CppWrap {
	// Used for string hashing obv so some big brain just doesn't scan for strings,
	// and actually finds a creative way to detect this

	// FNV-1
	constexpr uint64_t hashStr(const char* str) {
#if _DEBUG
		const char* origStr = str;
#endif
		uint64_t hash = 0x811c9dc5;

		while (*str) {
			hash ^= *str++;
			hash *= 0x1000193;
		}

		return hash;
	}
}

#pragma region Struct templates

struct EventInfo;
struct FieldInfo;
struct MethodInfo;
struct PropertyInfo;

struct Il2CppType;
struct Il2CppArray;
struct Il2CppClass;
struct Il2CppImage;
struct Il2CppDomain;
struct Il2CppObject;
struct Il2CppString;
struct Il2CppThread;
struct Il2CppAssembly;
struct Il2CppMetadata;

struct Il2CppWrapClass;
struct Il2CppWrapEvent;
struct Il2CppWrapField;
struct Il2CppWrapMethod;
struct Il2CppWrapProperty;

#pragma endregion
#pragma region Wrappers

class Il2CppWrapImage {
public:
	Il2CppWrapImage(Il2CppImage* img, bool init = true);
	Il2CppWrapImage(Il2CppAssembly* assem, bool init = true);
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	__forceinline void SetImage(Il2CppImage* img) {
		if (!m_iImage || !m_bSuccCreation)
			m_iImage = img;
	}
	__forceinline Il2CppImage* GetImage() {
		return m_iImage;
	}
	__forceinline char* GetName() {
		return (char*)m_cName;
	}

	// Gets a class from the image inside the given namespace
	// namespace and class params are hashed
	Il2CppWrapClass* GetClass(uint64_t namespaze, uint64_t klass);
	__forceinline Il2CppWrapClass* GetClass(const char* namespaze, const char* klass) {
		return GetClass(Il2CppWrap::hashStr(namespaze), Il2CppWrap::hashStr(klass));
	}

	__forceinline size_t ClassCount() {
		return m_iClassCount;
	}
	Il2CppWrapClass** GetClasses(size_t* cnt);

	void Clear();

private:
	void InitClasses();

private:
	Il2CppImage* m_iImage = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;

	const char* m_cName = nullptr;

	size_t m_iClassCount = 0;
	std::vector<uint64_t> m_vNamespaces; // This exists so its easier to get all of the classes
	std::map<uint64_t, std::map<uint64_t, Il2CppWrapClass*>> m_classes;
};
class Il2CppWrapClass {
public:
	Il2CppWrapClass(Il2CppClass* klass, bool init = true);
	Il2CppWrapClass(Il2CppObject* obj, bool init = true);
	// Loads all of the main info for this class
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	__forceinline void SetParent(Il2CppWrapImage* img) {
		if (!m_iParent)
			m_iParent = img;
	}
	__forceinline void SetClass(Il2CppClass* klass) {
		if (!m_cKlass || !m_bSuccCreation)
			m_cKlass = klass;
	}
	__forceinline Il2CppWrapImage* GetParent() {
		return m_iParent;
	}
	__forceinline Il2CppClass* GetClass() {
		return m_cKlass;
	}
	__forceinline char* GetName() {
		return (char*)m_cName;
	}
	__forceinline char* GetNamespace() {
		return (char*)m_cNamespace;
	}
	__forceinline bool IsGeneric() {
		return m_bGeneric;
	}
	__forceinline bool IsInterface() {
		return m_bInterface;
	}

	Il2CppType* GetType();
	int GetFlags();

	uint32_t FieldCount();
	Il2CppWrapField* GetField(uint64_t id);
	Il2CppWrapField* GetField(const char* name);
	Il2CppWrapField** GetFields(size_t* cnt);

	uint32_t PropertyCount();
	Il2CppWrapProperty* GetProperty(uint64_t id);
	Il2CppWrapProperty* GetProperty(const char* name);
	Il2CppWrapProperty** GetProperties(size_t* cnt);

	uint32_t EventCount();
	Il2CppWrapEvent* GetEvent(uint64_t id);
	// Event does not have any GetEventFromName
	Il2CppWrapEvent** GetEvents(size_t* cnt);

	uint32_t MethodCount();
	Il2CppWrapMethod* GetMethod(uint64_t id);
	Il2CppWrapMethod* GetMethod(const char* name, int argCount);
	Il2CppWrapMethod** GetMethods(size_t* cnt);

	bool IsAssignable(Il2CppClass* klass);
	__forceinline bool IsAssignable(Il2CppWrapClass* klass) {
		return IsAssignable(klass->m_cKlass);
	}

	void Clear();

private:
	__forceinline void InitFields();
	__forceinline void InitProperties();
	__forceinline void InitEvents();
	__forceinline void InitMethods();

private:
	Il2CppClass* m_cKlass = nullptr;
	Il2CppWrapImage* m_iParent = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;

	const char* m_cName = nullptr;
	const char* m_cNamespace = nullptr;
	bool m_bGeneric = false;
	bool m_bInterface = false;
	Il2CppType* m_tType = nullptr;
	int m_iFlags = -1;

	std::map<uint64_t, Il2CppWrapField*> m_fields;
	std::map<uint64_t, Il2CppWrapProperty*> m_properties;
	std::map<uint64_t, Il2CppWrapEvent*> m_events;
	std::map<uint64_t, Il2CppWrapMethod*> m_methods;
};
class Il2CppWrapField {
public:
	Il2CppWrapField(Il2CppWrapClass* parent, FieldInfo* field, bool init = true);
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	__forceinline void SetField(FieldInfo* field) {
		if (!m_fField || !m_bSuccCreation)
			m_fField = field;
	}
	__forceinline Il2CppWrapClass* GetParent() {
		return m_cParent;
	}
	__forceinline FieldInfo* GetField() {
		return m_fField;
	}
	__forceinline char* GetName() {
		return (char*)m_cName;
	}
	__forceinline Il2CppType* GetType() {
		return (Il2CppType*)m_tType;
	}
	__forceinline size_t GetOffset() {
		return m_iOffset;
	}

	void GetValue(Il2CppObject* inst, void* value);
	Il2CppChar* GetString(Il2CppObject* inst, int32_t* len);
	template<typename T>
	__forceinline T GetValueAs(Il2CppObject* inst) {
		size_t value;
		GetValue(inst, &value);

		return (T)value;
	}

	void SetValue(Il2CppObject* inst, void* value);
	void SetString(Il2CppObject* inst, Il2CppChar* str);
	void SetString(Il2CppObject* inst, const char* str);
	template<class T>
	__forceinline void SetValueImm(Il2CppObject* inst, T val) {
		SetValue(inst, &val);
	}

	void Clear();

private:
	FieldInfo* m_fField = nullptr;
	Il2CppWrapClass* m_cParent = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;
	size_t m_iOffset = 0;

	const char* m_cName = nullptr;
	const Il2CppType* m_tType = nullptr;
};
class Il2CppWrapProperty {
public:
	Il2CppWrapProperty(Il2CppWrapClass* parent, PropertyInfo* property, bool init = true);
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	__forceinline void SetProperty(PropertyInfo* prop) {
		if (!m_pProperty || !m_bSuccCreation)
			m_pProperty = prop;
	}
	__forceinline Il2CppWrapClass* GetParent() {
		return m_cParent;
	}
	__forceinline PropertyInfo* GetProperty() {
		return m_pProperty;
	}
	__forceinline char* GetName() {
		return (char*)m_cName;
	}
	__forceinline Il2CppWrapMethod* GetGetter() {
		return m_mGetter;
	}
	__forceinline Il2CppWrapMethod* GetSetter() {
		return m_mSetter;
	}

	void* GetValue(Il2CppObject* inst);
	Il2CppChar* GetString(Il2CppObject* inst, int32_t* out__len);
	template<typename T>
	__forceinline T GetValueAs(Il2CppObject* inst) {
		return (T)GetValue(inst);
	}

	void SetValue(Il2CppObject* inst, void* value);
	void SetString(Il2CppObject* inst, const char* str);
	void SetString(Il2CppObject* inst, const Il2CppChar* str);
	template<typename T>
	__forceinline void SetValueImm(Il2CppObject* inst, T val) {
		SetValue(inst, &val);
	}

	void Clear();

private:
	PropertyInfo* m_pProperty = nullptr;
	Il2CppWrapClass* m_cParent = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;

	const char* m_cName = nullptr;
	Il2CppWrapMethod* m_mGetter = nullptr;
	Il2CppWrapMethod* m_mSetter = nullptr;
};
class Il2CppWrapEvent {
public:
	Il2CppWrapEvent(Il2CppWrapClass* parent, EventInfo* event, bool init = true);
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	void Clear();

private:
	EventInfo* m_eEvent = nullptr;
	Il2CppWrapClass* m_cParent = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;

	const char* m_cName = nullptr;
};
//TODO: Add HookMethod
class Il2CppWrapMethod {
public:
	struct MethodParam {
	public:
		Il2CppType* Type;
		const char* Name;
		uint32_t Index;
	};

	Il2CppWrapMethod(Il2CppWrapClass* parent, MethodInfo* method, bool init = true);
	bool Init();

	__forceinline bool Created() {
		return m_bSuccCreation;
	}
	__forceinline bool Inited() {
		return m_bInited;
	}

	__forceinline void SetMethod(MethodInfo* method) {
		if (!m_mMethod || m_bSuccCreation)
			m_mMethod = method;
	}
	__forceinline Il2CppWrapClass* GetParent() {
		return m_cParent;
	}
	__forceinline MethodInfo* GetMethod() {
		return m_mMethod;
	}
	__forceinline void* GetPointer() {
		return m_mPointer;
	}
	template<typename T>
	__forceinline T GetPointerAs() {
		return (T)m_mPointer;
	}
	__forceinline char* GetName() {
		return (char*)m_cName;
	}
	__forceinline Il2CppType* GetReturnType() {
		return m_tReturn;
	}
	__forceinline uint32_t GetToken() {
		return m_iToken;
	}
	__forceinline uint16_t GetSlot() {
		return m_iSlot;
	}
	__forceinline uint32_t GetParamCount() {
		return m_iParamCount;
	}
	__forceinline MethodParam* GetParam(uint32_t idx) {
		if ((m_iCreatedParams - 1) < idx)
			return nullptr;

		return m_arrParams[idx];
	}
	__forceinline MethodParam** GetParams(uint32_t* count) {
		*count = m_iParamCount;
		return m_arrParams;
	}

	void Clear();

private:
	MethodInfo* m_mMethod = nullptr;
	Il2CppWrapClass* m_cParent = nullptr;
	bool m_bSuccCreation = false;
	bool m_bInited = false;

	void* m_mPointer = nullptr;
	const char* m_cName = nullptr;
	Il2CppType* m_tReturn = nullptr;
	uint32_t m_iToken = 0;
	uint16_t m_iSlot = 0; // idx in VTable
	uint32_t m_iParamCount = 0;
	uint32_t m_iCreatedParams = 0;
	MethodParam** m_arrParams = nullptr;
};

#pragma endregion

// This exists mainly for security reasons
struct Il2CppWrapOptions {
public:
	fGetModuleHandle getModuleHandle = Functions::GetModuleHandleA;
};

struct Il2CppClasses {
public:
	Il2CppClass* object_class; // Object
	Il2CppClass* void_class; // Void
	Il2CppClass* boolean_class; // Boolean
	Il2CppClass* char_class; // Char

	Il2CppClass* byte_class; // Byte
	Il2CppClass* sbyte_class; // SByte

	Il2CppClass* int16_class; // Short
	Il2CppClass* uint16_class; // UShort

	Il2CppClass* int32_class; // Int
	Il2CppClass* uint32_class; // UInt

	Il2CppClass* int64_class; // Long
	Il2CppClass* uint64_class; // ULong

	Il2CppClass* int_class; // IntPtr
	Il2CppClass* uint_class; // UIntPtr

	Il2CppClass* single_class; // Float
	Il2CppClass* double_class; // Double

	Il2CppClass* string_class; // String
	Il2CppClass* enum_class; // Enum
	Il2CppClass* array_class; // Array
	Il2CppClass* delegate_class; // Delegate
	Il2CppClass* multicastdelegate_class; // MulticastDelegate
};
class Il2CppContext {
public:
	__forceinline static Il2CppContext* GetInstance() {
		return m_cInstance;
	}
	Il2CppContext(HMODULE gameAssembly, Il2CppWrapOptions* options = nullptr);

	HMODULE GetGameAssembly();
	uint64_t GetGameAssemblyBase();

	// This is meant to be used internally so dont call this
	// unless you are not trying to fix something
	void SetLoadIl2CppBounds(uint64_t start, uint64_t end);

	// YOU MUST CALL THIS FUNCTIONS TO MAKE USE OF HELPER FUNCTIONS INSIDE THIS CLASS LIKE (GetDomain)
	// To get the export use Il2CppWrap::hashStr as the first param on the map
	std::map<uint64_t, uint64_t> GetIl2CppExports();

	// <id> is the FNV hashed string of the target export
	template<typename T>
	__forceinline T GetExport(LPCSTR RoutineName) {
		return (T)Functions::GetProcAddress(GetGameAssembly(), RoutineName);
	}

	// Gets the il2cpp metadata that is already loaded
	Il2CppMetadata* GetMetadata();

	// Il2Cpp domain stuff
	Il2CppDomain* GetDomain();
	Il2CppThread* Attach();

	// Gets the il2cpp default classes that are the most important
	Il2CppClasses* GetDefaults();

	// Gets an image from the current domain
	Il2CppWrapImage* GetImage(uint64_t img);
	__forceinline Il2CppWrapImage* GetImage(const char* img) {
		return GetImage(Il2CppWrap::hashStr(img));
	}
	Il2CppWrapImage** GetImages(size_t* cnt);

	// Creates a new string 
	Il2CppString* GetString(const char* str);
	Il2CppString* GetString(const Il2CppChar* str);
	Il2CppChar* GetStringFromAddress(void* str, int32_t* len);

	// Some basic memory stuff
	void* Allocate(size_t size);
	void Free(void* ptr);

	// ICall stuff
	void AddICall(const char* name, void* methodPtr); // This should only be used if you know what are you doing
	void* ResolveICall(const char* name);

	// Object stuff
	Il2CppObject* Box(Il2CppClass* klass, void* data);
	Il2CppObject* Box(Il2CppWrapClass* klass, void* data);
	template<typename T>
	Il2CppObject* BoxImm(Il2CppClass* klass, T data) {
		return Box(klass, &data);
	}
	template<typename T>
	Il2CppObject* BoxImm(Il2CppWrapClass* klass, T data) {
		return Box(klass, &data);
	}

	void* Unbox(Il2CppObject* obj);
	template<typename T>
	T UnboxAs(Il2CppObject* obj) {
		return *(T*)Unbox(obj);
	}

	// Array stuff
	Il2CppArray* NewSZArray(Il2CppClass* klass, uintptr_t size);
	Il2CppArray* NewSZArray(Il2CppWrapClass* klass, uintptr_t size);
	Il2CppArray* NewObjectArray(uintptr_t size);
	__forceinline uintptr_t GetArrayLength(Il2CppArray* arr) {
		return *((char*)arr + 0x18);
	}
	__forceinline void* GetArrayValues(Il2CppArray* arr, uintptr_t* size) {
		if (size != nullptr)
			*size = GetArrayLength(arr);

		// 0x20 - sizeof(Il2CppArray)
		return ((char*)arr + 0x20);
	}
	template<typename T>
	void SetValue(Il2CppArray* arr, uintptr_t idx, T val) {
		uintptr_t max_size = 0;
		T* values = (T*)GetArrayValues(arr, &max_size);

		if (idx >= max_size)
			return;

		values[idx] = val;
	}
	template<typename T>
	T GetValue(Il2CppArray* arr, uintptr_t idx) {
		uintptr_t max_size = 0;
		T* values = (T*)GetArrayValues(arr, &max_size);

		if (idx >= max_size)
			return (T)0;

		return values[idx];
	}

	void Clear();

private:
	static Il2CppContext* m_cInstance;

	bool m_bLocalOptions = false;
	Il2CppWrapOptions* m_cOptions = nullptr;

	HMODULE m_hmGameAssembly = 0;

	uint64_t m_iBoundStart = 0;
	uint64_t m_iBoundEnd = 0;

	std::map<uint64_t, uint64_t> m_mExports;
	std::map<uint64_t, Il2CppWrapImage*> m_mImageCache;
	std::map<DWORD, Il2CppThread*> attached_threads;

	Il2CppMetadata* m_mMetadata = nullptr;
	Il2CppDomain* m_dDomainCache = nullptr;

	Il2CppClass* m_cObject = nullptr;
	Il2CppClasses* m_cClasses = nullptr;
};

Il2CppContext* CreateIl2CppContext(Il2CppWrapOptions* options = nullptr); // This function does not return a singleton