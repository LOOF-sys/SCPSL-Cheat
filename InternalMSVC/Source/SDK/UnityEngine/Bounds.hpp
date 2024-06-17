#pragma once

struct Bounds {
public:
	Vector3 m_Center;
	Vector3 m_Extents;

	static Il2CppWrapClass* GetClass();

	__forceinline Vector3 GetMin() {
		return m_Center - m_Extents;
	}
	__forceinline Vector3 GetMax() {
		return m_Center + m_Extents;
	}

	void SetMinMax(Vector3 min, Vector3 max) {
		m_Extents = (max - min) * 0.5f;
		m_Center = min + m_Extents;
	}

	__forceinline void Encapsulate(Vector3 p) {
		SetMinMax(Vector3::Min(GetMin(), p), Vector3::Max(GetMax(), p));
	}
	void Encapsulate(Bounds bb) {
		Encapsulate(bb.m_Center + bb.m_Extents);
		Encapsulate(bb.m_Center - bb.m_Extents);
	}

	void UEncapsulate(Vector3 p) {
		static Il2CppWrapMethod* enc = nullptr;
		if (!enc) {
			constexpr uint64_t mId = i2cHashStr("Encapsulate");

			auto k = GetClass()->GetMethod(mId, Il2CppWrapMethodSig::CreateAsI64(1));
			if (!k)
				return;

			enc = k;
		}

		typedef void(__fastcall* fEnc)(Bounds*, Vector3);
		enc->GetAs<fEnc>()(this, p);
	}
	void UEncapsulate(Bounds bb) {
		UEncapsulate(bb.m_Center + bb.m_Extents);
		UEncapsulate(bb.m_Center - bb.m_Extents);
	}
};