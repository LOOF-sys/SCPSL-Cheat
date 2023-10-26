#pragma once

class ClassStorage {
public:
	ClassStorage(Il2CppClass* klass);

	Il2CppWrapField* GetField(uint64_t id);
	Il2CppWrapField** GetFields(size_t* cnt);

	Il2CppWrapProperty* GetProperty(uint64_t id);
	Il2CppWrapProperty** GetProperties(size_t* cnt);

	Il2CppWrapEvent* GetEvent(uint64_t id);
	Il2CppWrapEvent** GetEvents(size_t* cnt);

	Il2CppWrapMethod* GetMethod(uint64_t id, int argCnt);
	Il2CppWrapMethod** GetMethods(uint64_t id, size_t* cnt);
	Il2CppWrapMethod** GetMethods(size_t* cnt);

	Il2CppWrapClass* GetNested(uint64_t id);
	Il2CppWrapClass** GetNested(size_t* cnt);

	void Cleanup();
	void Dispose();

private:
	void InitFields();
	void InitProperties();
	void InitEvents();
	void InitMethods();
	void InitNested();

private:
	Il2CppWrapClass* m_cKlass = nullptr;

	std::map<uint64_t, FieldInfo*> m_mFields;
	std::map<uint64_t, PropertyInfo*> m_mProperties;
	std::map<uint64_t, EventInfo*> m_mEvents;
	std::map<uint64_t, std::vector<MethodInfo*>> m_mMethods;
	std::map<uint64_t, Il2CppClass*> m_mNested;

	// Speed up the searching by caching
	uint64_t m_iLastField = 0;
	FieldInfo* m_fLastField = nullptr;
	uint64_t m_iLastProperty = 0;
	PropertyInfo* m_pLastProperty = nullptr;
	uint64_t m_iLastEvent = 0;
	EventInfo* m_eLastEvent = nullptr;
	uint64_t m_iLastMethod = 0;
	uint64_t m_iLastMethodSig = 0;
	MethodInfo* m_mLastMethod = nullptr;
	uint64_t m_iLastSameMethod = 0;
	MethodInfo** m_SameMethods = nullptr;
	uint64_t m_iLastNested = 0;
	Il2CppClass* m_cLastNested = nullptr;

	// Cached arrays
	FieldInfo** m_AllFields = nullptr;
	PropertyInfo** m_AllProps = nullptr;
	EventInfo** m_AllEvents = nullptr;
	MethodInfo** m_AllMethods = nullptr;
	Il2CppClass** m_AllNested = nullptr;

	// Holds arrays that are created by our instance
	std::vector<void*> m_vArrays;
};