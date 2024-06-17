#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

namespace UnityEngine {
	Il2CppWrapClass* Input::GetClass() {
		if (m_cKlass)
			return m_cKlass;

		Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS("UnityEngine.InputLegacyModule.dll"));
		if (!img)
			return nullptr;

		m_cKlass = img->GetClass(I2CHS("UnityEngine"), I2CHS("Input"));
		return m_cKlass;
	}

	Il2CppWrapMethod* Input::GetKeyIntMethod() {
		static Il2CppWrapMethod* m = nullptr;
		if (!m) {
			auto k = GetClass()->GetMethod(I2CHS("GetKeyInt"), Il2CppWrapMethodSig::CreateAsI64(1));
			if (!k)
				return nullptr;

			m = k;
		}

		return m;
	}
	bool Input::GetKeyInt(uint32_t k) {
		static Il2CppWrapMethod* m = nullptr;
		if (!m)
			if (!(m = GetKeyIntMethod()))
				return false;

		return m->GetAs<bool(__fastcall*)(uint32_t)>()(k);
	}

	Il2CppWrapMethod* Input::GetKeyDownIntMethod() {
		static Il2CppWrapMethod* m = nullptr;
		if (!m) {
			auto k = GetClass()->GetMethod(I2CHS("GetKeyDownInt"), Il2CppWrapMethodSig::CreateAsI64(1));
			if (!k)
				return nullptr;

			m = k;
		}

		return m;
	}
	bool Input::GetKeyDownInt(uint32_t k) {
		static Il2CppWrapMethod* m = nullptr;
		if (!m)
			if (!(m = GetKeyDownIntMethod()))
				return false;

		return m->GetAs<bool(__fastcall*)(uint32_t)>()(k);
	}

	Il2CppWrapMethod* Input::GetkeyUpIntMethod() {
		static Il2CppWrapMethod* m = nullptr;
		if (!m) {
			auto k = GetClass()->GetMethod(I2CHS("GetKeyUpInt"), Il2CppWrapMethodSig::CreateAsI64(1));
			if (!k)
				return nullptr;

			m = k;
		}

		return m;
	}
	bool Input::GetKeyUpInt(uint32_t k) {
		static Il2CppWrapMethod* m = nullptr;
		if (!m)
			if (!(m = GetkeyUpIntMethod()))
				return false;

		return m->GetAs<bool(__fastcall*)(uint32_t)>()(k);
	}
}