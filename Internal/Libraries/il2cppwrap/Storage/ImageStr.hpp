#pragma once

class ImageStorage {
public:
	ImageStorage(Il2CppImage* img);

	Il2CppClass* GetClass(uint64_t ns_id, uint64_t cl_id);
	Il2CppClass** GetClasses(size_t* cnt);
	Il2CppClass** GetClassesByNamespace(uint64_t id, size_t* cnt);

	void Cleanup();
	void Dispose();

private:
	// Not inlining this func due to it being kinda big
	bool InitClasses();

private:
	// Main class data
	Il2CppImage* m_iImage = nullptr;
	std::map<uint64_t, std::map<uint64_t, Il2CppClass*>> m_mNamespaces;

	// Makes class searching process faster
	uint64_t m_iLastNamespace = 0;
	uint64_t m_iLastClass = 0;
	std::map<uint64_t, Il2CppClass*> m_mLastNs;
	Il2CppClass* m_cLastClass = nullptr;

	// Cache of GetClasses
	size_t m_iLastClsCount = 0;
	Il2CppClass** m_AllClasses = nullptr;

	// Holds every object that needs to be cleaned and is created by us
	std::vector<void*> m_vPtrs;
};