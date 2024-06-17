#include "../../Source.hpp"

#if !PRODUCTION

#pragma region Types & Definitions

typedef Bounds(__fastcall* fGetBounds)(GameObject* obj);

#define PRINT_ADDR(text, ptr) std::cout << text << " 0x" << std::hex << ptr << std::endl

#pragma endregion
#pragma region Variables

static DebugFeature* myInst = nullptr;
static Il2CppWrapClass* meshClass = nullptr;
static fGetBounds getBounds = nullptr;

static ReferenceHub* myHub = nullptr;

#pragma endregion


void DebugFeature::Start() {
	myInst = this;

	CallUpdatePlrs = true;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_UECore));
	if (!img)
		return;

	meshClass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Mesh"));
	if (!meshClass) {
		logger->Error("Failed to get UE.Mesh!");
		return;
	}

	Il2CppWrapProperty* prop = meshClass->GetProperty(I2CHS("bounds"));
	if (!prop) {
		logger->Error("Failed to get 'bounds' prop!");
		return;
	}

	getBounds = ((Il2CppWrapMethod*)prop->get)->GetAs<fGetBounds>();
}
void DebugFeature::Update() {
	return;

	if (!Spam || !myHub)
		return;

	static Il2CppWrapClass* fpmClass = FPMModule::GetClass();
	GameObject* obj = myHub->GetGameObject();
	/*Il2CppWrapClass* klass = obj->GetClass();

	size_t cnt = 0;
	Il2CppWrapMethod** methods = klass->GetMethods(&cnt);
	for (size_t i = 0; i < cnt; i++) {
		Il2CppWrapMethod* mth = methods[i];
		if (!mth)
			continue;

		std::cout << "Method#" << std::dec << (int)i << ": ";
		std::cout << mth->GetName();
		if (mth->IsGeneric())
			std::cout << "<T>";
		
		std::cout << "(";
		for (uint8_t i = 0; i < mth->GetParamCount(); i++) {
			Il2CppType* arg = (Il2CppType*)mth->parameters[i];
			std::cout << "0x" << std::hex << arg->type << " arg" << std::dec << (int)i << ", ";
		}
		std::cout << ")";

		std::cout << " -> 0x" << std::hex << mth->GetReturnType()->type << std::endl;
	}*/

	high_resolution_clock::time_point start = high_resolution_clock::now();

	FPMModule* fpmm = obj->GetComponent<FPMModule>(fpmClass);

	high_resolution_clock::time_point end = high_resolution_clock::now();
	auto nanos = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
	std::cout << "CustomGetComponent took: " << std::dec << nanos.count() << "ms" << std::endl;

	PRINT_ADDR("FPMM:", fpmm);
	if (!fpmm)
		return;

	CharacterModel* model = fpmm->GetCharModel();
	PRINT_ADDR("CharacterOBJ:", model);
	if (!model)
		return;

	Il2CppWrapArray* renders = model->GetRenderers();
	PRINT_ADDR("Renderers:", renders); 

	std::cout << "IsVisible: " << (model->IsVisible() ? "True" : "False") << std::endl;
	if (renders) {
		std::cout << "Array len: " << (int)renders->max_len << std::endl;
		for (size_t i = 0; i < renders->max_len; i++) {
			Renderer* rend = renders->GetValue<Renderer*>(i, nullptr);
			if (!rend)
				continue;

			GameObject* obj = rend->GetGameObject(); // This should hopefully be the model part (Head, Body, etc...)
			std::cout << "ModelPart 0x" << std::hex << obj << ": {" << std::endl;

			Il2CppWrapArray* comps = obj->GetAllComponents();
			std::cout << "\tCompNum: " << (int)comps->max_len << std::endl;
			for (size_t k = 0; k < comps->max_len; k++) {
				Component* comp = comps->GetValue<Component*>(k, nullptr);
				if (!comp)
					continue;

				Il2CppWrapClass* klass = comp->GetClass();

				std::cout << "\tComponent#" << (int)k << ": {" << std::endl;
				std::cout << "\t\tNamespace: '" << (klass->namespaze == nullptr ? "NULL" : klass->namespaze) << "'" << std::endl;
				std::cout << "\t\tName: '" << klass->name << "'" << std::endl;
				std::cout << "\t} - " << klass->name << std::endl;
			}

			std::cout << "};" << std::endl;
			

			/*Bounds bb = getBounds(rend->GetGameObject());

			//std::cout << "Rend#" << std::dec << (int)i << ": 0x" << std::hex << rend << " (Enabled: " << (rend->IsEnabled() ? "True" : "False") << ", Visible: " << (rend->IsVisible() ? "True" : "False") << ")" << std::endl;
			std::cout << "Rend#" << std::dec << (int)i << ": 0x" << std::hex << rend << " Center -> " << bb.m_Center << std::endl;
			std::cout << "Rend#" << std::dec << (int)i << ": 0x" << std::hex << rend << " Extents -> " << bb.m_Extents << std::endl;*/
		}
	}

	Spam = false;
}
void DebugFeature::UpdateWithPlr(FT_UpdateData plr, bool isLocal) {
	if (isLocal || !Spam)
		return;

	CharacterModel* model = plr.hub->GetModel();
	if (!model) { // Prob a spectator 
		if (FeatureManager::debugMode)
			std::cout << "Can't find model" << std::endl;
		return;
	}

	Il2CppWrapArray* renders = model->GetRenderers();

	if (renders) {
		std::cout << "Array len: " << (int)renders->max_len << std::endl;
		for (size_t i = 0; i < renders->max_len; i++) {
			Renderer* rend = renders->GetValue<Renderer*>(i, nullptr);
			if (!rend)
				continue;

			GameObject* go = rend->GetGameObject(); // If renderer exists the gameobject must too
			HitboxIdentity* hitbox = go->GetComponent<HitboxIdentity>(HitboxIdentity::GetClass());
			if (!hitbox) {
				std::cout << "Renderer does not have a hitbox!" << std::endl;
				continue;
			}

			std::cout << "Hitbox type: ";
			switch (hitbox->GetType())
			{
				case HitboxType_Body:
					std::cout << "Body";
					break;
				case HitboxType_Limb:
					std::cout << "Limb";
					break;
				case HitboxType_Head:
					std::cout << "Head";
					break;
				default:
					std::cout << "Unknown";
					break;
			}

			std::cout << " of renderer#" << std::dec << (int)i << std::endl;
		}
	}

	Spam = false;
}

void DebugFeature::OnConnect() {
	myHub = ReferenceHub::GetLocalHub();
}
void DebugFeature::OnDisconnect() {
	myHub = nullptr;
}

#endif // !PRODUCTION