#pragma once
#include <Windows.h>
#include <cstdint>
#include <vector>
#include <map>

#ifndef Il2CppChar

#if _MSC_VER
#define Il2CppChar wchar_t
#else
#define Il2CppChar uint16_t
#endif

#endif
#ifdef SOURCE_BUILD
#define INLINE __forceinline
#else
#define INLINE
#endif

typedef HMODULE(WINAPI* fGetModuleHandle)(const char* lpModuleName);
// FNV-1
constexpr uint64_t i2cHashStr(const char* str) {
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

struct I2CHS_S {
	const uint64_t value;
	constexpr I2CHS_S(const char* name) : value(i2cHashStr(name)) {}
};

#define I2CHS(s) I2CHS_S(s).value

#define getExport(ctx, type) (type)ctx->GetExport(I2CHS(#type))

#pragma region Il2Cpp structs (templates)

struct Il2CppDomain;
struct Il2CppThread;
struct Il2CppAssembly;
struct Il2CppType;

struct EventInfo;
struct FieldInfo;
struct MethodInfo;
struct PropertyInfo;

#pragma endregion
#pragma region Il2Cpp structs

enum Il2CppTypes {
	Il2CppTypes_Void = 0x01,
	Il2CppTypes_Boolean = 0x02,
	Il2CppTypes_Char = 0x03,
	Il2CppTypes_I1 = 0x04, // SByte
	Il2CppTypes_U1 = 0x05, // Byte
	Il2CppTypes_I2 = 0x06, // Short
	Il2CppTypes_U2 = 0x07, // UShort
	Il2CppTypes_I4 = 0x08, // Int
	Il2CppTypes_U4 = 0x09, // UInt
	Il2CppTypes_I8 = 0x0a, // Long
	Il2CppTypes_U8 = 0x0b, // ULong
	Il2CppTypes_R4 = 0x0c, // Single (float)
	Il2CppTypes_R8 = 0x0d, // Double
	Il2CppTypes_String = 0x0e,
	Il2CppTypes_Ptr = 0x0f, 
	Il2CppTypes_ByRef = 0x10,
	Il2CppTypes_ValueType = 0x11,
	Il2CppTypes_Class = 0x12,
	Il2CppTypes_Var = 0x13,
	Il2CppTypes_Array = 0x14,
	Il2CppTypes_GenericInst = 0x15,
	Il2CppTypes_TypedByRef = 0x16,
	Il2CppTypes_I = 0x18, // IntPtr
	Il2CppTypes_U = 0x19, // UIntPtr
	Il2CppTypes_FnPtr = 0x1b,
	Il2CppTypes_Object = 0x1c,
	Il2CppTypes_SZArray = 0x1d, // One dim array
	Il2CppTypes_MVar = 0x1e,
	Il2CppTypes_CMod_Reqd = 0x1f,
	Il2CppTypes_CMod_Opt = 0x20,
	Il2CppTypes_Internal = 0x21,

	Il2CppTypes_Modifier = 0x40,
	Il2CppTypes_Sentinel = 0x41,
	Il2CppTypes_Pinned = 0x45,
};

struct Il2CppArrayBounds
{
	uintptr_t length;
	int32_t lower_bound;
};
struct Il2CppArrayType {
	const Il2CppType* etype;
	uint8_t rank;
	uint8_t numsizes;
	uint8_t numlobounds;
	int* sizes;
	int* lobounds;
};

struct Il2CppImage {
	const char* asmName;
	const char* asmNameNoExt;
	Il2CppAssembly* assembly;

	char pad_18[0x29];
	char pad_41[0x8];
};
struct Il2CppType {
	union {
		void* dummy;
		int32_t klassIndex;
		const Il2CppType* type;
		Il2CppArrayType* array;
		int32_t genericIndex;
		void* generic_class;
	} data; // 0

	uint32_t attrs : 16; // 4, 8
	uint32_t type : 8; // 6, 10
	uint32_t mods : 8; // 7, 11
	// Size: 8, 12
};
struct VirtualInvokeData {
	void* methodPtr; // 0
	const MethodInfo* method; // 4, 8
	// Size: 8, 16
};
struct Il2CppClass {
	// The following fields are always valid for a Il2CppClass structure
	const Il2CppImage* image; // 0
	void* gc_desc; // 4, 8
	const char* name; // 8, 16
	const char* namespaze; // 12, 24
	Il2CppType byval_arg; // 16, 32
	Il2CppType this_arg; // 24, 44
	Il2CppClass* element_class; // 36, 56
	Il2CppClass* castClass; // 40, 64
	Il2CppClass* declaringType; // 44, 72
	Il2CppClass* parent; // 48, 80
	void* generic_class; // 52, 88
	void* typeDef; // 56, 96
	const void* interopData; // 60, 104
	Il2CppClass* klass; // 64, 112
	// End always valid fields

	FieldInfo* fields; // 68, 120
	const EventInfo* events; // 72, 128
	const PropertyInfo* properties; // 76, 136
	const MethodInfo** methods; // 80, 144
	Il2CppClass** nestedTypes; // 84, 152
	Il2CppClass** implementedInterfaces; // 88, 160
	void* interfaceOffsets; // 92, 168
	void* static_fields; // 96, 176
	const void* rgctx_data; // 100, 184
	Il2CppClass** typeHierarchy; // 108, 192

	void* unity_user_data; // 112, 200

	uint32_t initializationGCHandle; // 116, 208

	uint32_t cctor_started; // 120, 212
	uint32_t cctor_finished; // 124, 216
	// This wont be aligned if running in 32bit
	alignas(8) size_t cctor_thread; // 128, 220

	void* generic; // This will be a uint32_t on 2019 (maybe even 2020 prob not tho)
	uint32_t instance_size;
	uint32_t actualSize;
	uint32_t element_size;
	int32_t native_size;
	uint32_t static_fields_size;
	uint32_t thread_static_fields_size;
	int32_t thread_static_fields_offset;
	uint32_t flags;
	uint32_t token;

	uint16_t method_count;
	uint16_t property_count;
	uint16_t field_count;
	uint16_t event_count;
	uint16_t nested_type_count;
	uint16_t vtable_count;
	uint16_t interfaces_count;
	uint16_t interface_offset_count;

	uint8_t typeHierarchyDepth;
	uint8_t genericRecDepth;
	uint8_t rank;
	uint8_t minimumAlignment;
	uint8_t naturalAlignment;
	uint8_t packingSize;

	uint8_t initialized_and_no_error : 1;

	uint8_t data1 : 7;
	uint8_t data2;
	VirtualInvokeData vtable;
};
struct Il2CppObject {
	union {
		Il2CppClass* klass;
		Il2CppClass* vtable;
	};
	void* monitor;
};
struct Il2CppArray : public Il2CppObject {
	Il2CppArrayBounds* bounds;
	uintptr_t max_len;
};
struct Il2CppString {
	Il2CppObject object;
	int32_t len;
	wchar_t chars;
};

struct FieldInfo {
	const char* name;
	const Il2CppType* type;
	Il2CppClass* parent;
	int32_t offset; // If offset is -1, then it's thread static
	uint32_t token;
};
struct PropertyInfo {
	Il2CppClass* parent;
	const char* name;
	const MethodInfo* get;
	const MethodInfo* set;
	uint32_t attrs;
	uint32_t token;
};
struct EventInfo {
	const char* name;
	const Il2CppType* eventType;
	Il2CppClass* parent;
	const MethodInfo* add;
	const MethodInfo* remove;
	const MethodInfo* raise;
	uint32_t token;
};
struct MethodInfo {
	void* methodPtr;
	void* vMethodPtr; // In newer versions
	void* invoker;
	const char* name;
	Il2CppClass* klass;
	const Il2CppType* return_type;
	const Il2CppType** parameters;

	union {
		void* rgctx_data;
		void* methodDef;
	};

	union {
		void* genericMethod;
		void* genericCont;
	};

	uint32_t token;
	uint16_t flags;
	uint16_t iflags;
	uint16_t slot;
	uint8_t param_count;
	uint8_t is_generic : 1;
	uint8_t is_inflated : 1;
	uint8_t wrapper_type : 1;
	uint8_t native_or_gsharing : 1;
};

#pragma endregion

#pragma region Wrappers

class Il2CppWrapClass;
class Il2CppWrapImage : public Il2CppImage {
public:
	static void CleanCaches();
	static void Clear();

	const char* GetNameExt() {
		return this->asmName;
	}
	const char* GetName() {
		return this->asmNameNoExt;
	}

	Il2CppWrapClass* GetClass(uint64_t ns, uint64_t cl);
	__forceinline Il2CppWrapClass* GetClass(const char* ns, const char* cl) {
		return GetClass(I2CHS(ns), I2CHS(cl));
	}

	Il2CppWrapClass** GetClasses(size_t* cnt);

	// This should be used for debuging
	Il2CppWrapClass** GetClassesFromNamesapce(uint64_t ns, size_t* cnt);
	__forceinline Il2CppWrapClass** GetClassesFromNamesapce(const char* name, size_t* cnt) {
		return GetClassesFromNamesapce(I2CHS(name), cnt);
	}

	void Cleanup();
	void Dispose();
};

class Il2CppWrapField;
class Il2CppWrapProperty;
class Il2CppWrapEvent;
class Il2CppWrapMethod;
class Il2CppWrapObject;
class Il2CppWrapArray;
class Il2CppWrapType;
class Il2CppWrapClass : public Il2CppClass {
public:
	// Dont call this unless you know what's the offset
	static void SetOffset(int16_t offset);

	Il2CppType* GetType() {
		return &byval_arg;
	}
	Il2CppObject* GetTypeObject();

	uint32_t GetInstanceSize();
	uint32_t GetElementSize();
	int32_t GetNativeSize();
	uint32_t GetFlags();
	uint32_t GetToken();

	uint16_t GetMethodCount();
	uint16_t GetPropertyCount();
	uint16_t GetFieldCount();
	uint16_t GetEventCount();
	uint16_t GetNestedCount();
	uint16_t GetVTCount();
	uint16_t GetInterfaceCount();
	uint16_t GetInterfaceOffsetCount();

	VirtualInvokeData* GetVTable();

	Il2CppWrapField* GetField(uint64_t id);
	__forceinline Il2CppWrapField* GetField(const char* name) {
		return GetField(I2CHS(name));
	}
	Il2CppWrapField** GetFields(size_t* cnt);

	Il2CppWrapProperty* GetProperty(uint64_t id);
	__forceinline Il2CppWrapProperty* GetProperty(const char* name) {
		return GetProperty(I2CHS(name));
	}
	Il2CppWrapProperty** GetProperties(size_t* cnt);

	Il2CppWrapEvent* GetEvent(uint64_t id);
	__forceinline Il2CppWrapEvent* GetEvent(const char* name) {
		return GetEvent(I2CHS(name));
	}
	Il2CppWrapEvent** GetEvents(size_t* cnt);

	Il2CppWrapMethod* GetMethod(uint64_t id, uint64_t sig);
	__forceinline Il2CppWrapMethod* GetMethod(const char* name, uint64_t sig) {
		return GetMethod(I2CHS(name), sig);
	}
	Il2CppWrapMethod** GetMethods(uint64_t id, size_t* cnt);
	Il2CppWrapMethod** GetMethods(size_t* cnt);

	Il2CppWrapClass* GetNested(uint64_t id);
	__forceinline Il2CppWrapClass* GetNested(const char* name) {
		return GetNested(I2CHS(name));
	}
	Il2CppWrapClass** GetNested(size_t* cnt);

	Il2CppWrapObject* Box(void* data);
	Il2CppWrapArray* NewSZArray(uintptr_t size);

	static void Clear(bool clearStorages = true);
	static void Dispose();
	static void Dispose(Il2CppImage* img);
};

class Il2CppWrapField : public FieldInfo {
public:
	void SetValue(Il2CppObject* inst, void* val);
	void GetValue(Il2CppObject* inst, void* val);

	template<typename T>
	__forceinline void SetValueImm(Il2CppObject* inst, T val) {
		SetValue(inst, &val);
	}
	template<typename T>
	__forceinline T GetValueAs(Il2CppObject* inst) {
		T val;
		memset(&val, 0, sizeof(T));
		GetValue(inst, &val);

		return val;
		/*T val = 0;
		GetValue(inst, &val);

		return val;*/
	}
};
class Il2CppWrapProperty : public PropertyInfo {
public:
	void SetValue(Il2CppObject* inst, void* val);
	void* GetValue(Il2CppObject* inst);

	template<typename T>
	__forceinline void SetValueImm(Il2CppObject* inst, T val) {
		SetValue(inst, &val);
	}
	template<typename T>
	__forceinline T GetValueAs(Il2CppObject* inst) {
		return (T)GetValue(inst);
	}
};
class Il2CppWrapMethod : public MethodInfo {
public:
	template<typename T>
	__forceinline T GetAs() {
		return (T)methodPtr;
	}

	const char* GetName();
	Il2CppClass* GetClass();
	Il2CppWrapType* GetReturnType();

	Il2CppWrapType** GetParams(uint8_t* cnt);
	Il2CppWrapType* GetParam(uint8_t idx);

	uint32_t GetToken();
	uint16_t GetFlags(uint16_t* iflags);
	uint16_t GetSlot();
	uint8_t GetParamCount();

	bool IsGeneric();
	bool IsInflated();
	bool IsNative();
	bool IsFullyGenericShared();
};

class Il2CppWrapString;
class Il2CppWrapObject : public Il2CppObject {
public:
	// This will box <data> into a System.Object
	static Il2CppWrapObject* Box(Il2CppClass* klass, void* data);
	static Il2CppWrapClass* GetObjectClass();

	__forceinline Il2CppWrapClass* GetClass() {
		return (Il2CppWrapClass*)klass;
	}

#pragma region Field QOL

	template<typename T>
	void SetFieldValue(uint64_t id, T val) {
		auto k = GetClass()->GetField(id);
		if (k)
			k->SetValueImm<T>(this, val);
	}
	template<typename T>
	__forceinline void SetFieldValue(const char* name, T val) {
		SetFieldValue<T>(I2CHS(name), val);
	}

	template<typename T>
	T GetFieldValue(uint64_t id) {
		auto k = GetClass()->GetField(id);
		if (k)
			return k->GetValueAs<T>(this);
	}
	template<typename T>
	__forceinline T GetFieldValue(const char* name) {
		return GetFieldValue<T>(I2CHS(name));
	}

	template<typename T>
	void GetFieldValue(uint64_t id, T* ptr) {
		auto k = GetClass()->GetField(id);
		if (k)
			return k->GetValue(this, ptr);
	}

#pragma endregion
#pragma region Property QOL

	template<typename T>
	void SetPropValue(uint64_t id, T val) {
		auto k = GetClass()->GetProperty(id);
		if (k)
			k->SetValueImm<T>(this, val);
	}
	template<typename T>
	__forceinline void SetPropValue(const char* name, T val) {
		SetPropValue<T>(I2CHS(name), val);
	}

	template<typename T>
	T GetPropValue(uint64_t id) {
		auto k = GetClass()->GetProperty(id);
		if (k) {
			Il2CppWrapMethod* meth = (Il2CppWrapMethod*)k->get;
			return meth->GetAs<T(__fastcall*)(Il2CppObject*)>()(this);
		}
	}
	template<typename T>
	__forceinline T GetPropValue(const char* name) {
		return GetPropValue<T>(I2CHS(name));
	}

#pragma endregion

	void* Unbox();
	template<typename T>
	__forceinline T UnboxAs() {
		return *(T*)Unbox();
	}

	__forceinline Il2CppWrapString* GetAsString() {
		return (Il2CppWrapString*)this;
	}
};
class Il2CppWrapArray : public Il2CppArray {
public:
	static Il2CppWrapArray* NewSZ(Il2CppClass* klass, uintptr_t size);
	__forceinline static Il2CppWrapArray* NewObjectSZ(uintptr_t size) {
		return NewSZ(Il2CppWrapObject::GetObjectClass(), size);
	}

	__forceinline void* GetArrayPtr() {
		return (void*)((char*)&max_len + sizeof(uintptr_t));
	}

	template<typename T>
	T GetValue(uintptr_t idx, T defVal = 0) {
		if (idx >= max_len)
			return defVal;

		T* vals = (T*)GetArrayPtr();
		return vals[idx];
	}
	template<typename T>
	void SetValue(uintptr_t idx, T val) {
		if (idx >= max_len)
			return;

		T* vals = (T*)GetArrayPtr();
		vals[idx] = val;
	}

	template<typename T>
	__forceinline T GetValueAndUnbox(uintptr_t idx) {
		Il2CppWrapObject* obj = GetValue<Il2CppWrapObject*>(idx);
		if (!obj)
			return (T)0;

		return obj->UnboxAs<T>();
	}

	template<typename T>
	__forceinline void SetValueBoxed(uintptr_t idx, Il2CppClass* klass, T val) {
		SetValue<Il2CppObject*>(idx, Il2CppWrapObject::Box(klass, &val));
	}
};
class Il2CppWrapString : public Il2CppString {
public:
	static Il2CppWrapString* New(const char* str);

	static void Clear();

	wchar_t* GetString();
	char* GetStringAnsi(bool trustMeWithDeletion = false);
};
class Il2CppWrapType : public Il2CppType {
public:
	uint32_t GetAttributes() {
		return this->attrs;
	}
	Il2CppTypes GetType() {
		return (Il2CppTypes)this->type;
	}

	int GetMods() {
		return (int)(this->mods & 0b11111); // In older versions this is 6bits wide
	}
	bool IsByref() {
		return (this->mods & 0b100000) == 1;
	}
	bool IsPinned() {
		return (this->mods & 0b1000000) == 1;
	}
	bool IsValueType() {
		return (this->mods & 0b10000000) == 1;
	}

	Il2CppWrapClass* GetClassFromType();
	__forceinline static Il2CppWrapClass* GetClassFromType(Il2CppType* type) {
		return ((Il2CppWrapType*)type)->GetClassFromType();
	}
};

#pragma endregion

struct Il2CppWrapMethodSig {
	uint64_t type_info : 47;
	uint64_t is_class : 1;

	uint64_t paramData : 7; // 0 is return_type, and 1-127 is arguments
	uint64_t is_range : 1;

	uint64_t paramCnt : 7;
	uint64_t check_only_paramCnt : 1;

	uint64_t GetAsInt() {
		return *(uint64_t*)this;
	}

	__forceinline static Il2CppWrapMethodSig& Create(Il2CppTypes type, uint8_t paramIdx, uint8_t paramCnt) {
		Il2CppWrapMethodSig sig;
		ZeroMemory(&sig, sizeof(Il2CppWrapMethodSig));

		sig.type_info = type;
		sig.is_class = FALSE;
		sig.paramData = paramIdx;
		sig.is_range = FALSE;
		sig.paramCnt = paramCnt;
		sig.check_only_paramCnt = FALSE;

		return sig;
	}
	__forceinline static Il2CppWrapMethodSig& Create(Il2CppTypes type, uint8_t start_arg, uint8_t end_arg, uint8_t paramCnt) {
		Il2CppWrapMethodSig sig;
		ZeroMemory(&sig, sizeof(Il2CppWrapMethodSig));

		sig.type_info = type;
		sig.is_class = FALSE;
		sig.paramData = (uint8_t)((start_arg << 4) | (end_arg & 0xF));
		sig.is_range = TRUE;
		sig.paramCnt = paramCnt;
		sig.check_only_paramCnt = FALSE;

		return sig;
	}

	__forceinline static Il2CppWrapMethodSig& Create(Il2CppClass* klass, uint8_t paramIdx, uint8_t paramCnt) {
		Il2CppWrapMethodSig sig;
		ZeroMemory(&sig, sizeof(Il2CppWrapMethodSig));

		sig.type_info = (uint64_t)klass;
		sig.is_class = TRUE;
		sig.paramData = paramIdx;
		sig.is_range = FALSE;
		sig.paramCnt = paramCnt;
		sig.check_only_paramCnt = FALSE;

		return sig;
	}
	__forceinline static Il2CppWrapMethodSig& Create(Il2CppClass* klass, uint8_t start_arg, uint8_t end_arg, uint8_t paramCnt) {
		Il2CppWrapMethodSig sig;
		ZeroMemory(&sig, sizeof(Il2CppWrapMethodSig));

		sig.type_info = (uint64_t)klass;
		sig.is_class = TRUE;
		sig.paramData = (uint8_t)((start_arg << 4) | (end_arg & 0xF));
		sig.is_range = TRUE;
		sig.paramCnt = paramCnt;
		sig.check_only_paramCnt = FALSE;

		return sig;
	}

	__forceinline static Il2CppWrapMethodSig& Create(uint8_t paramCnt) {
		Il2CppWrapMethodSig sig;
		ZeroMemory(&sig, sizeof(Il2CppWrapMethodSig));

		sig.paramCnt = paramCnt;
		sig.check_only_paramCnt = TRUE;

		return sig;
	}


	__forceinline static uint64_t CreateAsI64(Il2CppTypes type, uint8_t paramIdx, uint8_t paramCnt) {
		return Create(type, paramIdx, paramCnt).GetAsInt();
	}
	__forceinline static uint64_t CreateAsI64(Il2CppTypes type, uint8_t start_arg, uint8_t end_arg, uint8_t paramCnt) {
		return Create(type, start_arg, end_arg, paramCnt).GetAsInt();
	}

	__forceinline static uint64_t CreateAsI64(Il2CppClass* klass, uint8_t paramIdx, uint8_t paramCnt) {
		return Create(klass, paramIdx, paramCnt).GetAsInt();
	}
	__forceinline static uint64_t CreateAsI64(Il2CppClass* klass, uint8_t start_arg, uint8_t end_arg, uint8_t paramCnt) {
		return Create(klass, start_arg, end_arg, paramCnt).GetAsInt();
	}

	__forceinline static uint64_t CreateAsI64(uint8_t paramCnt) {
		return Create(paramCnt).GetAsInt();
	}
};

class Il2CppContext {
private:
	Il2CppContext(HMODULE gameAssembly, uint64_t expStart, uint64_t expEnd);

public:
	INLINE static Il2CppContext* GetInstance();
	static Il2CppContext* CreateContext(int* sCode = nullptr, fGetModuleHandle getMdl = GetModuleHandleA);

	INLINE HMODULE GetUnityPlayer();
	INLINE HMODULE GetGameAssembly();
	__forceinline uint64_t GetGameAssemblyBase() {
		return (uint64_t)GetGameAssembly();
	}

	INLINE size_t GetExportCount();
	INLINE std::map<uint64_t, uint64_t> GetExports();
	INLINE void* GetExport(uint64_t id);

	// Finds the unity internal functions/calls
	INLINE void FindInternalCalls();
	// example: UnityEngine.Renderer::get_bounds_Injected
	// klassId: UnityEngine.Renderer
	// funcId: get_bounds_Injected
	INLINE void* ResolveICall(uint64_t klassId, uint64_t funcId);
	__forceinline void* ResolveICall(const char* klass, const char* func) {
		return ResolveICall(I2CHS(klass), I2CHS(func));
	}

	// Call this if experiencing issues with GetDomain
	INLINE bool I2CInit(const char* dmName);

	INLINE Il2CppDomain* GetDomain();
	INLINE bool Attach();

	// Big function but should be called only once
	// so inlining wont hurt, if building from source
	INLINE void ResolveTypes();

	Il2CppWrapImage* GetImage(uint64_t id);
	__forceinline Il2CppWrapImage* GetImage(const char* name) {
		return GetImage(I2CHS(name));
	}
	Il2CppWrapImage** GetImages(size_t* cnt, bool newArray = false);

	// This wont delete the instance!!!
	void Cleanup();
	// This will clean everything + deletes the instance
	void Dispose();

public:
	Il2CppWrapClass* c_object = nullptr; // System.Object
	Il2CppWrapClass* c_void = nullptr; // System.Void
	Il2CppWrapClass* c_bool = nullptr; // System.Boolean
	Il2CppWrapClass* c_char = nullptr; // System.Char

	Il2CppWrapClass* c_byte = nullptr; // System.Byte
	Il2CppWrapClass* c_sbyte = nullptr; // System.SByte

	Il2CppWrapClass* c_int16 = nullptr; // System.Int16
	Il2CppWrapClass* c_uint16 = nullptr; // System.UInt16

	Il2CppWrapClass* c_int32 = nullptr; // System.Int32
	Il2CppWrapClass* c_uint32 = nullptr; // System.UInt32

	Il2CppWrapClass* c_int64 = nullptr; // System.Int64
	Il2CppWrapClass* c_uint64 = nullptr; // System.UInt64

	Il2CppWrapClass* c_int = nullptr; // System.IntPtr
	Il2CppWrapClass* c_uint = nullptr; // System.UIntPtr

	Il2CppWrapClass* c_single = nullptr; // System.Single
	Il2CppWrapClass* c_double = nullptr; // System.Double

	Il2CppWrapClass* c_string = nullptr; // System.String
	Il2CppWrapClass* c_enum = nullptr; // System.Enum
	Il2CppWrapClass* c_array = nullptr; // System.Array
	Il2CppWrapClass* c_delegate = nullptr; // System.Delegate
	Il2CppWrapClass* c_multicastdelegate = nullptr; // System.MulticastDelegate
};