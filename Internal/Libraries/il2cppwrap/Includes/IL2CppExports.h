#pragma once
#include <cstdint>

#ifndef Il2CppChar

#if _MSC_VER
	#define Il2CppChar wchar_t
#else
	#define Il2CppChar uint64_t
#endif

#endif // !Il2CppChar

typedef enum Il2CppStat;
typedef struct EventInfo;
typedef struct FieldInfo;
typedef struct Il2CppType;
typedef struct MethodInfo;
typedef struct Il2CppArray;
typedef struct Il2CppClass;
typedef struct Il2CppImage;
typedef struct Il2CppDomain;
typedef struct Il2CppObject;
typedef struct Il2CppString;
typedef struct Il2CppThread;
typedef struct PropertyInfo;
typedef struct Il2CppAssembly;
typedef struct Il2CppException;
typedef struct Il2CppReflectionType;
typedef struct Il2CppReflectionMethod;
typedef void (*Il2CppMethodPointer)();
typedef enum Il2CppRuntimeUnhandledExceptionPolicy;

typedef void (*il2cpp_register_object_callback)();
typedef uintptr_t il2cpp_array_size_t;

#define il2cpp_export(ret, name, params) using il2cpp_##name = ret(__stdcall*)params

il2cpp_export(int, init, (const char* domain_name));
il2cpp_export(int, init_utf16, (const Il2CppChar* domain_name));
il2cpp_export(void, shutdown, ());
il2cpp_export(void, set_config_dir, (const char* config_path));
il2cpp_export(void, set_data_dir, (const char* data_path));
il2cpp_export(void, set_temp_dir, (const char* temp_path));
il2cpp_export(void, set_commandline_arguments, (int argc, const char* const argv[], const char* basedir));
il2cpp_export(void, set_commandline_arguments_utf16, (int argc, const Il2CppChar* const argv[], const char* basedir));
il2cpp_export(void, set_config_utf16, (const Il2CppChar* executablePath));
il2cpp_export(void, set_config, (const char* executablePath));

il2cpp_export(void, set_memory_callbacks, (void* callbacks)); // Il2CppMemoryCallbacks
il2cpp_export(const Il2CppImage*, get_corlib, ());
il2cpp_export(void, add_internal_call, (const char* name, Il2CppMethodPointer method));
il2cpp_export(Il2CppMethodPointer, resolve_icall, (const char* name));

il2cpp_export(void*, alloc, (size_t size));
il2cpp_export(void, free, (void* ptr));

// Array
il2cpp_export(Il2CppClass*, array_class_get, (Il2CppClass* element_class, uint32_t rank));
il2cpp_export(uint32_t, array_length, (Il2CppArray* array));
il2cpp_export(uint32_t, array_get_byte_length, (Il2CppArray* array));
il2cpp_export(Il2CppArray*, array_new, (Il2CppClass* elementTypeInfo, il2cpp_array_size_t length));
il2cpp_export(Il2CppArray*, array_new_specific, (Il2CppClass* arrayTypeInfo, il2cpp_array_size_t length));
il2cpp_export(Il2CppArray*, array_new_full, (Il2CppClass* array_class, il2cpp_array_size_t* lengths, il2cpp_array_size_t* lower_bounds));
il2cpp_export(Il2CppClass*, bounds_array_class_get, (Il2CppClass* element_class, uint32_t rank, bool bounded));
il2cpp_export(int, array_element_size, (const Il2CppClass* array_class));

// Assembly
il2cpp_export(const Il2CppImage*, assembly_get_image, (Il2CppAssembly* assembly));

// Class
il2cpp_export(void, class_for_each, (void(*klassReportFunc)(Il2CppClass* klass, void* userdata), void* userdata));
il2cpp_export(const Il2CppType*, class_enum_basetype, (Il2CppClass* klass));
il2cpp_export(bool, class_is_generic, (const Il2CppClass* klass));
il2cpp_export(bool, class_is_inflated, (const Il2CppClass* klass));
il2cpp_export(bool, class_is_assignable_from, (Il2CppClass* klass, Il2CppClass* oklass));
il2cpp_export(bool, class_is_subclass_of, (Il2CppClass* klass, Il2CppClass* klassc, bool check_interfaces));
il2cpp_export(bool, class_has_parent, (Il2CppClass* klass, Il2CppClass* klassc));
il2cpp_export(Il2CppClass*, class_from_il2cpp_type, (const Il2CppType* type));
il2cpp_export(Il2CppClass*, class_from_name, (const Il2CppImage* image, const char* namespaze, const char* name));
il2cpp_export(Il2CppClass*, class_from_system_type, (Il2CppReflectionType* type));
il2cpp_export(Il2CppClass*, class_get_element_class, (Il2CppClass* klass));
il2cpp_export(const EventInfo*, class_get_events, (Il2CppClass* klass, void** iter));
il2cpp_export(FieldInfo*, class_get_fields, (Il2CppClass* klass, void** iter));
il2cpp_export(Il2CppClass*, class_get_nested_types, (Il2CppClass* klass, void** iter));
il2cpp_export(Il2CppClass*, class_get_interfaces, (Il2CppClass* klass, void** iter));
il2cpp_export(const PropertyInfo*, class_get_properties, (Il2CppClass* klass, void** iter));
il2cpp_export(const PropertyInfo*, class_get_property_from_name, (Il2CppClass* klass, const char* name));
il2cpp_export(FieldInfo*, class_get_field_from_name, (Il2CppClass* klass, const char* name));
il2cpp_export(const MethodInfo*, class_get_methods, (Il2CppClass* klass, void** iter));
il2cpp_export(const MethodInfo*, class_get_method_from_name, (Il2CppClass* klass, const char* name, int argCount));
il2cpp_export(const char*, class_get_name, (Il2CppClass* klass));
il2cpp_export(void, type_get_name_chunked, (const Il2CppType* type, void(*chunkReportFunc)(void* data, void* userdata), void* userdata));
il2cpp_export(const char*, class_get_namespace, (Il2CppClass* klass));
il2cpp_export(Il2CppClass*, class_get_parent, (Il2CppClass* klass));
il2cpp_export(Il2CppClass*, class_get_declaring_type, (Il2CppClass* klass));
il2cpp_export(int32_t, class_instance_size, (Il2CppClass* klass));
il2cpp_export(size_t, class_num_fields, (const Il2CppClass* enumKlass));
il2cpp_export(bool, class_is_valuetype, (const Il2CppClass* klass));
il2cpp_export(int32_t, class_value_size, (Il2CppClass* klass, uint32_t* align));
il2cpp_export(bool, class_is_blittable, (const Il2CppClass* klass));
il2cpp_export(int, class_get_flags, (const Il2CppClass* klass));
il2cpp_export(bool, class_is_abstract, (const Il2CppClass* klass));
il2cpp_export(bool, class_is_interface, (const Il2CppClass* klass));
il2cpp_export(int, class_array_element_size, (const Il2CppClass* klass));
il2cpp_export(Il2CppClass*, class_from_type, (const Il2CppType* type));
il2cpp_export(const Il2CppType*, class_get_type, (Il2CppClass* klass));
il2cpp_export(uint32_t, class_get_type_token, (Il2CppClass* klass));
il2cpp_export(bool, class_has_attribute, (Il2CppClass* klass, Il2CppClass* attr_class));
il2cpp_export(bool, class_has_references, (Il2CppClass* klass));
il2cpp_export(bool, class_is_enum, (const Il2CppClass* klass));
il2cpp_export(const Il2CppImage*, class_get_image, (Il2CppClass* klass));
il2cpp_export(int, class_get_rank, (const Il2CppClass* klass));
il2cpp_export(uint32_t, class_get_data_size, (const Il2CppClass* klass));
il2cpp_export(void*, class_get_static_field_data, (const Il2CppClass* klass));

il2cpp_export(size_t, class_get_bitmap_size, (const Il2CppClass* klass));
il2cpp_export(void, class_get_bitmap, (Il2CppClass* klass, size_t* bitmap));

// Stats
il2cpp_export(bool, stats_dump_to_file, (const char* path));
il2cpp_export(uint64_t, stats_get_value, (Il2CppStat stat));

// Domain
il2cpp_export(Il2CppDomain*, domain_get, ());
il2cpp_export(const Il2CppAssembly*, domain_assembly_open, (Il2CppDomain* domain, const char* name));
il2cpp_export(const Il2CppAssembly**, domain_get_assemblies, (const Il2CppDomain* domain, size_t* size));

// Exception
il2cpp_export(void, raise_exception, (Il2CppException* ex));
il2cpp_export(Il2CppException*, exception_from_name_msg, (Il2CppImage* image, const char* namespaze, const char* name, const char* msg));
il2cpp_export(Il2CppException*, get_exception_argument_null, (const char* msg));
il2cpp_export(void, format_exception, (const Il2CppException* ex, char* message, int message_size));
il2cpp_export(void, format_stack_trace, (const Il2CppException* ex, char* output, int output_size));
il2cpp_export(void, unhandled_exception, (Il2CppException* ex));

// Field
il2cpp_export(int, field_get_flags, (FieldInfo* field));
il2cpp_export(const char*, field_get_name, (FieldInfo* field));
il2cpp_export(Il2CppClass*, field_get_parent, (FieldInfo* field));
il2cpp_export(size_t, field_get_offset, (FieldInfo* field));
il2cpp_export(const Il2CppType*, field_get_type, (FieldInfo* field));
il2cpp_export(void, field_get_value, (Il2CppObject* obj, FieldInfo* field, void* value));
il2cpp_export(Il2CppObject*, field_get_value_object, (FieldInfo* field, Il2CppObject* obj));
il2cpp_export(bool, field_has_attribute, (FieldInfo* field, Il2CppClass* attr_class));
il2cpp_export(void, field_set_value, (Il2CppObject* obj, FieldInfo* field, void* value));
il2cpp_export(void, field_static_get_value, (FieldInfo* field, void* value));
il2cpp_export(void, field_static_set_value, (FieldInfo* field, void* value));
il2cpp_export(void, field_set_value_object, (Il2CppObject* instance, FieldInfo* field, Il2CppObject* value));
il2cpp_export(bool, field_is_literal, (FieldInfo* field));

// GC
il2cpp_export(void, gc_collect, (int maxGenerations));
il2cpp_export(int32_t, gc_collect_a_little, ());
il2cpp_export(void, gc_disable, ());
il2cpp_export(void, gc_enable, ());
il2cpp_export(bool, gc_is_disabled, ());
il2cpp_export(int64_t, gc_get_max_time_slice_ns, ());
il2cpp_export(void, gc_set_max_time_slice_ns, ());
il2cpp_export(bool, gc_is_incremental, ());
il2cpp_export(int64_t, gc_get_used_size, ());
il2cpp_export(int64_t, gc_get_heap_size, ());
il2cpp_export(void, gc_wbarrier_set_field, (Il2CppObject* obj, void** targetAddress, void* object));
il2cpp_export(bool, gc_has_strict_wbarriers, ());
il2cpp_export(void, gc_set_external_allocation_tracker, (void(*func)(void*, size_t, int)));
il2cpp_export(void, gc_set_external_wbarrier_tracker, (void(*func)(void**)));
il2cpp_export(void, gc_foreach_heap, (void(*fund)(void* data, void* userdata), void* userdata));
il2cpp_export(void, stop_gc_world, ());
il2cpp_export(void, start_gc_world, ());

// GC Handle
il2cpp_export(uint32_t, gchandle_new, (Il2CppObject* obj, bool pinned));
il2cpp_export(uint32_t, gchandle_new_weakref, (Il2CppObject* obj, bool track_resurrection));
il2cpp_export(Il2CppObject*, gchandle_get_target, (uint32_t gchandle));
il2cpp_export(void, gchandle_free, (uint32_t gchandle));
il2cpp_export(void, gchandle_foreach_get_target, (void(*func)(void* data, void* userdata), void* userdata));

// VM Runtime info
il2cpp_export(uint32_t, object_header_size, ());
il2cpp_export(uint32_t, array_object_header_size, ());
il2cpp_export(uint32_t, offset_of_array_length_in_array_object_header, ());
il2cpp_export(uint32_t, offset_of_array_bounds_in_array_object_header, ());
il2cpp_export(uint32_t, allocation_granularity, ());

// Liveness
//TODO: Add this tmr as it does not seem to be really usefull for us

// Method
il2cpp_export(const Il2CppType*, method_get_return_type, (const MethodInfo* method));
il2cpp_export(Il2CppClass*, method_get_declaring_type, (const MethodInfo* method));
il2cpp_export(const char*, method_get_name, (const MethodInfo* method));
il2cpp_export(const MethodInfo*, method_get_from_reflection, (const Il2CppReflectionMethod* method));
il2cpp_export(Il2CppReflectionMethod*, method_get_object, (const MethodInfo* method, Il2CppClass* refclass));
il2cpp_export(bool, method_is_generic, (const MethodInfo* method));
il2cpp_export(bool, method_is_inflated, (const MethodInfo* method));
il2cpp_export(bool, method_is_instance, (const MethodInfo* method));
il2cpp_export(uint32_t, method_get_param_count, (const MethodInfo* method));
il2cpp_export(const Il2CppType*, method_get_param, (const MethodInfo* method, uint32_t index));
il2cpp_export(Il2CppClass*, method_get_class, (const MethodInfo* method));
il2cpp_export(bool, method_has_attribute, (const MethodInfo* method, Il2CppClass* attr_class));
il2cpp_export(uint32_t, method_get_flags, (const MethodInfo* method, uint32_t* iflags));
il2cpp_export(uint32_t, method_get_token, (const MethodInfo* method));
il2cpp_export(const char*, method_get_param_name, (const MethodInfo* method, uint32_t index));

// Profiler
//TODO: Add tmr as this does not seem to be really usefull for us

// Property
il2cpp_export(uint32_t, property_get_flags, (PropertyInfo* prop));
il2cpp_export(const MethodInfo*, property_get_get_method, (PropertyInfo* prop));
il2cpp_export(const MethodInfo*, property_get_set_method, (PropertyInfo* prop));
il2cpp_export(const char*, property_get_name, (PropertyInfo* prop));
il2cpp_export(Il2CppClass*, property_get_parent, (PropertyInfo* prop));

// Object
il2cpp_export(Il2CppClass*, object_get_class, (Il2CppObject* obj));
il2cpp_export(uint32_t, object_get_size, (Il2CppObject* obj));
il2cpp_export(const MethodInfo*, object_get_virtual_method, (Il2CppObject* obj, const MethodInfo* method));
il2cpp_export(Il2CppObject*, object_new, (const Il2CppClass* klass));
il2cpp_export(void*, object_unbox, (Il2CppObject* obj));
il2cpp_export(Il2CppObject*, value_box, (Il2CppClass* klass, void* data));

// Monitor
il2cpp_export(void, monitor_enter, (Il2CppObject* obj));
il2cpp_export(void, monitor_try_enter, (Il2CppObject* obj, uint32_t timeout));
il2cpp_export(void, monitor_exit, (Il2CppObject* obj));
il2cpp_export(void, monitor_pulse, (Il2CppObject* obj));
il2cpp_export(void, monitor_pulse_all, (Il2CppObject* obj));
il2cpp_export(void, monitor_wait, (Il2CppObject* obj));
il2cpp_export(bool, monitor_try_wait, (Il2CppObject* obj, uint32_t timeout));

// Runtime
il2cpp_export(Il2CppObject*, runtime_invoke, (const MethodInfo* method, void* obj, void** params, Il2CppException** exc));
il2cpp_export(Il2CppObject*, runtime_invoke_convert_args, (const MethodInfo* method, void*, Il2CppObject** params, int paramCount, Il2CppException** exc));
il2cpp_export(void, runtime_class_init, (Il2CppClass* klass));
il2cpp_export(void, runtime_object_init, (Il2CppObject* obj));
il2cpp_export(void, runtime_object_init_exception, (Il2CppObject* obj, Il2CppException** exc));
il2cpp_export(void, runtime_unhandled_exception_policy_set, (Il2CppRuntimeUnhandledExceptionPolicy value));

// String
il2cpp_export(int32_t, string_length, (Il2CppString* str));
il2cpp_export(Il2CppChar*, string_chars, (Il2CppString* str));
il2cpp_export(Il2CppString*, string_new, (const char* str));
il2cpp_export(Il2CppString*, string_new_len, (const char* str, uint32_t length));
il2cpp_export(Il2CppString*, string_new_utf16, (const Il2CppChar* text, int32_t len));
il2cpp_export(Il2CppString*, string_new_wrapper, (const char* str));
il2cpp_export(Il2CppString*, string_intern, (Il2CppString* str));
il2cpp_export(Il2CppString*, string_is_interned, (Il2CppString* str));

// Thread
il2cpp_export(Il2CppThread*, thread_current, ());
il2cpp_export(Il2CppThread*, thread_attach, (Il2CppDomain* domain));
il2cpp_export(void, thread_detach, (Il2CppThread* thread));
il2cpp_export(Il2CppThread**, thread_get_all_attached_threads, (size_t* size));
il2cpp_export(bool, is_vm_thread, (Il2CppThread* thread));

// Stacktrace
//TODO: Add tmr as this does not seem to be really usefull for us

// Type
il2cpp_export(Il2CppObject*, type_get_object, (const Il2CppType* type));
il2cpp_export(int, type_get_type, (const Il2CppType* type));
il2cpp_export(Il2CppClass*, type_get_class_or_element_class, (const Il2CppType* type));
il2cpp_export(char*, type_get_name, (const Il2CppType* type));
il2cpp_export(bool, type_is_byref, (const Il2CppType* type));
il2cpp_export(uint32_t, type_get_attrs, (const Il2CppType* type));
il2cpp_export(bool, type_equals, (const Il2CppType* type, const Il2CppType* otherType));
il2cpp_export(char*, type_get_assembly_qualified_name, (const Il2CppType* type));
il2cpp_export(bool, type_is_static, (const Il2CppType* type));
il2cpp_export(bool, type_is_pointer_type, (const Il2CppType* type));

// Image
il2cpp_export(const Il2CppAssembly*, image_get_assembly, (const Il2CppImage* image));
il2cpp_export(const char*, image_get_name, (const Il2CppImage* image));
il2cpp_export(const char*, image_get_filename, (const Il2CppImage* image));
il2cpp_export(const MethodInfo*, image_get_entry_point, (const Il2CppImage* image));
il2cpp_export(size_t, image_get_class_count, (const Il2CppImage* image));
il2cpp_export(const Il2CppClass*, image_get_class, (const Il2CppImage* image, size_t index));

// Memory information
// Logging
// Debugger
// Debug metadata
// TLS module
// Custom attributes
//TODO: Add tmr as this does not seem to be really usefull for us

// Il2CppClass user data for GetComponent optimization
il2cpp_export(void, class_set_userdata, (Il2CppClass* klass, void* userdata));
il2cpp_export(int, class_get_userdata_offset, ());