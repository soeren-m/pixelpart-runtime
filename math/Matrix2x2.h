#pragma once

#include "Vector2.h"
#include "../json/json.hpp"

namespace pixelpart {
namespace math {
template <typename T>
struct Matrix3x3;
template <typename T>
struct Matrix4x4;

template <typename T>
struct Matrix2x2 {
	Vector2<T> columns[2];

	constexpr Matrix2x2() = default;

	constexpr Matrix2x2(const Vector2<T>& v1, const Vector2<T>& v2) :
		columns{ v1, v2 } {

	}
	template <typename U1, typename U2>
	constexpr Matrix2x2(const Vector2<U1>& v1, const Vector2<U2>& v2) :
		columns{ Vector2<T>(v1), Vector2<T>(v2) } {

	}

	constexpr explicit Matrix2x2(T s) :
		columns{ Vector2<T>(s, 0), Vector2<T>(0, s) } {

	}

	constexpr Matrix2x2(const Matrix2x2<T>& m) = default;
	template <typename U>
	constexpr explicit Matrix2x2(const Matrix2x2<U>& m) :
		columns{ Vector2<T>(m[0]), Vector2<T>(m[1]) } {

	}
	constexpr explicit Matrix2x2(const Matrix3x3<T>& m) :
		columns{ Vector2<T>(m[0]), Vector2<T>(m[1]) } {

	}
	constexpr explicit Matrix2x2(const Matrix4x4<T>& m) :
		columns{ Vector2<T>(m[0]), Vector2<T>(m[1]) } {

	}

	template <typename U>
	Matrix2x2<T>& operator=(const Matrix2x2<U>& m) {
		columns[0] = m.columns[0];
		columns[1] = m.columns[1];

		return *this;
	}

	Vector2<T>& operator[](std::size_t index) {
		return columns[index];
	}
	const Vector2<T>& operator[](std::size_t index) const {
		return columns[index];
	}

	template <typename U>
	Matrix2x2<T>& operator+=(const Matrix2x2<U>& m) {
		columns[0] += m.columns[0];
		columns[1] += m.columns[1];

		return *this;
	}
	template <typename U>
	Matrix2x2<T>& operator+=(U s) {
		columns[0] += s;
		columns[1] += s;

		return *this;
	}

	template <typename U>
	Matrix2x2<T>& operator-=(const Matrix2x2<U>& m) {
		columns[0] -= m.columns[0];
		columns[1] -= m.columns[1];

		return *this;
	}
	template <typename U>
	Matrix2x2<T>& operator-=(U s) {
		columns[0] -= s;
		columns[1] -= s;

		return *this;
	}

	template <typename U>
	Matrix2x2<T>& operator*=(const Matrix2x2<U>& m) {
		return (*this = *this * m);
	}
	template <typename U>
	Matrix2x2<T>& operator*=(U s) {
		columns[0] *= s;
		columns[1] *= s;

		return *this;
	}

	template <typename U>
	Matrix2x2<T>& operator/=(U s) {
		columns[0] /= s;
		columns[1] /= s;

		return *this;
	}
};

template <typename T>
Matrix2x2<T> operator+(const Matrix2x2<T>& m) {
	return m;
}
template <typename T>
Matrix2x2<T> operator-(const Matrix2x2<T>& m) {
	return Matrix2x2<T>(
		-m[0],
		-m[1]);
}

template <typename T>
Matrix2x2<T> operator+(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
	return Matrix2x2<T>(
		m1[0] + m2[0],
		m1[1] + m2[1]);
}
template <typename T>
Matrix2x2<T> operator+(const Matrix2x2<T>& m, T s) {
	return Matrix2x2<T>(
		m[0] + s,
		m[1] + s);
}

template <typename T>
Matrix2x2<T> operator-(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
	return Matrix2x2<T>(
		m1[0] - m2[0],
		m1[1] - m2[1]);
}
template <typename T>
Matrix2x2<T> operator-(const Matrix2x2<T>& m, T s) {
	return Matrix2x2<T>(
		m[0] - s,
		m[1] - s);
}

template <typename T>
Matrix2x2<T> operator*(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
	return Matrix2x2<T>(
		m1[0] * m2[0].x + m1[1] * m2[0].y,
		m1[0] * m2[1].x + m1[1] * m2[1].y);
}
template <typename T>
Vector2<T> operator*(const Matrix2x2<T>& m, const Vector2<T>& v) {
	return Vector2<T>(
		m[0][0] * v.x + m[1][0] * v.y,
		m[0][1] * v.x + m[1][1] * v.y);
}
template <typename T>
Vector2<T> operator*(const Vector2<T>& v, const Matrix2x2<T>& m) {
	return Vector2<T>(
		v.x * m[0][0] + v.y * m[0][1],
		v.x * m[1][0] + v.y * m[1][1]);
}
template <typename T>
Matrix2x2<T> operator*(const Matrix2x2<T>& m, T s) {
	return Matrix2x2<T>(
		m[0] * s,
		m[1] * s);
}

template <typename T>
Matrix2x2<T> operator/(const Matrix2x2<T>& m, T s) {
	return Matrix2x2<T>(
		m[0] / s,
		m[1] / s);
}

template <typename T>
bool operator==(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
	return m1[0] == m2[0] &&
		m1[1] == m2[1];
}
template <typename T>
bool operator!=(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
	return !(m1 == m2);
}

template <typename T>
void to_json(nlohmann::ordered_json& j, const Matrix2x2<T>& m) {
	j = nlohmann::ordered_json::array({
		m[0],
		m[1]
	});
}
template <typename T>
void from_json(const nlohmann::ordered_json& j, Matrix2x2<T>& m) {
	m = Matrix2x2<T>();
	if(!j.is_array()) {
		return;
	}

	if(j.size() > 0) {
		m[0] = j[0].get<Vector2<T>>();
	}
	if(j.size() > 1) {
		m[1] = j[1].get<Vector2<T>>();
	}
}
}
}
