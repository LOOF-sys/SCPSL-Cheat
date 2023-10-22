#include "Includes.hpp"

#include "../Includes/IL2CppWrap.h"
#include "../Includes/IL2CppExports.h"

using namespace Il2CppWrap;

struct MetadataTemplate {
	int32_t sanity;
	int32_t version;
};

// This should be the size of Il2CppType for all il2cpp versions
struct Il2CppTypeSimple {
	void* u1__data;
	uint16_t attrs;
	uint8_t type;
	// num_mods, byref, pinned, valuetype
	uint8_t data;
};
// This header should be valid for every il2cpp version
struct Il2CppClassHeader {
	void* image;
	void* gc_desc;
	const char* name;
	const char* namespaze;
	Il2CppTypeSimple byval_arg;
	Il2CppTypeSimple this_arg;
	void* element_class;
	void* cast_class;
	void* declaring_type;
	void* parent;
	void* generic_class;
	void* type_definition;
	void* interop_data;
	void* klass__self;
};

// Initializes the static member
Il2CppContext* Il2CppContext::m_cInstance = nullptr;

#pragma region Wrappers

#pragma region Image

Il2CppWrapImage::Il2CppWrapImage(Il2CppImage* img, bool init) {
	m_bSuccCreation = true;
	if (!img)
		m_bSuccCreation = false;

	m_iImage = img;
	if (init)
		Init();
}
Il2CppWrapImage::Il2CppWrapImage(Il2CppAssembly* assem, bool init) {
	if (!assem)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getImage = ctx->GetExport<il2cpp_assembly_get_image>("il2cpp_assembly_get_image");
	if (!getImage)
		return;

	m_bSuccCreation = true;
	Il2CppImage* img = (Il2CppImage*)getImage(assem);
	if (!img)
		m_bSuccCreation = false;

	m_iImage = img;
	if (init)
		Init();
}
bool Il2CppWrapImage::Init() {
	if (!m_iImage)
		return false;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	auto getImageName = ctx->GetExport<il2cpp_image_get_name>("il2cpp_image_get_name");
	if (!getImageName)
		m_cName = (char*)*((Il2CppImage**)m_iImage);
	else m_cName = getImageName(m_iImage);

	return m_bInited = true;
}

void Il2CppWrapImage::InitClasses() {
	// There must always be atleast 1 class so il2cpp compiles it
	if (m_iClassCount > 0)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getClass = ctx->GetExport<il2cpp_image_get_class>("il2cpp_image_get_class");
	auto getClassCount = ctx->GetExport<il2cpp_image_get_class_count>("il2cpp_image_get_class_count");

	if (!getClass)
		return;
	if (!getClassCount)
		return;

	size_t classCount = getClassCount(m_iImage);
	for (size_t i = 0; i < classCount; i++) {
		Il2CppClass* cppKlass = (Il2CppClass*)getClass(m_iImage, i);
		// We can skip getting the class name in this loop as the class does it for us
		Il2CppWrapClass* wrapped_class = new Il2CppWrapClass(cppKlass);

		uint64_t cHash = hashStr(wrapped_class->GetName());
		uint64_t nsHash = hashStr(wrapped_class->GetNamespace());

		std::map<uint64_t, Il2CppWrapClass*> hashToClass;
		if (m_classes.contains(nsHash)) {
			hashToClass = m_classes[nsHash];
			if (hashToClass.contains(cHash)) {
				wrapped_class->Clear();
				delete wrapped_class;
				continue;
			}
		}
		else m_vNamespaces.push_back(nsHash);

		wrapped_class->SetParent(this);
		hashToClass[cHash] = wrapped_class;
		m_classes[nsHash] = hashToClass;
		m_iClassCount++;
	}
}

Il2CppWrapClass* Il2CppWrapImage::GetClass(uint64_t ns, uint64_t klass) {
	InitClasses();

	if (m_classes.contains(ns)) {
		std::map<uint64_t, Il2CppWrapClass*> hashToClass = m_classes[ns];
		if (hashToClass.contains(klass))
			return hashToClass[klass];
	}

	return nullptr;
}
Il2CppWrapClass** Il2CppWrapImage::GetClasses(size_t* cnt) {
	InitClasses();

	std::vector<Il2CppWrapClass*> Vclasses;
	for (uint64_t ns : m_vNamespaces) {
		std::map<uint64_t, Il2CppWrapClass*> hashToClass = m_classes[ns];
		for (std::map<uint64_t, Il2CppWrapClass*>::iterator it = hashToClass.begin(); it != hashToClass.end(); ++it)
			Vclasses.push_back(it->second);
	}

	size_t len = Vclasses.size();
	if (cnt)
		*cnt = len;

	Il2CppWrapClass** classes = new Il2CppWrapClass * [len];
	size_t counter = 0;
	for (Il2CppWrapClass* klass : Vclasses) {
		// Garbonzo warning lol
		classes[counter] = Vclasses.at(counter);
		counter++;
	}

	return classes;
}

void Il2CppWrapImage::Clear() {
	m_iImage = nullptr;
	m_bInited = false;

	m_cName = nullptr;
	m_iClassCount = 0;

	for (uint64_t ns : m_vNamespaces) {
		std::map<uint64_t, Il2CppWrapClass*> hashToClass = m_classes[ns];
		for (std::map<uint64_t, Il2CppWrapClass*>::iterator it = hashToClass.begin(); it != hashToClass.end(); ++it) {
			Il2CppWrapClass* klass = it->second;
			klass->Clear();
			delete klass;
		}

		hashToClass.clear();
		m_classes[ns] = hashToClass;
	}

	m_vNamespaces.clear();
	m_classes.clear();
}

#pragma endregion

#pragma region Class

Il2CppWrapClass::Il2CppWrapClass(Il2CppClass* klass, bool init) {
	if (!klass)
		return;

	m_cKlass = klass;
	m_bSuccCreation = true;

	if (init)
		Init();
}
Il2CppWrapClass::Il2CppWrapClass(Il2CppObject* obj, bool init) {
	if (!obj)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getKlass = ctx->GetExport<il2cpp_object_get_class>("il2cpp_object_get_class");
	if (!getKlass)
		return;

	m_cKlass = getKlass(obj);
	m_bSuccCreation = true;

	if (init)
		Init();
}
bool Il2CppWrapClass::Init() {
	if (m_bInited)
		return true;

	Il2CppClassHeader* header = (Il2CppClassHeader*)m_cKlass;

	m_cName = header->name;
	m_cNamespace = header->namespaze;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	auto isGeneric = ctx->GetExport<il2cpp_class_is_generic>("il2cpp_class_is_generic");
	if (!isGeneric)
		return false;

	m_bGeneric = isGeneric(m_cKlass);

	auto isInterface = ctx->GetExport<il2cpp_class_is_interface>("il2cpp_class_is_interface");
	if (!isInterface)
		return false;

	m_bInterface = isInterface(m_cKlass);

	// Finished
	return m_bInited = true;
}

void Il2CppWrapClass::InitFields() {
	if (m_fields.size() > 0)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getFields = ctx->GetExport<il2cpp_class_get_fields>("il2cpp_class_get_fields");
	auto getName = ctx->GetExport<il2cpp_field_get_name>("il2cpp_field_get_name");

	if (!getFields)
		return;
	if (!getName)
		return;

	void* iter = 0;
	FieldInfo* field;
	while (field = getFields(m_cKlass, &iter)) {
		if (!field)
			break;

		char* name = (char*)getName(field);
		if (!name)
			continue;

		uint64_t hash;
		if (m_fields.contains(hash = hashStr(name)))
			continue;

		m_fields[hash] = new Il2CppWrapField(this, field);
	}
}
void Il2CppWrapClass::InitProperties() {
	if (m_properties.size() > 0)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getProps = ctx->GetExport<il2cpp_class_get_properties>("il2cpp_class_get_properties");
	auto getName = ctx->GetExport<il2cpp_property_get_name>("il2cpp_property_get_name");

	if (!getProps)
		return;
	if (!getName)
		return;

	void* iter = 0;
	PropertyInfo* property;
	while (property = (PropertyInfo*)getProps(m_cKlass, &iter)) {
		if (!property)
			break;

		char* name = (char*)getName(property);
		if (!name)
			continue;

		uint64_t hash;
		if (m_properties.contains(hash = hashStr(name)))
			continue;

		m_properties[hash] = new Il2CppWrapProperty(this, property);
	}
}
void Il2CppWrapClass::InitEvents() {
	if (m_events.size() > 0)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getEvents = ctx->GetExport<il2cpp_class_get_events>("il2cpp_class_get_events");
	if (!getEvents)
		return;

	void* iter = 0;
	EventInfo* event;
	while (event = (EventInfo*)getEvents(m_cKlass, &iter)) {
		if (!event)
			break;

		char* name = (char*)*((EventInfo**)event);
		if (!name)
			continue;

		uint64_t hash;
		if (m_events.contains(hash = hashStr(name)))
			continue;

		m_events[hash] = new Il2CppWrapEvent(this, event);
	}
}
void Il2CppWrapClass::InitMethods() {
	if (m_methods.size() > 0)
		return;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	auto getMethods = ctx->GetExport<il2cpp_class_get_methods>("il2cpp_class_get_methods");
	auto getName = ctx->GetExport<il2cpp_method_get_name>("il2cpp_method_get_name");

	if (!getMethods)
		return;
	if (!getName)
		return;

	void* iter = 0;
	MethodInfo* method;
	while (method = (MethodInfo*)getMethods(m_cKlass, &iter)) {
		if (!method)
			break;

		char* name = (char*)getName(method);
		if (!name)
			continue;

		uint64_t hash;
		if (m_methods.contains(hash = hashStr(name)))
			continue;

		m_methods[hash] = new Il2CppWrapMethod(this, method);
	}
}

Il2CppType* Il2CppWrapClass::GetType() {
	if (m_tType)
		return m_tType;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	auto getType = ctx->GetExport<il2cpp_class_get_type>("il2cpp_class_get_type");
	if (!getType) {
		Il2CppClassHeader* header = (Il2CppClassHeader*)m_cKlass;
		m_tType = (Il2CppType*)&header->byval_arg;
	}
	else m_tType = (Il2CppType*)getType(m_cKlass);

	return m_tType;
}
int Il2CppWrapClass::GetFlags() {
	if (m_iFlags != -1)
		return m_iFlags;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return -1;

	auto getFlags = ctx->GetExport<il2cpp_class_get_flags>("il2cpp_class_get_flags");
	if (!getFlags) {
		Il2CppTypeSimple* type = (Il2CppTypeSimple*)GetType();
		if (!type)
			return -1;

		m_iFlags = type->attrs;
	}
	else m_iFlags = getFlags(m_cKlass);

	return m_iFlags;
}

uint32_t Il2CppWrapClass::FieldCount() {
	return m_fields.size();
}
Il2CppWrapField* Il2CppWrapClass::GetField(uint64_t id) {
	InitFields(); // Initializes all of the fields from this class

	if (m_fields.contains(id))
		return m_fields[id];

	return nullptr;
}
Il2CppWrapField* Il2CppWrapClass::GetField(const char* name) {
	uint64_t hash;
	if (m_fields.contains(hash = hashStr(name)))
		return m_fields[hash];

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	auto getField = ctx->GetExport<il2cpp_class_get_field_from_name>("il2cpp_class_get_field_from_name");
	if (!getField)
		return nullptr;

	FieldInfo* field = nullptr;
	Il2CppWrapField* wrapped_field = new Il2CppWrapField(this, field = getField(m_cKlass, name));
	if (!field) {
		delete wrapped_field;
		return nullptr;
	}

	m_fields[hash] = wrapped_field;
	return wrapped_field;
}
Il2CppWrapField** Il2CppWrapClass::GetFields(size_t* cnt) {
	InitFields(); // Initializes all of the fields from this class

	*cnt = m_fields.size();
	Il2CppWrapField** fields = new Il2CppWrapField * [*cnt];

	size_t i = 0;
	for (std::map<uint64_t, Il2CppWrapField*>::iterator it = m_fields.begin(); it != m_fields.end(); ++it) {
		fields[i++] = it->second;
	}

	return fields;
}

uint32_t Il2CppWrapClass::PropertyCount() {
	return m_properties.size();
}
Il2CppWrapProperty* Il2CppWrapClass::GetProperty(uint64_t id) {
	InitProperties();

	if (m_properties.contains(id))
		return m_properties[id];

	return nullptr;
}
Il2CppWrapProperty* Il2CppWrapClass::GetProperty(const char* name) {
	uint64_t hash;
	if (m_properties.contains(hash = hashStr(name)))
		return m_properties[hash];

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	auto getProp = ctx->GetExport<il2cpp_class_get_property_from_name>("il2cpp_class_get_property_from_name");
	if (!getProp)
		return nullptr;

	PropertyInfo* property = nullptr;
	Il2CppWrapProperty* wrapped_property = new Il2CppWrapProperty(this, property = (PropertyInfo*)getProp(m_cKlass, name));
	if (!property) {
		delete wrapped_property;
		return nullptr;
	}

	m_properties[hash] = wrapped_property;
	return wrapped_property;
}
Il2CppWrapProperty** Il2CppWrapClass::GetProperties(size_t* cnt) {
	InitProperties();

	*cnt = m_properties.size();
	Il2CppWrapProperty** properties = new Il2CppWrapProperty * [*cnt];

	size_t i = 0;
	for (std::map<uint64_t, Il2CppWrapProperty*>::iterator it = m_properties.begin(); it != m_properties.end(); ++it) {
		properties[i++] = it->second;
	}

	return properties;
}

uint32_t Il2CppWrapClass::EventCount() {
	return m_events.size();
}
Il2CppWrapEvent* Il2CppWrapClass::GetEvent(uint64_t id) {
	InitEvents();

	if (m_events.contains(id))
		return m_events[id];

	return nullptr;
}
Il2CppWrapEvent** Il2CppWrapClass::GetEvents(size_t* cnt) {
	InitEvents();

	*cnt = m_events.size();
	Il2CppWrapEvent** events = new Il2CppWrapEvent * [*cnt];

	size_t i = 0;
	for (std::map<uint64_t, Il2CppWrapEvent*>::iterator it = m_events.begin(); it != m_events.end(); ++it) {
		events[i++] = it->second;
	}

	return events;
}

uint32_t Il2CppWrapClass::MethodCount() {
	return m_methods.size();
}
Il2CppWrapMethod* Il2CppWrapClass::GetMethod(uint64_t id) {
	InitMethods();

	if (m_methods.contains(id))
		return m_methods[id];

	return nullptr;
}
Il2CppWrapMethod* Il2CppWrapClass::GetMethod(const char* name, int argCount = -1) {
	uint64_t hash;
	if (m_methods.contains(hash = hashStr(name)))
		return m_methods[hash];

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	auto getMethod = ctx->GetExport<il2cpp_class_get_method_from_name>("il2cpp_class_get_method_from_name");
	if (!getMethod)
		return nullptr;

	MethodInfo* method = nullptr;
	Il2CppWrapMethod* wrapped_method = new Il2CppWrapMethod(this, method = (MethodInfo*)getMethod(m_cKlass, name, argCount));
	if (!method) {
		delete wrapped_method;
		return nullptr;
	}

	m_methods[hash] = wrapped_method;
	return wrapped_method;
}
Il2CppWrapMethod** Il2CppWrapClass::GetMethods(size_t* cnt) {
	InitMethods();

	*cnt = m_methods.size();
	Il2CppWrapMethod** methods = new Il2CppWrapMethod * [*cnt];

	size_t i = 0;
	for (std::map<uint64_t, Il2CppWrapMethod*>::iterator it = m_methods.begin(); it != m_methods.end(); ++it) {
		methods[i++] = it->second;
	}

	return methods;
}

bool Il2CppWrapClass::IsAssignable(Il2CppClass* klass) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	auto assignable = ctx->GetExport<il2cpp_class_is_assignable_from>("il2cpp_class_is_assignable_from");
	if (!assignable)
		return false;

	return assignable(m_cKlass, klass);
}

void Il2CppWrapClass::Clear() {
	m_cKlass = nullptr;
	m_iParent = nullptr;
	m_bInited = false;

	m_cName = nullptr;
	m_cNamespace = nullptr;
	m_bGeneric = false;
	m_bInterface = false;
	m_tType = nullptr;
	m_iFlags = -1;

	for (std::map<uint64_t, Il2CppWrapField*>::iterator it = m_fields.begin(); it != m_fields.end(); ++it) {
		Il2CppWrapField* field = it->second;
		field->Clear();
		delete field;
	}
	for (std::map<uint64_t, Il2CppWrapProperty*>::iterator it = m_properties.begin(); it != m_properties.end(); ++it) {
		Il2CppWrapProperty* property = it->second;
		property->Clear();
		delete property;
	}
	for (std::map<uint64_t, Il2CppWrapEvent*>::iterator it = m_events.begin(); it != m_events.end(); ++it) {
		Il2CppWrapEvent* event = it->second;
		event->Clear();
		delete event;
	}
	for (std::map<uint64_t, Il2CppWrapMethod*>::iterator it = m_methods.begin(); it != m_methods.end(); ++it) {
		Il2CppWrapMethod* method = it->second;
		method->Clear();
		delete method;
	}

	m_fields.clear();
	m_properties.clear();
	m_events.clear();
	m_methods.clear();
}

#pragma endregion
#pragma region Field

Il2CppWrapField::Il2CppWrapField(Il2CppWrapClass* parent, FieldInfo* field, bool init) {
	m_bSuccCreation = true;
	if (!field)
		m_bSuccCreation = false;

	m_fField = field;
	m_cParent = parent;

	if (init)
		Init();
}
bool Il2CppWrapField::Init() {
	if (m_bInited)
		return true;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	// Gets the name of the field
	FieldInfo** base = (FieldInfo**)m_fField;
	char* name = (char*)*base;
	if (name)
		m_cName = name;
	else {
		auto getName = ctx->GetExport<il2cpp_field_get_name>("il2cpp_field_get_name");
		if (!getName)
			return false;

		m_cName = getName(m_fField);
	}

	// Gets the type of the field
	Il2CppType* type = *(Il2CppType**)((char*)base + sizeof(char*));
	if (type)
		m_tType = type;
	else {
		auto getType = ctx->GetExport<il2cpp_field_get_type>("il2cpp_field_get_type");
		if (!getType)
			return false;

		m_tType = getType(m_fField);
	}

	int32_t offset = *(int32_t*)((char*)base + (sizeof(void*) * 3));
	if (offset < -1 || offset > 0xFFFFFF) {
		auto getOffset = ctx->GetExport<il2cpp_field_get_offset>("il2cpp_field_get_offset");
		if (!getOffset)
			return false;

		m_iOffset = getOffset(m_fField);
	}
	else m_iOffset = offset;

	// Finished
	return m_bInited = true;
}

__forceinline void Il2CppWrapField::GetValue(Il2CppObject* inst, void* value) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	if (inst) {
		auto getValue = ctx->GetExport<il2cpp_field_get_value>("il2cpp_field_get_value");
		if (!getValue)
			return;

		getValue(inst, m_fField, value);
	}
	else {
		auto getValue = ctx->GetExport<il2cpp_field_static_get_value>("il2cpp_field_static_get_value");
		if (!getValue)
			return;

		getValue(m_fField, value);
	}
}
Il2CppChar* Il2CppWrapField::GetString(Il2CppObject* inst, int32_t* len) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	size_t addr;
	GetValue(inst, &addr);

	if (!(void*)addr)
		return nullptr;

	return ctx->GetStringFromAddress((void*)addr, len);
}

void Il2CppWrapField::SetValue(Il2CppObject* inst, void* value) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	if (inst) {
		auto setValue = ctx->GetExport<il2cpp_field_set_value>("il2cpp_field_set_value");
		if (!setValue)
			return;

		setValue(inst, m_fField, value);
	}
	else {
		auto setValue = ctx->GetExport<il2cpp_field_static_set_value>("il2cpp_field_static_set_value");
		if (!setValue)
			return;

		setValue(m_fField, value);
	}
}
void Il2CppWrapField::SetString(Il2CppObject* inst, Il2CppChar* str) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	SetValue(inst, ctx->GetString(str));
}
void Il2CppWrapField::SetString(Il2CppObject* inst, const char* str) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	SetValue(inst, ctx->GetString(str));
}

void Il2CppWrapField::Clear() {
	m_fField = nullptr;
	m_cParent = nullptr;
	m_bInited = false;
	m_iOffset = 0;

	m_cName = nullptr;
	m_tType = nullptr;
}

#pragma endregion
#pragma region Property

Il2CppWrapProperty::Il2CppWrapProperty(Il2CppWrapClass* parent, PropertyInfo* prop, bool init) {
	m_bSuccCreation = true;
	if (!prop)
		m_bSuccCreation = false;

	m_pProperty = prop;
	m_cParent = parent;

	if (init)
		Init();
}
bool Il2CppWrapProperty::Init() {
	if (m_bInited)
		return true;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	// Gets the property name
	if (!m_cName) {
		auto getName = ctx->GetExport<il2cpp_property_get_name>("il2cpp_property_get_name");
		if (!getName)
			return false;

		m_cName = getName(m_pProperty);
	}

	// Gets the property getter
	if (!m_mGetter) {
		auto getGetter = ctx->GetExport<il2cpp_property_get_get_method>("il2cpp_property_get_get_method");
		if (!getGetter)
			return false;

		m_mGetter = new Il2CppWrapMethod(m_cParent, (MethodInfo*)getGetter(m_pProperty));
	}

	// Gets the property setter if it exists
	// Cause properties dont need to include a setter
	if (!m_mSetter) {
		auto getSetter = ctx->GetExport<il2cpp_property_get_set_method>("il2cpp_property_get_set_method");
		if (!getSetter)
			return false;

		MethodInfo* setter = (MethodInfo*)getSetter(m_pProperty);
		if (!setter)
			return m_bInited = true;

		m_mSetter = new Il2CppWrapMethod(m_cParent, setter);
	}

	// Finished
	return m_bInited = true;
}

void* Il2CppWrapProperty::GetValue(Il2CppObject* inst) {
	if (!m_mGetter)
		return nullptr;

	typedef void* (*GetterStatic)();
	typedef void* (*GetterInst)(void* self);

	if (!inst)
		return m_mGetter->GetPointerAs<GetterStatic>()();
	else return m_mGetter->GetPointerAs<GetterInst>()(inst);
}
Il2CppChar* Il2CppWrapProperty::GetString(Il2CppObject* inst, int32_t* len) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return nullptr;

	Il2CppString* str = GetValueAs<Il2CppString*>(inst);
	if (!str)
		return nullptr;

	return ctx->GetStringFromAddress(str, len);
}

void Il2CppWrapProperty::SetValue(Il2CppObject* inst, void* value) {
	if (!m_mSetter)
		return;

	typedef void (*SetterStatic)(void* val);
	typedef void (*SetterInst)(void* self, void* val);

	if (!inst)
		m_mSetter->GetPointerAs<SetterStatic>()(value);
	else m_mSetter->GetPointerAs<SetterInst>()(inst, value);
}
void Il2CppWrapProperty::SetString(Il2CppObject* inst, const char* str) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	SetValue(inst, ctx->GetString(str));
}
void Il2CppWrapProperty::SetString(Il2CppObject* inst, const Il2CppChar* str) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return;

	SetValue(inst, ctx->GetString(str));
}

void Il2CppWrapProperty::Clear() {
	m_pProperty = nullptr;
	m_cParent = nullptr;
	m_bInited = false;

	m_cName = nullptr;

	if (m_mGetter) {
		m_mGetter->Clear();
		delete m_mGetter;
	}
	if (m_mSetter) {
		m_mSetter->Clear();
		delete m_mSetter;
	}
}

#pragma endregion
#pragma region Event

Il2CppWrapEvent::Il2CppWrapEvent(Il2CppWrapClass* parent, EventInfo* event, bool init) {
	m_bSuccCreation = true;
	if (!event)
		m_bSuccCreation = false;

	m_eEvent = event;
	m_cParent = parent;

	if (init)
		Init();
}
bool Il2CppWrapEvent::Init() {
	if (m_bInited)
		return true;

	// Finished
	return m_bInited = true;
}

void Il2CppWrapEvent::Clear() {
	m_eEvent = nullptr;
	m_cParent = nullptr;
	m_bInited = false;

	m_cName = nullptr;
}

#pragma endregion
#pragma region Method

Il2CppWrapMethod::Il2CppWrapMethod(Il2CppWrapClass* parent, MethodInfo* method, bool init) {
	m_bSuccCreation = true;
	if (!method)
		m_bSuccCreation = false;

	m_mMethod = method;
	m_cParent = parent;

	if (init)
		Init();
}
bool Il2CppWrapMethod::Init() {
	if (m_bInited)
		return true;

	// Gets the first value inside the MethodInfo
	if (!m_mPointer)
		m_mPointer = *((MethodInfo**)m_mMethod);

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	if (!ctx)
		return false;

	// Gets the method name
	if (!m_cName) {
		auto getName = ctx->GetExport<il2cpp_method_get_name>("il2cpp_method_get_name");
		if (!getName)
			return false;

		m_cName = getName(m_mMethod);
	}

	// Gets the return type
	if (!m_tReturn) {
		auto getReturn = ctx->GetExport<il2cpp_method_get_return_type>("il2cpp_method_get_return_type");
		if (!getReturn)
			return false;

		m_tReturn = (Il2CppType*)getReturn(m_mMethod);
	}

	// Get slot
	auto getToken = ctx->GetExport<il2cpp_method_get_token>("il2cpp_method_get_token");
	auto getFlags = ctx->GetExport<il2cpp_method_get_flags>("il2cpp_method_get_flags");

	if (!getToken)
		return false;
	if (!getFlags)
		return false;

	char* slotAddr = (char*)m_mMethod + (sizeof(size_t) * 8); // 64, 32
	m_iToken = getToken(m_mMethod);

	if (*(uint32_t*)slotAddr != m_iToken)
		slotAddr += sizeof(size_t);
	if (*(uint32_t*)slotAddr != m_iToken)
		return false;

	uint32_t iflags = 0;
	uint32_t flags = getFlags(m_mMethod, &iflags);

	slotAddr += sizeof(uint32_t);

	if (*(uint16_t*)slotAddr != flags)
		return false;
	slotAddr += sizeof(uint16_t);
	if (*(uint16_t*)slotAddr != iflags)
		return false;
	slotAddr += sizeof(uint16_t);

	m_iSlot = *(uint16_t*)slotAddr;

	// Gets the params
	auto getParamCount = ctx->GetExport<il2cpp_method_get_param_count>("il2cpp_method_get_param_count");
	if (!getParamCount)
		return false;

	uint32_t count = getParamCount(m_mMethod);
	if (count == m_iParamCount)
		return m_bInited = true;

	if (m_arrParams) {
		for (uint32_t i = 0; i < m_iCreatedParams; i++) {
			delete m_arrParams[i];
		}

		delete[] m_arrParams;
		m_iCreatedParams = 0;
	}

	auto getParamName = ctx->GetExport<il2cpp_method_get_param_name>("il2cpp_method_get_param_name");
	auto getParam = ctx->GetExport<il2cpp_method_get_param>("il2cpp_method_get_param");

	if (!getParamName)
		return false;
	if (!getParam)
		return false;

	m_arrParams = new MethodParam * [count];
	for (uint32_t i = 0; i < count; i++) {
		MethodParam* param = new MethodParam();
		param->Type = (Il2CppType*)getParam(m_mMethod, i);
		param->Name = getParamName(m_mMethod, i);
		param->Index = i;

		m_arrParams[i] = param;
		m_iCreatedParams++;
	}
	m_iParamCount = count;

	// Finished
	return m_bInited = true;
}

void Il2CppWrapMethod::Clear() {
	m_mMethod = nullptr;
	m_cParent = nullptr;
	m_bInited = false;

	m_mPointer = nullptr;
	m_cName = nullptr;
	m_tReturn = nullptr;

	for (uint32_t i = 0; i < m_iCreatedParams; i++) {
		delete m_arrParams[i];
	}

	delete[] m_arrParams;
}

#pragma endregion

#pragma endregion

Il2CppContext::Il2CppContext(HMODULE gameAssembly, Il2CppWrapOptions* options) {
	m_hmGameAssembly = gameAssembly; // Sets the target HMODULE (GameAssembly)

	// Checks if we have provided valid options struct
	if (options == nullptr) {
		m_bLocalOptions = true; // Sets the local so we dont accidentaly free users options
		m_cOptions = new Il2CppWrapOptions();
	}
	else m_cOptions = options; // Sets the options

	m_cInstance = this;
}

HMODULE Il2CppContext::GetGameAssembly() {
	return m_hmGameAssembly;
}
uint64_t Il2CppContext::GetGameAssemblyBase() {
	// Gets the base address of the gameassembly cause thats how windows works
	return (uint64_t)m_hmGameAssembly;
}

void Il2CppContext::SetLoadIl2CppBounds(uint64_t start, uint64_t end) {
	if (!m_iBoundStart)
		m_iBoundStart = start;
	if (!m_iBoundEnd)
		m_iBoundEnd = end;
}
std::map<uint64_t, uint64_t> Il2CppContext::GetIl2CppExports() {
	if (m_mExports.size() > 0)
		return m_mExports;

	std::map<uint64_t, uint64_t> result;

	size_t size = 0;
	uint64_t* arr = Memory::ScanForPattern(m_cOptions->getModuleHandle("UnityPlayer.dll"), "48 8D 15 ? ? ? ?", &size); //48 8D 15 ? ? ? ? 45 33 C0
	for (size_t i = 0; i < size; i++) {
		uint64_t addr = arr[i];

		// Check if the current address is from LoadIl2Cpp
		if (addr > m_iBoundEnd || addr < m_iBoundStart)
			continue;

		hdes hde_data;
		hde_disasm((void*)addr, &hde_data); // Disassemble the first instruction

		// Gets the export name from the lea rdx, <exportName>
		uint64_t* exportName = (uint64_t*)(addr + hde_data.len + hde_data.disp.disp32); // Gets the name of the export
		uint64_t exportHash = hashStr(reinterpret_cast<char*>(exportName)); // Protect the name

		uint64_t exportAddr = addr; // This should point to address where UnityPlayer keeps its il2cpp function
		// Get to the call <LoadSymbol>
		while (hde_data.opcode != 0xE8) {
			exportAddr += hde_data.len;
			hde_disasm((void*)exportAddr, &hde_data);
		}

		// Gets the next instruction after call <LoadSymbol>
		// This next instruction should be our move <export>, rax
		exportAddr += hde_data.len;
		hde_disasm((void*)exportAddr, &hde_data);

		if (hde_data.opcode != 0x89) {
#if _DEBUG
			std::cout << "Didn't find the mov <export>, rax instruction" << std::endl;
#endif
			continue;
		}

		exportAddr += hde_data.len + hde_data.disp.disp32; // Add the offset to the address
		// Sets the result entry to the export
		result[exportHash] = *(uint64_t*)exportAddr; // Get the actual export of the dll on that address
	}

	m_mExports = result; // Cache the results

	delete[] arr;
	return result;
}

Il2CppMetadata* Il2CppContext::GetMetadata() {
	if (m_mMetadata != nullptr)
		return m_mMetadata;

	size_t count = 0;
	uint64_t* addrs = Memory::ScanForPattern(m_hmGameAssembly, "48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 89 05 ?? ?? ?? ??", &count);

	for (size_t i = 0; i < count; i++) {
		uint64_t addr = addrs[i];

		hdes data;
		hde_disasm((void*)addr, &data);

		char* str = (char*)(addr + data.disp.disp32 + data.len);
		if (strnlen_s(str, 30) > 20)
			continue;
		if (hashStr(str) != hashStr("global-metadata.dat"))
			continue;

		while (data.opcode != 0x89)
			hde_disasm((void*)(addr += data.len), &data);

		MetadataTemplate* metadata = *(MetadataTemplate**)(addr + data.disp.disp32 + data.len);
		if (metadata->sanity != 0xFAB11BAF) {
#if _DEBUG
			std::cout << "Got wrong metadata address!!!" << std::endl;
#else
			std::cout << std::hex << hashStr("Got wrong metadata address!!!") << std::endl; // 3c714c4a495f3fd2
#endif
			delete[] addrs;
			return nullptr;
		}

		m_mMetadata = (Il2CppMetadata*)metadata;
		il2cpp_version = metadata->version;

		delete[] addrs;
		return m_mMetadata;
	}

	delete[] addrs;
	return nullptr;
}
Il2CppDomain* Il2CppContext::GetDomain() {
	if (m_dDomainCache)
		return m_dDomainCache; // Return the cached version

	// This gets optimized
	Il2CppDomain* domain = GetExport<il2cpp_domain_get>("il2cpp_domain_get")();
	m_dDomainCache = domain;
	return domain;
}
Il2CppThread* Il2CppContext::Attach() {
	DWORD currId = GetCurrentThreadId();
	if (attached_threads.contains(currId))
		return attached_threads[currId];

	auto attach = GetExport<il2cpp_thread_attach>("il2cpp_thread_attach");
	if (!attach)
		return nullptr;

	Il2CppDomain* domain = GetDomain();
	if (!domain)
		return nullptr;

	Il2CppThread* th = attach(domain);
	attached_threads[currId] = th;
	return th;
}
Il2CppClasses* Il2CppContext::GetDefaults() {
	if (m_cClasses)
		return m_cClasses;

	Il2CppWrapImage* corlib = GetImage(hashStr("mscorlib.dll"));
	if (!corlib)
		return nullptr;

	Il2CppClasses* classes = new Il2CppClasses();
	classes->object_class = corlib->GetClass(hashStr("System"), hashStr("Object"))->GetClass();
	m_cObject = classes->object_class;

	classes->void_class = corlib->GetClass(hashStr("System"), hashStr("Void"))->GetClass();
	classes->boolean_class = corlib->GetClass(hashStr("System"), hashStr("Boolean"))->GetClass();
	classes->char_class = corlib->GetClass(hashStr("System"), hashStr("Char"))->GetClass();

	classes->byte_class = corlib->GetClass(hashStr("System"), hashStr("Byte"))->GetClass();
	classes->sbyte_class = corlib->GetClass(hashStr("System"), hashStr("SByte"))->GetClass();

	classes->int16_class = corlib->GetClass(hashStr("System"), hashStr("Int16"))->GetClass();
	classes->uint16_class = corlib->GetClass(hashStr("System"), hashStr("UInt16"))->GetClass();

	classes->int32_class = corlib->GetClass(hashStr("System"), hashStr("Int32"))->GetClass();
	classes->uint32_class = corlib->GetClass(hashStr("System"), hashStr("UInt32"))->GetClass();

	classes->int64_class = corlib->GetClass(hashStr("System"), hashStr("Int64"))->GetClass();
	classes->uint64_class = corlib->GetClass(hashStr("System"), hashStr("UInt64"))->GetClass();

	classes->int_class = corlib->GetClass(hashStr("System"), hashStr("IntPtr"))->GetClass();
	classes->uint_class = corlib->GetClass(hashStr("System"), hashStr("UIntPtr"))->GetClass();

	classes->single_class = corlib->GetClass(hashStr("System"), hashStr("Single"))->GetClass();
	classes->double_class = corlib->GetClass(hashStr("System"), hashStr("Double"))->GetClass();

	classes->string_class = corlib->GetClass(hashStr("System"), hashStr("String"))->GetClass();
	classes->enum_class = corlib->GetClass(hashStr("System"), hashStr("Enum"))->GetClass();
	classes->array_class = corlib->GetClass(hashStr("System"), hashStr("Array"))->GetClass();
	classes->delegate_class = corlib->GetClass(hashStr("System"), hashStr("Delegate"))->GetClass();
	classes->multicastdelegate_class = corlib->GetClass(hashStr("System"), hashStr("MulticastDelegate"))->GetClass();

	return m_cClasses = classes;
}

#pragma region Image

Il2CppWrapImage* Il2CppContext::GetImage(uint64_t img) {
	if (m_mImageCache.contains(img))
		return m_mImageCache[img];

	auto getImage = GetExport<il2cpp_assembly_get_image>("il2cpp_assembly_get_image");
	auto getName = GetExport<il2cpp_image_get_name>("il2cpp_image_get_name");

	size_t cnt = 0;
	Il2CppAssembly** assemblies = (Il2CppAssembly**)GetExport<il2cpp_domain_get_assemblies>("il2cpp_domain_get_assemblies")(GetDomain(), &cnt);

	Il2CppWrapImage* result = nullptr;
	for (size_t i = 0; i < cnt; i++) {
		Il2CppImage* image = (Il2CppImage*)getImage(assemblies[i]);
		uint64_t hash = hashStr(getName(image));
		// This image must exist due to it already being loaded
		Il2CppWrapImage* wrapped_image = new Il2CppWrapImage(image);
		if (m_mImageCache.contains(hash)) {
			delete wrapped_image;
			continue;
		}

		if (!result && hash == img)
			result = wrapped_image;
		m_mImageCache[hash] = wrapped_image;
	}

	return result;
}
Il2CppWrapImage** Il2CppContext::GetImages(size_t* cnt) {
	auto getAssemblies = GetExport<il2cpp_domain_get_assemblies>("il2cpp_domain_get_assemblies");
	if (!getAssemblies)
		return nullptr;

	size_t asmCnt = 0;
	Il2CppAssembly** assemblies = (Il2CppAssembly**)getAssemblies(GetDomain(), &asmCnt);
	Il2CppWrapImage** images = new Il2CppWrapImage * [asmCnt];
	if (asmCnt != m_mImageCache.size()) {
		auto getImage = GetExport<il2cpp_assembly_get_image>("il2cpp_assembly_get_image");
		if (!getImage)
			return nullptr;

		for (size_t i = 0; i < asmCnt; i++) {
			Il2CppWrapImage* wrapped_image = new Il2CppWrapImage((Il2CppImage*)getImage(assemblies[i]));
			uint64_t hash = hashStr(wrapped_image->GetName());
			if (m_mImageCache.contains(hash)) {
				images[i] = m_mImageCache[hash];

				wrapped_image->Clear();
				delete wrapped_image;
				continue;
			}

			m_mImageCache[hash] = wrapped_image;
			images[i] = wrapped_image;
		}
	}
	else {
		size_t counter = 0;
		for (std::map<uint64_t, Il2CppWrapImage*>::iterator it = m_mImageCache.begin(); it != m_mImageCache.end(); ++it)
			images[counter++] = it->second;
	}

	if (cnt)
		*cnt = asmCnt;
	return images;
}

#pragma endregion
#pragma region String

Il2CppString* Il2CppContext::GetString(const char* str) {
	il2cpp_string_new strNew = GetExport<il2cpp_string_new>("il2cpp_string_new");
	return strNew(str);
}
Il2CppString* Il2CppContext::GetString(const Il2CppChar* str) {
	il2cpp_string_new_utf16 strNew = GetExport<il2cpp_string_new_utf16>("il2cpp_string_new_utf16");
	return strNew(str, lstrlenW((wchar_t*)str));
}
__forceinline Il2CppChar* Il2CppContext::GetStringFromAddress(void* str, int32_t* len) {
	auto getLen = GetExport<il2cpp_string_length>("il2cpp_string_length");
	auto getChars = GetExport<il2cpp_string_chars>("il2cpp_string_chars");

	if (!getLen)
		return nullptr;
	if (!getChars)
		return nullptr;

	if (len)
		*len = getLen((Il2CppString*)str);
	return getChars((Il2CppString*)str);
}

#pragma endregion
#pragma region Memory

void* Il2CppContext::Allocate(size_t size) {
	il2cpp_alloc alloc = GetExport<il2cpp_alloc>("il2cpp_alloc");
	return alloc(size);
}
void Il2CppContext::Free(void* ptr) {
	il2cpp_free il2free = GetExport<il2cpp_free>("il2cpp_free");
	return il2free(ptr);
}

#pragma endregion
#pragma region Method

void Il2CppContext::AddICall(const char* icall, void* methodPtr) {
	il2cpp_add_internal_call add = GetExport<il2cpp_add_internal_call>("il2cpp_add_internal_call");
	return add(icall, (Il2CppMethodPointer)methodPtr);
}
void* Il2CppContext::ResolveICall(const char* icall) {
	il2cpp_resolve_icall resolve = GetExport<il2cpp_resolve_icall>("il2cpp_resolve_icall");
	return resolve(icall);
}

#pragma endregion
#pragma region Object

__forceinline Il2CppObject* Il2CppContext::Box(Il2CppClass* klass, void* data) {
	auto obj_box = GetExport<il2cpp_value_box>("il2cpp_value_box");
	if (!obj_box)
		return nullptr;

	return obj_box(klass, data);
}
Il2CppObject* Il2CppContext::Box(Il2CppWrapClass* klass, void* data) {
	return Box(klass->GetClass(), data);
}

void* Il2CppContext::Unbox(Il2CppObject* obj) {
	auto obj_unbox = GetExport<il2cpp_object_unbox>("il2cpp_object_unbox");
	if (!obj_unbox)
		return nullptr;

	return obj_unbox(obj);
}

#pragma endregion
#pragma region Array

__forceinline Il2CppArray* Il2CppContext::NewSZArray(Il2CppClass* klass, uintptr_t size) {
	auto arr_newspec = GetExport<il2cpp_array_new>("il2cpp_array_new");
	if (!arr_newspec)
		return nullptr;

	return arr_newspec(klass, size);
}
Il2CppArray* Il2CppContext::NewSZArray(Il2CppWrapClass* klass, uintptr_t size) {
	return NewSZArray(klass->GetClass(), size);
}
Il2CppArray* Il2CppContext::NewObjectArray(uintptr_t size) {
	if (!m_cObject) {
		Il2CppWrapImage* corlib = GetImage(hashStr("mscorlib.dll"));
		if (!corlib)
			return nullptr;

		m_cObject = corlib->GetClass(hashStr("System"), hashStr("Object"))->GetClass();
	}

	return NewSZArray(m_cObject, size);
}

#pragma endregion

void Il2CppContext::Clear() {
	// This seems to freeze the game
	// Also unity handles this by it self
	/*auto detach = GetExport<il2cpp_thread_detach>(hashStr("il2cpp_thread_detach"));
	if (detach) {
		for (std::map<DWORD, Il2CppThread*>::iterator it = attached_threads.begin(); it != attached_threads.end(); it++)
			detach(it->second);
	}*/

	for (std::map<uint64_t, Il2CppWrapImage*>::iterator it = m_mImageCache.begin(); it != m_mImageCache.end(); ++it) {
		Il2CppWrapImage* img = it->second;
		if (!img)
			continue;

		img->Clear();
		delete img;
	}

	m_mImageCache.clear();
	attached_threads.clear();
	m_mExports.clear();

	m_mMetadata = nullptr;
	m_dDomainCache = nullptr;

	if (m_cClasses)
		delete m_cClasses;
	if (m_bLocalOptions)
		delete m_cOptions; // Free the memory of the local options
}