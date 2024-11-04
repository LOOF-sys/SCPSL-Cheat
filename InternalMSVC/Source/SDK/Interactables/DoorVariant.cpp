#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* DoorVariant::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("Interactables.Interobjects.DoorUtils"), I2CHS("DoorVariant"));
	return m_cKlass;
}

HashSet* DoorVariant::GetAllDoors() {
	static Il2CppWrapField* allDoors = GetClass()->GetField(I2CHS("AllDoors"));
	return allDoors->GetValueAs<HashSet*>(nullptr);
}
void DoorVariant::ToggleColliders(bool canPass) {
	static Il2CppWrapField* collFld = nullptr;
	if (!collFld) {
		auto k = GetClass()->GetField(I2CHS("_colliders"));
		if (!k)
			return;

		collFld = k;
	}

	Il2CppWrapArray* colls = collFld->GetValueAs<Il2CppWrapArray*>(this);
	for (size_t i = 0; i < colls->max_len; i++) {
		Collider* coll = colls->GetValue(i, nullptr);
		if (!coll)
			continue;

		GameObject* go = coll->GetGameObject();
		go->SetActive(!canPass);
	}
}