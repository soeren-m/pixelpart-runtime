#pragma once

#include "../json/json.hpp"
#include <cstddef>

namespace pixelpart {
namespace math {
template <typename T>
struct Vector2;
template <typename T>
struct Vector4;

template <typename T>
struct Vector3 {
	using ValueType = T;

	T x = T(0);
	T y = T(0);
	T z = T(0);

	constexpr Vector3() = default;

	constexpr Vector3(T vx, T vy, T vz) : x(vx), y(vy), z(vz) {

	}
	template <typename U1, typename U2, typename U3>
	constexpr Vector3(U1 vx, U2 vy, U3 vz) :
		x(static_cast<T>(vx)),
		y(static_cast<T>(vy)),
		z(static_cast<T>(vz)) {

	}

	constexpr explicit Vector3(T s) : x(s), y(s), z(s) {

	}

	constexpr Vector3(const Vector3<T>& v) = default;
	template <typename U>
	constexpr explicit Vector3(const Vector3<U>& v) :
		x(static_cast<T>(v.x)),
		y(static_cast<T>(v.y)),
		z(static_cast<T>(v.z)) {

	}
	template <typename U1, typename U2>
	constexpr Vector3(const Vector2<U1>& v, U2 vz) :
		x(static_cast<T>(v.x)),
		y(static_cast<T>(v.y)),
		z(static_cast<T>(vz)) {

	}
	template <typename U>
	constexpr explicit Vector3(const Vector4<U>& v) :
		x(static_cast<T>(v.x)),
		y(static_cast<T>(v.y)),
		z(static_cast<T>(v.z)) {

	}

	Vector3<T>& operator=(const Vector3<T>& v) = default;

	template <typename U>
	Vector3<T>& operator=(const Vector3<U>& v) {
		x = static_cast<T>(v.x);
		y = static_cast<T>(v.y);
		z = static_cast<T>(v.z);

		return *this;
	}

	T& operator[](std::size_t index) {
		switch(index) {
			default:
			case 0:
				return x;
			case 1:
				return y;
			case 2:
				return z;
		}
	}
	const T& operator[](std::size_t index) const {
		switch(index) {
			default:
			case 0:
				return x;
			case 1:
				return y;
			case 2:
				return z;
		}
	}

	template <typename U>
	Vector3<T>& operator+=(const Vector3<U>& v) {
		x += static_cast<T>(v.x);
		y += static_cast<T>(v.y);
		z += static_cast<T>(v.z);

		return *this;
	}
	template <typename U>
	Vector3<T>& operator+=(U s) {
		x += static_cast<T>(s);
		y += static_cast<T>(s);
		z += static_cast<T>(s);

		return *this;
	}

	template <typename U>
	Vector3<T>& operator-=(const Vector3<U>& v) {
		x -= static_cast<T>(v.x);
		y -= static_cast<T>(v.y);
		z -= static_cast<T>(v.z);

		return *this;
	}
	template <typename U>
	Vector3<T>& operator-=(U s) {
		x -= static_cast<T>(s);
		y -= static_cast<T>(s);
		z -= static_cast<T>(s);

		return *this;
	}

	template <typename U>
	Vector3<T>& operator*=(const Vector3<U>& v) {
		x *= static_cast<T>(v.x);
		y *= static_cast<T>(v.y);
		z *= static_cast<T>(v.z);

		return *this;
	}
	template <typename U>
	Vector3<T>& operator*=(U s) {
		x *= static_cast<T>(s);
		y *= static_cast<T>(s);
		z *= static_cast<T>(s);

		return *this;
	}

	template <typename U>
	Vector3<T>& operator/=(const Vector3<U>& v) {
		x /= static_cast<T>(v.x);
		y /= static_cast<T>(v.y);
		z /= static_cast<T>(v.z);

		return *this;
	}
	template <typename U>
	Vector3<T>& operator/=(U s) {
		x /= static_cast<T>(s);
		y /= static_cast<T>(s);
		z /= static_cast<T>(s);

		return *this;
	}
};

template <typename T>
Vector3<T> operator+(const Vector3<T>& v) {
	return v;
}
template <typename T>
Vector3<T> operator-(const Vector3<T>& v) {
	return Vector3<T>(
		-v.x,
		-v.y,
		-v.z);
}

template <typename T>
Vector3<T> operator+(const Vector3<T>& v1, const Vector3<T>& v2) {
	return Vector3<T>(
		v1.x + v2.x,
		v1.y + v2.y,
		v1.z + v2.z);
}
template <typename T>
Vector3<T> operator+(const Vector3<T>& v, T s) {
	return Vector3<T>(
		v.x + s,
		v.y + s,
		v.z + s);
}
template <typename T>
Vector3<T> operator+(T s, const Vector3<T>& v) {
	return Vector3<T>(
		s + v.x,
		s + v.y,
		s + v.z);
}

template <typename T>
Vector3<T> operator-(const Vector3<T>& v1, const Vector3<T>& v2) {
	return Vector3<T>(
		v1.x - v2.x,
		v1.y - v2.y,
		v1.z - v2.z);
}
template <typename T>
Vector3<T> operator-(const Vector3<T>& v, T s) {
	return Vector3<T>(
		v.x - s,
		v.y - s,
		v.z - s);
}
template <typename T>
Vector3<T> operator-(T s, const Vector3<T>& v) {
	return Vector3<T>(
		s - v.x,
		s - v.y,
		s - v.z);
}

template <typename T>
Vector3<T> operator*(const Vector3<T>& v1, const Vector3<T>& v2) {
	return Vector3<T>(
		v1.x * v2.x,
		v1.y * v2.y,
		v1.z * v2.z);
}
template <typename T>
Vector3<T> operator*(const Vector3<T>& v, T s) {
	return Vector3<T>(
		v.x * s,
		v.y * s,
		v.z * s);
}
template <typename T>
Vector3<T> operator*(T s, const Vector3<T>& v) {
	return Vector3<T>(
		s * v.x,
		s * v.y,
		s * v.z);
}

template <typename T>
Vector3<T> operator/(const Vector3<T>& v1, const Vector3<T>& v2) {
	return Vector3<T>(
		v1.x / v2.x,
		v1.y / v2.y,
		v1.z / v2.z);
}
template <typename T>
Vector3<T> operator/(const Vector3<T>& v, T s) {
	return Vector3<T>(
		v.x / s,
		v.y / s,
		v.z / s);
}
template <typename T>
Vector3<T> operator/(T s, const Vector3<T>& v) {
	return Vector3<T>(
		s / v.x,
		s / v.y,
		s / v.z);
}

template <typename T>
bool operator==(const Vector3<T>& v1, const Vector3<T>& v2) {
	return v1.x == v2.x &&
		v1.y == v2.y &&
		v1.z == v2.z;
}
template <typename T>
bool operator!=(const Vector3<T>& v1, const Vector3<T>& v2) {
	return !(v1 == v2);
}

template <typename T>
void to_json(nlohmann::ordered_json& j, const Vector3<T>& v) {
	j = nlohmann::ordered_json{
		{ "x", v.x },
		{ "y", v.y },
		{ "z", v.z }
	};
}
template <typename T>
void from_json(const nlohmann::ordered_json& j, Vector3<T>& v) {
	if(j.is_number()) {
		v.x = j.get<T>();
		v.y = T(0);
		v.z = T(0);
	}
	else {
		v.x = j.value("x", T(0));
		v.y = j.value("y", T(0));
		v.z = j.value("z", T(0));
	}
}
}
}
