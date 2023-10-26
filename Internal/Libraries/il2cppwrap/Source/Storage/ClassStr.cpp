#include "../Source.hpp"

static il2cpp_class_get_methods cGetMethod = nullptr;
static il2cpp_class_get_nested_types cGetNested = nullptr;

ClassStorage::ClassStorage(Il2CppClass* klass) : m_cKlass((Il2CppWrapClass*)klass) {}

void ClassStorage::InitFields() {
	if (m_mFields.size() > 0)
		return;

	uint16_t fcnt = m_cKlass->GetFieldCount();
	FieldInfo* fields = m_cKlass->fields;

	for (uint16_t i = 0; i < fcnt; i++) {
		FieldInfo* fi = fields + i;
		m_mFields[i2cHashStr(fi->name)] = fi;
	}
}
void ClassStorage::InitProperties() {
	if (m_mProperties.size() > 0)
		return;

	uint16_t pcnt = m_cKlass->GetPropertyCount();
	PropertyInfo* props = (PropertyInfo*)m_cKlass->properties;

	for (uint16_t i = 0; i < pcnt; i++) {
		PropertyInfo* pi = props + i;
		m_mProperties[i2cHashStr(pi->name)] = pi;
	}
}
void ClassStorage::InitEvents() {
	if (m_mEvents.size() > 0)
		return;

	uint16_t ecnt = m_cKlass->GetEventCount();
	EventInfo* events = (EventInfo*)m_cKlass->events;

	for (uint16_t i = 0; i < ecnt; i++) {
		EventInfo* ei = events + i;
		m_mEvents[i2cHashStr(ei->name)] = ei;
	}
}
void ClassStorage::InitMethods() {
	if (m_mMethods.size() > 0)
		return;

	if (!cGetMethod)
		cGetMethod = getExport(Il2CppContext::GetInstance(), il2cpp_class_get_methods);

	void* iter = nullptr;
	Il2CppWrapMethod* method = nullptr;
	while (method = (Il2CppWrapMethod*)cGetMethod(m_cKlass, &iter)) {
		if (!method)
			break;

		/*uint64_t hash = i2cHashStr(method->GetName());
		if (m_mMethods.contains(hash)) {
			m_mMethods[hash].push_back(method);
			continue;
		}*/

		m_mMethods[i2cHashStr(method->GetName())].push_back(method);
		//m_mMethods[i2cHashStr(method->GetName())] = method;
	}
}
void ClassStorage::InitNested() {
	if (m_mNested.size() > 0)
		return;

	if (!cGetNested)
		cGetNested = getExport(Il2CppContext::GetInstance(), il2cpp_class_get_nested_types);

	void* iter = nullptr;
	Il2CppWrapClass* klass = nullptr;
	while (klass = (Il2CppWrapClass*)cGetNested(m_cKlass, &iter)) {
		if (!klass)
			break;

		m_mNested[i2cHashStr(klass->name)] = klass;
	}
}

Il2CppWrapField* ClassStorage::GetField(uint64_t id) {
	if (m_iLastField == id)
		return (Il2CppWrapField*)m_fLastField;

	InitFields();

	if (!m_mFields.contains(id))
		return nullptr;

	FieldInfo* fi = m_mFields[id];
	m_iLastField = id;

	return (Il2CppWrapField*)(m_fLastField = fi);
}
Il2CppWrapField** ClassStorage::GetFields(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_AllFields)
		return (Il2CppWrapField**)m_AllFields;

	InitFields();

	std::vector<FieldInfo*> fields;
	for (std::map<uint64_t, FieldInfo*>::iterator it = m_mFields.begin(); it != m_mFields.end(); it++)
		fields.push_back(it->second);

	FieldInfo** result = new FieldInfo*[*cnt = fields.size()];
	m_vArrays.push_back(result);

	size_t cntr = 0;
	for (FieldInfo* fi : fields) {
		result[cntr] = fields.at(cntr);
		cntr++;
	}

	fields.clear();

	m_AllFields = result;
	return (Il2CppWrapField**)result;
}

Il2CppWrapProperty* ClassStorage::GetProperty(uint64_t id) {
	if (m_iLastProperty == id)
		return (Il2CppWrapProperty*)m_pLastProperty;

	InitProperties();

	if (!m_mProperties.contains(id))
		return nullptr;

	PropertyInfo* pi = m_mProperties[id];
	m_iLastProperty = id;

	return (Il2CppWrapProperty*)(m_pLastProperty = pi);
}
Il2CppWrapProperty** ClassStorage::GetProperties(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_AllProps)
		return (Il2CppWrapProperty**)m_AllProps;


	InitProperties();

	std::vector<PropertyInfo*> props;
	for (std::map<uint64_t, PropertyInfo*>::iterator it = m_mProperties.begin(); it != m_mProperties.end(); it++)
		props.push_back(it->second);

	PropertyInfo** result = new PropertyInfo*[*cnt = props.size()];
	m_vArrays.push_back(result);

	size_t cntr = 0;
	for (PropertyInfo* fi : props) {
		result[cntr] = props.at(cntr);
		cntr++;
	}

	props.clear();

	m_AllProps = result;
	return (Il2CppWrapProperty**)result;
}

Il2CppWrapEvent* ClassStorage::GetEvent(uint64_t id) {
	if (m_iLastEvent == id)
		return (Il2CppWrapEvent*)m_eLastEvent;

	InitEvents();

	if (!m_mEvents.contains(id))
		return nullptr;

	EventInfo* ei = m_mEvents[id];
	m_iLastEvent = id;

	return (Il2CppWrapEvent*)(m_eLastEvent = ei);
}
Il2CppWrapEvent** ClassStorage::GetEvents(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_AllEvents)
		return (Il2CppWrapEvent**)m_AllEvents;

	InitEvents();

	std::vector<EventInfo*> events;
	for (std::map<uint64_t, EventInfo*>::iterator it = m_mEvents.begin(); it != m_mEvents.end(); it++)
		events.push_back(it->second);

	EventInfo** result = new EventInfo*[*cnt = events.size()];
	m_vArrays.push_back(result);

	size_t cntr = 0;
	for (EventInfo* fi : events) {
		result[cntr] = events.at(cntr);
		cntr++;
	}

	events.clear();

	m_AllEvents = result;
	return (Il2CppWrapEvent**)result;
}

Il2CppWrapMethod* ClassStorage::GetMethod(uint64_t id, int mSig) {
	if (m_iLastMethod == id && m_iLastMethodSig == mSig)
		return (Il2CppWrapMethod*)m_mLastMethod;

	InitMethods();

	if (!m_mMethods.contains(id))
		return nullptr;

	std::vector<MethodInfo*> methods = m_mMethods[id];
	MethodInfo* result = nullptr;

	for (MethodInfo* mi : methods)
		if (((Il2CppWrapMethod*)mi)->GetParamCount() == mSig) {
			result = mi;
			break;
		}
	m_iLastMethod = id;
	m_iLastMethodSig = mSig;

	return (Il2CppWrapMethod*)(m_mLastMethod = result);
}
Il2CppWrapMethod** ClassStorage::GetMethods(uint64_t id, size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_iLastSameMethod == id)
		return (Il2CppWrapMethod**)m_SameMethods;

	InitMethods();

	// We dont need to reset cache as its still valid
	if (!m_mMethods.contains(id))
		return nullptr;

	if (m_SameMethods)
		delete[] m_SameMethods; // No need to set to nullptr as we will overwrite it

	std::vector<MethodInfo*> methods = m_mMethods[id];
	MethodInfo** result = new MethodInfo*[methods.size()];
	if (!m_SameMethods)
		m_vArrays.push_back(result);

	size_t cntr = 0;
	for (MethodInfo* mi : methods) {
		result[cntr] = methods.at(cntr);
		cntr++;
	}

	m_SameMethods = result;
	return (Il2CppWrapMethod**)result;
}
Il2CppWrapMethod** ClassStorage::GetMethods(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_AllMethods)
		return (Il2CppWrapMethod**)m_AllMethods;

	InitMethods();

	std::vector<MethodInfo*> methods;
	for (std::map<uint64_t, std::vector<MethodInfo*>>::iterator it = m_mMethods.begin(); it != m_mMethods.end(); it++)
		for (MethodInfo* mi : it->second)
			methods.push_back(mi);

	MethodInfo** result = new MethodInfo*[*cnt = methods.size()];
	m_vArrays.push_back(result);

	size_t cntr = 0;
	for (MethodInfo* fi : methods) {
		result[cntr] = methods.at(cntr);
		cntr++;
	}

	methods.clear();

	m_AllMethods = result;
	return (Il2CppWrapMethod**)result;
}

Il2CppWrapClass* ClassStorage::GetNested(uint64_t id) {
	if (m_iLastNested == id)
		return (Il2CppWrapClass*)m_cLastNested;

	InitNested();

	if (!m_mNested.contains(id))
		return nullptr;

	Il2CppClass* k = m_mNested[id];
	m_iLastNested = id;

	return (Il2CppWrapClass*)(m_cLastNested = k);
}
Il2CppWrapClass** ClassStorage::GetNested(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (m_AllNested)
		return (Il2CppWrapClass**)m_AllNested;

	InitNested();

	std::vector<Il2CppClass*> nested;
	for (std::map<uint64_t, Il2CppClass*>::iterator it = m_mNested.begin(); it != m_mNested.end(); it++)
		nested.push_back(it->second);

	Il2CppClass** result = new Il2CppClass*[*cnt = nested.size()];
	m_vArrays.push_back(result);

	size_t cntr = 0;
	for (Il2CppClass* fi : nested) {
		result[cntr] = nested.at(cntr);
		cntr++;
	}

	nested.clear();

	m_AllNested = result;
	return (Il2CppWrapClass**)result;
}

void ClassStorage::Cleanup() {
	for (void* ptr : m_vArrays)
		if (ptr && (int)ptr != 0x8123) {
			delete[] ptr;
			ptr = nullptr;
		}
		else ptr = nullptr;
	m_vArrays.clear();

	m_mFields.clear();
	m_mProperties.clear();
	m_mEvents.clear();
	m_mMethods.clear();
	m_mNested.clear();

	m_iLastField = 0;
	m_iLastProperty = 0;
	m_iLastEvent = 0;
	m_iLastMethod = 0;
	m_iLastMethodSig = 0;
	m_fLastField = nullptr;
	m_pLastProperty = nullptr;
	m_eLastEvent = nullptr;
	m_mLastMethod = nullptr;

	m_AllFields = nullptr;
	m_AllProps = nullptr;
	m_AllEvents = nullptr;
	m_AllMethods = nullptr;
	m_AllNested = nullptr;
	m_SameMethods = nullptr;
}
void ClassStorage::Dispose() {
	Cleanup();

	delete this;
}