#include "../Source.hpp"

static std::map<Il2CppImage*, ImageStorage*> m_mImageData;
static Il2CppImage* lastImage = nullptr;
static ImageStorage* lastStr = nullptr;

ImageStorage* GetStorage(Il2CppImage* img, bool create = true) {
	if (img == lastImage)
		return lastStr;

	ImageStorage* str = nullptr;
	if (!m_mImageData.contains(img)) {
		if (!create)
			return nullptr;

		str = new ImageStorage(img);
		m_mImageData[img] = str;
	}
	else str = m_mImageData[img];

	lastImage = img;
	return lastStr = str;
}

void Il2CppWrapImage::CleanCaches() {
	for (std::map<Il2CppImage*, ImageStorage*>::iterator it = m_mImageData.begin(); it != m_mImageData.end(); it++)
		it->second->Cleanup();
}
void Il2CppWrapImage::Clear() {
	for (std::map<Il2CppImage*, ImageStorage*>::iterator it = m_mImageData.begin(); it != m_mImageData.end(); it++)
		it->second->Dispose();

	m_mImageData.clear();
}

Il2CppWrapClass* Il2CppWrapImage::GetClass(uint64_t ns, uint64_t cl) {
	ImageStorage* str = GetStorage(this);
	if (!str)
		return nullptr;

	return (Il2CppWrapClass*)str->GetClass(ns, cl);
}
Il2CppWrapClass** Il2CppWrapImage::GetClasses(size_t* cnt) {
	ImageStorage* str = GetStorage(this);
	if (!str)
		return nullptr;

	return (Il2CppWrapClass**)str->GetClasses(cnt);
}
Il2CppWrapClass** Il2CppWrapImage::GetClassesFromNamesapce(uint64_t id, size_t* cnt) {
	ImageStorage* str = GetStorage(this);
	if (!str)
		return nullptr;

	return (Il2CppWrapClass**)str->GetClassesByNamespace(id, cnt);
}

void Il2CppWrapImage::Cleanup() {
	ImageStorage* str = GetStorage(this, false);
	if (!str)
		return;

	str->Cleanup();
}
void Il2CppWrapImage::Dispose() {
	ImageStorage* str = GetStorage(this, false);
	if (!str)
		return;

	Il2CppWrapClass::Dispose(this);
	str->Dispose();

	m_mImageData.erase(this);
}