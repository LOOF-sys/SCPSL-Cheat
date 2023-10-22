#include "../Source.hpp"

static il2cpp_image_get_class_count imgGetCCount = nullptr;
static il2cpp_image_get_class imgGetC = nullptr;

ImageStorage::ImageStorage(Il2CppImage* img) : m_iImage(img) {
	Il2CppContext* ctx = Il2CppContext::GetInstance();

	if (!imgGetCCount)
		imgGetCCount = getExport(ctx, il2cpp_image_get_class_count);
	if (!imgGetC)
		imgGetC = getExport(ctx, il2cpp_image_get_class);
}

bool ImageStorage::InitClasses() {
	if (!imgGetCCount || !imgGetC)
		return false;

	size_t currCount = imgGetCCount(m_iImage);
	if (currCount == m_iLastClsCount)
		return false;

	uint64_t lastId = 0;
	std::map<uint64_t, Il2CppClass*> last;
	for (size_t i = 0; i < currCount; i++) {
		Il2CppWrapClass* klass = (Il2CppWrapClass*)imgGetC(m_iImage, i);

		uint64_t nsId = i2cHashStr(klass->namespaze);
		uint64_t cId = i2cHashStr(klass->name);

		if (nsId == lastId) {
			last[cId] = klass;
			m_mNamespaces[nsId] = last;

			continue;
		}

		std::map<uint64_t, Il2CppClass*> ns;
		if (m_mNamespaces.contains(nsId))
			ns = m_mNamespaces[nsId];

		ns[cId] = klass;

		last = ns;
		lastId = nsId;
		m_mNamespaces[nsId] = last;
	}

	return true;
}

Il2CppClass* ImageStorage::GetClass(uint64_t ns_id, uint64_t cl_id) {
	if (cl_id == m_iLastClass)
		return m_cLastClass;

	InitClasses();

	if (ns_id == m_iLastNamespace) {
		if (!m_mLastNs.contains(cl_id))
			return nullptr;

		m_iLastClass = cl_id;
		return m_cLastClass = m_mLastNs[cl_id];
	}

	if (!m_mNamespaces.contains(ns_id))
		return nullptr;

	// Its better to set it as last even tho there might be no class to find
	m_iLastNamespace = ns_id;
	m_mLastNs = m_mNamespaces[ns_id];

	if (!m_mLastNs.contains(cl_id))
		return nullptr;

	m_iLastClass = cl_id;
	return m_cLastClass = m_mLastNs[cl_id];
}
Il2CppClass** ImageStorage::GetClasses(size_t* cnt) {
	if (!cnt)
		return nullptr;

	if (!InitClasses() && m_AllClasses) {
		*cnt = m_iLastClsCount;
		return m_AllClasses;
	}

	if (m_AllClasses)
		delete[] m_AllClasses; // No need to set to nullptr as we will over write it

	std::vector<Il2CppClass*> klasses;
	for (std::map<uint64_t, std::map<uint64_t, Il2CppClass*>>::iterator ns = m_mNamespaces.begin(); ns != m_mNamespaces.end(); ns++) {
		std::map<uint64_t, Il2CppClass*> cls = ns->second;
		
		for (std::map<uint64_t, Il2CppClass*>::iterator it = cls.begin(); it != cls.end(); it++)
			klasses.push_back(it->second);
	}

	Il2CppClass** result = new Il2CppClass*[*cnt = klasses.size()];
	m_vPtrs.push_back(result);

	size_t cntr = 0;
	for (Il2CppClass* klass : klasses) {
		result[cntr] = klasses.at(cntr); // HAHA warning
		cntr++; // Putting this as the last for safety reasons
	}

	klasses.clear();

	m_AllClasses = result;
	return result;
}
Il2CppClass** ImageStorage::GetClassesByNamespace(uint64_t id, size_t* cnt) {
	if (!cnt)
		return nullptr;

	InitClasses();

	if (!m_mNamespaces.contains(id)) {
		*cnt = 0;
		return nullptr;
	}

	std::map<uint64_t, Il2CppClass*> idtok = m_mNamespaces[id];
	std::vector<Il2CppClass*> klasses;
	for (std::map<uint64_t, Il2CppClass*>::iterator it = idtok.begin(); it != idtok.end(); it++)
		klasses.push_back(it->second);

	Il2CppClass** result = new Il2CppClass*[*cnt = klasses.size()];
	m_vPtrs.push_back(result);

	size_t cntr = 0;
	for (Il2CppClass* klass : klasses) 
		result[cntr++] = klass;

	klasses.clear();
	return result;
}

void ImageStorage::Cleanup() {
	for (void* ptr : m_vPtrs)
		if (ptr && (int)ptr != 0x8123) {
			delete[] ptr;
			ptr = nullptr;
		}
		else ptr = nullptr;
	m_vPtrs.clear();

	for (std::map<uint64_t, std::map<uint64_t, Il2CppClass*>>::iterator ns = m_mNamespaces.begin(); ns != m_mNamespaces.end(); ns++)
		ns->second.clear();
	m_mNamespaces.clear();

	m_iLastClsCount = 0;
	m_AllClasses = nullptr; // Can set to nullptr as we already deleted the array
}
void ImageStorage::Dispose() {
	Cleanup();

	delete this;
}