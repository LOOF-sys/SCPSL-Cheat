// This file just contains Il2Cpp's structs
// These structs work for 2019.3

#pragma once
#include <cstdint>

#if _MSC_VER
	#define Il2CppChar wchar_t
#else
	#define Il2CppChar uint16_t
#endif

typedef struct Il2CppType;
typedef struct Il2CppClass;
typedef struct Il2CppAssembly;
typedef struct Il2CppRGCTXData;

typedef Il2CppClass Il2CppVTable;

typedef struct MethodInfo;

typedef int32_t MethodIndex;
typedef int32_t TypeDefinitionIndex;
typedef int32_t CustomAttributeIndex;
typedef int32_t GenericContainerIndex;
typedef int32_t GenericParameterIndex;

typedef void(*Il2CppMethodPointer)();
typedef void(*InvokerMethod)(Il2CppMethodPointer, const MethodInfo*, void*, void**, void*);

#pragma region Runtime Structs

typedef struct MethodInfo {
	Il2CppMethodPointer methodPointer;
	InvokerMethod invoker_method;
	const char* name;
	Il2CppClass* declaring_type;
	const Il2CppType* return_type;
	const Il2CppType** parameters;

	union {
		const Il2CppRGCTXData* rgctx_data;
		const void* methodDefinition; // Il2CppMethodDefinition
	};

	union {
		const void* genericMethod; // Il2CppGenericMethod
		const void* genericContainer; // Il2CppGenericContainer
	};

	uint32_t token;

	uint16_t flags;
	uint16_t iflags;
	uint16_t slots;

	uint8_t parameter_count;
	
	bool is_generic : 1;
	bool is_inflated : 1;
	bool wrapper_type : 1;
	bool is_marshaled_or_full_generic : 1;
};

// FieldInfo should not change across versions
typedef struct FieldInfo {
	const char* name;
	const Il2CppType* type;
	Il2CppClass* parent;
	int32_t offset;
	uint32_t token;
} FieldInfo;
// PropertyInfo should not change across versions
typedef struct PropertyInfo {
	Il2CppClass* parent;
	const char* name;
	const MethodInfo* get;
	const MethodInfo* set;
	uint32_t attrs;
	uint32_t token;
} PropertyInfo;
// EventInfo should not change across versions
typedef struct EventInfo {
	const char* name;
	const Il2CppType* eventType;
	Il2CppClass* parent;
	const MethodInfo* add;
	const MethodInfo* remove;
	const MethodInfo* raise;
	uint32_t token;
} EventInfo;
// VirtualInvokeData should not change across versions
typedef struct VirtualInvokeData {
	Il2CppMethodPointer methodPtr;
	const MethodInfo* method;
} VirtualInvokeData;

#pragma endregion
#pragma region Il2Cpp Structs

typedef enum Il2CppTypeEnum
{
	IL2CPP_TYPE_END = 0x00,       /* End of List */
	IL2CPP_TYPE_VOID = 0x01,
	IL2CPP_TYPE_BOOLEAN = 0x02,
	IL2CPP_TYPE_CHAR = 0x03,
	IL2CPP_TYPE_I1 = 0x04,
	IL2CPP_TYPE_U1 = 0x05,
	IL2CPP_TYPE_I2 = 0x06,
	IL2CPP_TYPE_U2 = 0x07,
	IL2CPP_TYPE_I4 = 0x08,
	IL2CPP_TYPE_U4 = 0x09,
	IL2CPP_TYPE_I8 = 0x0a,
	IL2CPP_TYPE_U8 = 0x0b,
	IL2CPP_TYPE_R4 = 0x0c,
	IL2CPP_TYPE_R8 = 0x0d,
	IL2CPP_TYPE_STRING = 0x0e,
	IL2CPP_TYPE_PTR = 0x0f,       /* arg: <type> token */
	IL2CPP_TYPE_BYREF = 0x10,       /* arg: <type> token */
	IL2CPP_TYPE_VALUETYPE = 0x11,       /* arg: <type> token */
	IL2CPP_TYPE_CLASS = 0x12,       /* arg: <type> token */
	IL2CPP_TYPE_VAR = 0x13,       /* Generic parameter in a generic type definition, represented as number (compressed unsigned integer) number */
	IL2CPP_TYPE_ARRAY = 0x14,       /* type, rank, boundsCount, bound1, loCount, lo1 */
	IL2CPP_TYPE_GENERICINST = 0x15,     /* <type> <type-arg-count> <type-1> \x{2026} <type-n> */
	IL2CPP_TYPE_TYPEDBYREF = 0x16,
	IL2CPP_TYPE_I = 0x18,
	IL2CPP_TYPE_U = 0x19,
	IL2CPP_TYPE_FNPTR = 0x1b,        /* arg: full method signature */
	IL2CPP_TYPE_OBJECT = 0x1c,
	IL2CPP_TYPE_SZARRAY = 0x1d,       /* 0-based one-dim-array */
	IL2CPP_TYPE_MVAR = 0x1e,       /* Generic parameter in a generic method definition, represented as number (compressed unsigned integer)  */
	IL2CPP_TYPE_CMOD_REQD = 0x1f,       /* arg: typedef or typeref token */
	IL2CPP_TYPE_CMOD_OPT = 0x20,       /* optional arg: typedef or typref token */
	IL2CPP_TYPE_INTERNAL = 0x21,       /* CLR internal type */

	IL2CPP_TYPE_MODIFIER = 0x40,       /* Or with the following types */
	IL2CPP_TYPE_SENTINEL = 0x41,       /* Sentinel for varargs method signature */
	IL2CPP_TYPE_PINNED = 0x45,       /* Local var that points to pinned object */

	IL2CPP_TYPE_ENUM = 0x55        /* an enumeration */
} Il2CppTypeEnum;

typedef struct Il2CppArrayBounds {
	uintptr_t length;
	int32_t lower_bound;
} Il2CppArrayBounds; // Doesn't change
typedef struct Il2CppObject {
	union {
		Il2CppClass* klass;
		Il2CppVTable* vtable;
	};
	void* monitor; // MonitorData
} Il2CppObject; // Doesn't change
typedef struct Il2CppString {
	Il2CppObject object;
	int32_t length; // Counted without null byte
	Il2CppChar chars[0];
} Il2CppString; // Doesn't change
typedef struct Il2CppType {
	union {
		void* dummy;
		TypeDefinitionIndex klassIndex;
		void* typeHandle; //Handle Il2CppMetadataTypeHandle
		const Il2CppType* type;
		void* array; // Il2CppArrayType
		GenericParameterIndex genericParameterIndex;
		void* genericParameterHandle; //Handle Il2CppMetadataGenericParameterHandle
		void* generic_class; // Il2CppGenricClass
	} data;
	uint32_t attrs : 16;
	Il2CppTypeEnum type : 8;
	uint32_t num_mods : 6;
	bool byref : 1;
	bool pinned : 1;
} Il2CppType;
typedef struct Il2CppArray : public Il2CppObject {
	Il2CppArrayBounds* bounds;
	uintptr_t max_length;
} Il2CppArray;
typedef struct Il2CppRGCTXData {
	void* rgctxDataDummy;
	const MethodInfo* method;
	const Il2CppType* type;
	Il2CppClass* klass;
} Il2CppRGCTXData;
typedef struct Il2CppRuntimeInterfaceOffsetPair {
	Il2CppClass* interfaceType;
	int32_t offset;
} Il2CppRuntimeInterfaceOffsetPair;

typedef struct Il2CppAssemblyName
{
	const char* name;
	const char* culture;
	const char* hash_value;
	const char* public_key;
	uint32_t hash_alg;
	int32_t hash_len;
	uint32_t flags;
	int32_t major;
	int32_t minor;
	int32_t build;
	int32_t revision;
	uint8_t public_key_token[8];
} Il2CppAssemblyName;
typedef struct Il2CppDomain {
	void* domain; // Il2CppAppDomain
	void* setup; // Il2CppAppDomainSetup
	void* default_context; // Il2CppAppContext
	const char* friendly_name;
	uint32_t domain_id;

	volatile int threadpool_jobs;
	void* agent_info;
} Il2CppDomain;
typedef struct Il2CppImage {
	const char* name;
	const char* nameNoExt;
	Il2CppAssembly* assembly;

	TypeDefinitionIndex typeStart;
	uint32_t typeCount;

	TypeDefinitionIndex exportedTypeStart;
	uint32_t exportedTypeCount;

	CustomAttributeIndex customAttributeStart;
	uint32_t customAttributeCount;

	MethodIndex entryPointIndex;
#ifdef __cplusplus
	mutable
#endif // __cplusplus
	void* nameToClassHashTable; // Il2CppNameToTypeDefinitionIndexHashTable

	const void* codeGenModule; // Il2CppCodeGenModule

	uint32_t token;
	uint8_t dynamic;
} Il2CppImage;
typedef struct Il2CppAssembly {
	Il2CppImage* image;
	uint32_t token;
	int32_t referencedAssemblyStart;
	int32_t referencedAssemblyCount;
	Il2CppAssemblyName aname;
} Il2CppAssembly;
typedef struct Il2CppClass {
	const Il2CppImage* image;
	void* gc_desc;
	const char* name;
	const char* namespaze;
	Il2CppType byval_arg;
	Il2CppType this_arg;
	Il2CppClass* element_class;
	Il2CppClass* castClass;
	Il2CppClass* declaringType;
	Il2CppClass* parent;
	void* generic_class; // Il2CppGenericClass
	const void* typeDefinition; // Il2CppTypeDefinition
	const void* interopData; // Il2CppInteropData
	Il2CppClass* klass;

	FieldInfo* fields;
	const EventInfo* events;
	const PropertyInfo* properties;
	const MethodInfo** methods;
	Il2CppClass** nestedTypes;
	Il2CppClass** implementedInterfaces;
	Il2CppRuntimeInterfaceOffsetPair* interfaceOffsets;
	void* static_fields; // was void*
	const Il2CppRGCTXData* rgctx_data;
	Il2CppClass** typeHierarchy;
	void* unity_user_data; // was void*

	uint32_t initializationExceptionGCHandle;
	uint32_t cctor_started;
	uint32_t cctor_finished_or_no_cctor;
	alignas(8) size_t cctor_thread;

	GenericContainerIndex genericContainerIndex;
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
	uint8_t genericRecursionDepth;
	uint8_t rank;
	uint8_t minimumAlignment;
	uint8_t naturalAlignment;
	uint8_t packingSize;
	
	// Idk why unity didn't use bool instead of uint8_t
	bool initialized_and_no_error : 1;
	bool valuetype : 1;
	bool initialized : 1;
	bool enumtype : 1;
	bool is_generic : 1;
	bool has_references : 1;
	bool init_pending : 1;
	bool size_inited : 1;
	bool has_finalize : 1;
	bool has_cctor : 1;
	bool is_blittable : 1;
	bool is_import_or_windows_runtime : 1;
	bool is_vtable_initialized : 1;
	bool has_initialization_error : 1;
	VirtualInvokeData vtable[0];
} Il2CppClass;

typedef struct {
	void* (*malloc_func)(size_t size);
	void* (*aligned_malloc_func)(size_t size, size_t alignment);
	void* (*free_func)(void* ptr);
	void* (*aligned_free_func)(void* ptr);
	void* (*calloc_func)(size_t nmemb, size_t size);
	void* (*realloc_func)(void* ptr, size_t size);
	void* (*aligned_realloc_func)(void* ptr, size_t size, size_t alignment);
} Il2CppMemoryCallbacks;

#pragma endregion