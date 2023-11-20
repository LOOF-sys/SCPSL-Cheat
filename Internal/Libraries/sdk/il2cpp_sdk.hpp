#pragma once

#include "il2cppwrap/Source.hpp"
Il2CppWrapImage* GetUECoreMdl();

struct Vector3 {
public:
	float x = 0, y = 0, z = 0;

	Vector3() {}
	Vector3(float x, float y) {
		this->x = x;
		this->y = y;
	}
	Vector3(float x, float y, float z) {
		this->x = x;
		this->y = y;
		this->z = z;
	}

	Vector3 operator+(Vector3 b) { return Vector3(x + b.x, y + b.y, z + b.z); }
	Vector3 operator-(Vector3 b) { return Vector3(x - b.x, y - b.y, z - b.z); }
	Vector3 operator-() { return Vector3(-x, -y, -z); }
	Vector3 operator*(float d) { return Vector3(x * d, y * d, z * d); }
	Vector3 operator/(float d) { return Vector3(x / d, y / d, z / d); }

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v) {
		return os << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
	}
	// Needs more functions
};

class GameObject;
class Transform;
class Component : public Il2CppWrapObject {
public:
	GameObject* GetGameObject();
	Transform* GetTransform();

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(i2cHashStr("ToString"), 0);
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(Component*)>()(this);
	}
};

class Transform : public Component {
public:
	Vector3 GetPosition() {
		static Il2CppWrapMethod* get = nullptr;
		if (!get) {
			auto k = GetClass()->GetProperty(i2cHashStr("position"));
			if (!k)
				return {};

			get = (Il2CppWrapMethod*)k->get;
		}

		return get->GetAs<Vector3(__fastcall*)(Transform*)>()(this);
	}

	void SetPosition(Vector3 vec) {
		static Il2CppWrapMethod* set = nullptr;
		if (!set) {
			auto k = GetClass()->GetProperty(i2cHashStr("position"));
			if (!k)
				return;

			set = (Il2CppWrapMethod*)k->set;
		}

		set->GetAs<void(__fastcall*)(Transform*, Vector3)>()(this, vec);
	}

	Transform* GetParent() {
		static Il2CppWrapMethod* get = nullptr;
		if (!get) {
			auto k = GetClass()->GetMethod(i2cHashStr("GetParent"), 0);
			if (!k)
				return nullptr;

			get = k;
		}

		return get->GetAs<Transform* (__fastcall*)(Transform*)>()(this);
	}
};

class GameObject : public Il2CppWrapObject {
public:
	static Il2CppWrapArray* FindObjectsOfType(Il2CppClass* klass, bool inactive = false);
	__forceinline static GameObject* GetFromComponent(Il2CppObject* obj) {
		return ((Component*)obj)->GetGameObject();
	}

	void DontDestroyOnLoad() {
		static Il2CppWrapMethod* ddol = nullptr;
		if (!ddol) {
			auto k = GetClass()->GetMethod(i2cHashStr("DontDestroyOnLoad"), 0);
			if (!k)
				return;

			ddol = k;
		}

		ddol->GetAs<void(__fastcall*)(GameObject*)>()(this);
	}

	Component* GetComponent(Il2CppClass* klass) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod(i2cHashStr("GetComponent"), 1);
			if (!k)
				return nullptr;

			gc = k;
		}

		auto k2 = (Il2CppWrapClass*)klass;
		return gc->GetAs<Component* (__fastcall*)(GameObject*, Il2CppObject*)>()(this, k2->GetTypeObject());
	}
	Il2CppWrapArray* GetComponents(Il2CppClass* klass, bool inactive = false) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod("GetComponentsInternal", 6);
			if (!k)
				return nullptr;

			gc = k;
		}

		auto k2 = (Il2CppWrapClass*)klass;
		typedef Il2CppWrapArray* (__fastcall* fGetComponents)(GameObject*, Il2CppObject*, bool, bool, bool, Il2CppObject*);
		return gc->GetAs<fGetComponents>()(this, k2->GetTypeObject(), false, true, inactive, nullptr);
	}
	Il2CppWrapArray* GetAllComponents(bool inactive = false) {
		static Il2CppWrapClass* k_comp = nullptr;
		if (!k_comp) {
			auto i = (Il2CppWrapImage*)GetClass()->image;
			if (!i)
				return nullptr;

			auto k = i->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("Component"));
			if (!k)
				return nullptr;

			k_comp = k;
		}

		return GetComponents(k_comp, inactive);
	}

	Transform* GetTransform() {
		return GetPropValue<Transform*>(i2cHashStr("transform"));
	}

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(i2cHashStr("ToString"), 0);
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(GameObject*)>()(this);
	}
};

class HashSet : public Il2CppWrapObject {
public:
	template<typename T>
	struct Slot {
		int hashCode;
		int next;
		T value;
	};

	static void ClearCache();

	template<typename T>
	T* GetValues(size_t* cnt) {
		if (!cnt)
			return nullptr;

		void* cached_arr = nullptr;
		if (IsCached(&cached_arr, cnt))
			return (T*)cached_arr;

		Il2CppWrapArray* _arr = GetFieldValue<Il2CppWrapArray*>(i2cHashStr("_slots"));
		int lastIdx = GetFieldValue<int>(i2cHashStr("_lastIndex"));

		std::vector<Slot<T>> slots;
		for (int i = 0; i < lastIdx; i++) {
			Slot<T> slot = _arr->GetValue<Slot<T>>(i, Slot<T>());
			if (slot.hashCode >= 0)
				slots.push_back(slot);
		}

		*cnt = slots.size();
		if (!*cnt)
			return nullptr;

		T* result = new T[*cnt];
		size_t cntr = 0;
		for (Slot<T> slot : slots)
			result[cntr++] = slot.value;

		AddCache(result, *cnt); // This will also overwrite the data in that cache
		return result;
	}

private:
	void AddCache(void* arr, size_t cnt);
	bool IsCached(void** out_arr, size_t* cnt);
};

class NicknameSync : public Component {
public:
	Il2CppWrapString* GetDisplayName() {
		return GetPropValue<Il2CppWrapString*>(I2CHS("DisplayName"));
	}
};

enum ERoleType : int8_t {
	ERoleType_None = -1,
	ERoleType_SCP173,
	ERoleType_ClassD,
	ERoleType_Spectator,
	ERoleType_SCP106,
	ERoleType_NtfSpecialist,
	ERoleType_SCP049,
	ERoleType_Scientist,
	ERoleType_SCP079,
	ERoleType_ChaosConscript,
	ERoleType_SCP096,
	ERoleType_SCP0492,
	ERoleType_NtfSergant,
	ERoleType_NtfCaptain,
	ERoleType_NtfPrivate,
	ERoleType_Tutorial,
	ERoleType_FacilityGuard,
	ERoleType_SCP939,
	ERoleType_CustomRole,
	ERoleType_ChaosRifleman,
	ERoleType_ChaosMaruder,
	ERoleType_ChaosReuressor,
	ERoleType_Overwatch,
	ERoleType_Filmmaker,
	ERoleType_SCP3114
};

enum ETeam : uint8_t {
	ETeam_SCP,
	ETeam_FoundationForces, // MTF
	ETeam_ChaosInsurgency,
	ETeam_Scientists,
	ETeam_ClassD,
	ETeam_Dead, // Spec, Film maker, overwatch
	ETeam_OtherAlive // This includes Tutorials
};

class Color;
class PlayerRoleBase : public Il2CppWrapObject {
public:
	static Il2CppWrapClass* GetClass();

	ERoleType GetRoleType();
	ETeam GetTeam();
	Color GetRoleColor();

	Il2CppWrapString* GetRoleName();
};

class PlayerRoleManager : public Component {
public:
	PlayerRoleBase* GetRole() {
		return GetPropValue<PlayerRoleBase*>(I2CHS("CurrentRole"));
	}
};
void PRSetIl2CppContext(Il2CppContext* Context);

class ReferenceHub : public Component {
public:
	static Il2CppWrapClass* GetClass();

	//TODO: Call this only when joined/rejoined a game
	// as the hashset will be the same and only the values will change
	static HashSet* GetAllHubs();
	static ReferenceHub* GetLocalHub();
	//TODO: Add when methodSigs are added to i2cwrap
	static ReferenceHub* GetHub(GameObject* go) { return nullptr; }

	int GetPlayerID();

	void* GetAuthManager(); // Might be something interesting
	void* GetCCM();
	void* GetFFHandle();
	void* GetHintDisplay();
	void* GetInventory();
	NicknameSync* GetNicknameSync();
	void* GetPlayerInteract();
	void* GetPlayerStats();
	PlayerRoleManager* GetRoleManager();
	void* GetPickupCoord();
	void* GetServerRoles();

	ETeam GetTeam();
	bool IsAlive();

	Il2CppWrapString* ToString();
};
void RFSetIl2CppContext(Il2CppContext* Context);

class NetworkClient : public Il2CppWrapObject {
public:
	static Il2CppWrapClass* GetClass();

	static bool IsActive();
};
void NWSetIl2CppContext(Il2CppContext* Context);

class Camera : public Component {
public:
	static Il2CppWrapClass* GetClass();

	static Camera* GetMain();
	static Camera* GetCurrent();

	float GetFOV();
	void SetFOV(float fov);

	// World to Viewport
	Vector3 W2VP(Vector3 worldPos);
	// World to Screen
	Vector3 W2S(Vector3 worldPos);

	Vector3 GetPosition();
};
void CMSetIl2CppContext(Il2CppContext* Context);

struct Bounds {
public:
	Vector3 m_Center;
	Vector3 m_Extents;
};

struct Vector2
{
	float x = 0;
	float y = 0;

	Vector2() {}
	Vector2(float x, float y) { this->x = x; this->y = y; }
};

class Renderer : public Component {
public:
	static Il2CppWrapClass* GetClass();

	Bounds GetBounds();
	bool IsVisible();

	//TODO: Extend this class with more functions
};
void RDSetIl2CppContext(Il2CppContext* Context);