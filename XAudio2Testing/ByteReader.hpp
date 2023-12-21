#pragma once

class ByteReader {
public:
	ByteReader(byte* buffer, size_t len) : m_Len(len) {
		m_Buffer = buffer;
	}

	byte ReadByte(bool* oob) {
		if (m_Pos > m_Len) {
			*oob = true;
			return 0;
		}

		*oob = false;
		return *(m_Buffer + m_Pos++);
	}
	byte* ReadBytes(size_t len, bool* oob) {
		if (m_Pos + len > m_Len) {
			*oob = true;
			return nullptr;
		}

		*oob = false;
		byte* b = m_Buffer + m_Pos;
		m_Pos += len;
		return b;
	}

	// Reading pointers from a static file?
	// You got a problem lol
	template<typename T>
	T Read(bool* oob) {
		byte* arr = ReadBytes(sizeof(T), oob);
		if (!*oob)
			return (T)0;

		return *(T*)arr;
	}

	bool SetPosition(size_t pos) {
		if (pos > m_Len)
			return false;

		m_Pos = pos;
		return true;
	}

private:
	byte* m_Buffer = nullptr;
	size_t m_Len = 0;
	size_t m_Pos = 0;
};