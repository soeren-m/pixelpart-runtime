#pragma once

#include "Vector3.h"
#include "../json/json.hpp"

namespace pixelpart {
namespace math {
template <typename T>
struct Matrix2x2;
template <typename T>
struct Matrix4x4;

template <typename T>
struct Matrix3x3 {
	Vector3<T> columns[3];

	constexpr Matrix3x3() = default;

	constexpr Matrix3x3(const Vector3<T>& v1, const Vector3<T>& v2, const Vector3<T>& v3) :
		columns{ v1, v2, v3 } {

	}
	template <typename U1, typename U2, typename U3>
	constexpr Matrix3x3(const Vector3<U1>& v1, const Vector3<U2>& v2, const Vector3<U3>& v3) :
		columns{ Vector3<T>(v1), Vector3<T>(v2), Vector3<T>(v3) } {

	}

	constexpr explicit Matrix3x3(T s) :
		columns{ Vector3<T>(s, 0, 0), Vector3<T>(0, s, 0), Vector3<T>(0, 0, s) } {

	}

	constexpr Matrix3x3(const Matrix3x3<T>& m) = default;
	template <typename U>
	constexpr explicit Matrix3x3(const Matrix3x3<U>& m) :
		columns{ Vector3<T>(m[0]), Vector3<T>(m[1]), Vector3<T>(m[2]) } {

	}
	constexpr explicit Matrix3x3(const Matrix2x2<T>& m) :
		columns{ Vector3<T>(m[0], 0), Vector3<T>(m[1], 0), Vector3<T>(0, 0, 1) } {

	}
	constexpr explicit Matrix3x3(const Matrix4x4<T>& m) :
		columns{ Vector3<T>(m[0]), Vector3<T>(m[1]), Vector3<T>(m[2]) } {

	}

	template <typename U>
	Matrix3x3<T>& operator=(const Matrix3x3<U>& m) {
		columns[0] = m.columns[0];
		columns[1] = m.columns[1];
		columns[2] = m.columns[2];

		return *this;
	}

	Vector3<T>& operator[](std::size_t index) {
		return columns[index];
	}
	const Vector3<T>& operator[](std::size_t index) const {
		return columns[index];
	}

	template <typename U>
	Matrix3x3<T>& operator+=(const Matrix3x3<U>& m) {
		columns[0] += m.columns[0];
		columns[1] += m.columns[1];
		columns[2] += m.columns[2];

		return *this;
	}
	template <typename U>
	Matrix3x3<T>& operator+=(U s) {
		columns[0] += s;
		columns[1] += s;
		columns[2] += s;

		return *this;
	}

	template <typename U>
	Matrix3x3<T>& operator-=(const Matrix3x3<U>& m) {
		columns[0] -= m.columns[0];
		columns[1] -= m.columns[1];
		columns[2] -= m.columns[2];

		return *this;
	}
	template <typename U>
	Matrix3x3<T>& operator-=(U s) {
		columns[0] -= s;
		columns[1] -= s;
		columns[2] -= s;

		return *this;
	}

	template <typename U>
	Matrix3x3<T>& operator*=(const Matrix3x3<U>& m) {
		return (*this = *this * m);
	}
	template <typename U>
	Matrix3x3<T>& operator*=(U s) {
		columns[0] *= s;
		columns[1] *= s;
		columns[2] *= s;

		return *this;
	}

	template <typename U>
	Matrix3x3<T>& operator/=(U s) {
		columns[0] /= s;
		columns[1] /= s;
		columns[2] /= s;

		return *this;
	}
};

template <typename T>
Matrix3x3<T> operator+(const Matrix3x3<T>& m) {
	return m;
}
template <typename T>
Matrix3x3<T> operator-(const Matrix3x3<T>& m) {
	return Matrix3x3<T>(
		-m[0],
		-m[1],
		-m[2]);
}

template <typename T>
Matrix3x3<T> operator+(const Matrix3x3<T>& m1, const Matrix3x3<T>& m2) {
	return Matrix3x3<T>(
		m1[0] + m2[0],
		m1[1] + m2[1],
		m1[2] + m2[2]);
}
template <typename T>
Matrix3x3<T> operator+(const Matrix3x3<T>& m, T s) {
	return Matrix3x3<T>(
		m[0] + s,
		m[1] + s,
		m[2] + s);
}

template <typename T>
Matrix3x3<T> operator-(const Matrix3x3<T>& m1, const Matrix3x3<T>& m2) {
	return Matrix3x3<T>(
		m1[0] - m2[0],
		m1[1] - m2[1],
		m1[2] - m2[2]);
}
template <typename T>
Matrix3x3<T> operator-(const Matrix3x3<T>& m, T s) {
	return Matrix3x3<T>(
		m[0] - s,
		m[1] - s,
		m[2] - s);
}

template <typename T>
Matrix3x3<T> operator*(const Matrix3x3<T>& m1, const Matrix3x3<T>& m2) {
	return Matrix3x3<T>(
		m1[0] * m2[0].x + m1[1] * m2[0].y + m1[2] * m2[0].z,
		m1[0] * m2[1].x + m1[1] * m2[1].y + m1[2] * m2[1].z,
		m1[0] * m2[2].x + m1[1] * m2[2].y + m1[2] * m2[2].z);
}
template <typename T>
Vector3<T> operator*(const Matrix3x3<T>& m, const Vector3<T>& v) {
	return Vector3<T>(
		m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
		m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
		m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
}
template <typename T>
Vector3<T> operator*(const Vector3<T>& v, const Matrix3x3<T>& m) {
	return Vector3<T>(
		v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2],
		v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2],
		v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2]);
}
template <typename T>
Matrix3x3<T> operator*(const Matrix3x3<T>& m, T s) {
	return Matrix3x3<T>(
		m[0] * s,
		m[1] * s,
		m[2] * s);
}

template <typename T>
Matrix3x3<T> operator/(const Matrix3x3<T>& m, T s) {
	return Matrix3x3<T>(
		m[0] / s,
		m[1] / s,
		m[2] / s);
}

template <typename T>
bool operator==(const Matrix3x3<T>& m1, const Matrix3x3<T>& m2) {
	return m1[0] == m2[0] &&
		m1[1] == m2[1] &&
		m1[2] == m2[2];
}
template <typename T>
bool operator!=(const Matrix3x3<T>& m1, const Matrix3x3<T>& m2) {
	return !(m1 == m2);
}

template <typename T>
void to_json(nlohmann::ordered_json& j, const Matrix3x3<T>& m) {
	j = nlohmann::ordered_json::array({
		m[0],
		m[1],
		m[2]
	});
}
template <typename T>
void from_json(const nlohmann::ordered_json& j, Matrix3x3<T>& m) {
	m = Matrix3x3<T>();
	if(!j.is_array()) {
		return;
	}

	if(j.size() > 0) {
		m[0] = j[0].get<Vector3<T>>();
	}
	if(j.size() > 1) {
		m[1] = j[1].get<Vector3<T>>();
	}
	if(j.size() > 2) {
		m[2] = j[2].get<Vector3<T>>();
	}
}
}
}
