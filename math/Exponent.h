#pragma once

#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"
#include <cmath>

namespace pixelpart {
namespace math {
template <typename T>
T pow(T base, T exp) {
	return std::pow(base, exp);
}
template <typename T>
Vector2<T> pow(const Vector2<T>& base, const Vector2<T>& exp) {
	return Vector2<T>(
		std::pow(base.x, exp.x),
		std::pow(base.y, exp.y));
}
template <typename T>
Vector3<T> pow(const Vector3<T>& base, const Vector3<T>& exp) {
	return Vector3<T>(
		std::pow(base.x, exp.x),
		std::pow(base.y, exp.y),
		std::pow(base.z, exp.z));
}
template <typename T>
Vector4<T> pow(const Vector4<T>& base, const Vector4<T>& exp) {
	return Vector4<T>(
		std::pow(base.x, exp.x),
		std::pow(base.y, exp.y),
		std::pow(base.z, exp.z),
		std::pow(base.w, exp.w));
}

template <typename T>
T exp(T v) {
	return std::exp(v);
}
template <typename T>
Vector2<T> exp(const Vector2<T>& v) {
	return Vector2<T>(
		std::exp(v.x),
		std::exp(v.y));
}
template <typename T>
Vector3<T> exp(const Vector3<T>& v) {
	return Vector3<T>(
		std::exp(v.x),
		std::exp(v.y),
		std::exp(v.z));
}
template <typename T>
Vector4<T> exp(const Vector4<T>& v) {
	return Vector4<T>(
		std::exp(v.x),
		std::exp(v.y),
		std::exp(v.z),
		std::exp(v.w));
}

template <typename T>
T exp2(T v) {
	return std::exp2(v);
}
template <typename T>
Vector2<T> exp2(const Vector2<T>& v) {
	return Vector2<T>(
		std::exp2(v.x),
		std::exp2(v.y));
}
template <typename T>
Vector3<T> exp2(const Vector3<T>& v) {
	return Vector3<T>(
		std::exp2(v.x),
		std::exp2(v.y),
		std::exp2(v.z));
}
template <typename T>
Vector4<T> exp2(const Vector4<T>& v) {
	return Vector4<T>(
		std::exp2(v.x),
		std::exp2(v.y),
		std::exp2(v.z),
		std::exp2(v.w));
}

template <typename T>
T log(T v) {
	return std::log(v);
}
template <typename T>
Vector2<T> log(const Vector2<T>& v) {
	return Vector2<T>(
		std::log(v.x),
		std::log(v.y));
}
template <typename T>
Vector3<T> log(const Vector3<T>& v) {
	return Vector3<T>(
		std::log(v.x),
		std::log(v.y),
		std::log(v.z));
}
template <typename T>
Vector4<T> log(const Vector4<T>& v) {
	return Vector4<T>(
		std::log(v.x),
		std::log(v.y),
		std::log(v.z),
		std::log(v.w));
}

template <typename T>
T log2(T v) {
	return std::log2(v);
}
template <typename T>
Vector2<T> log2(const Vector2<T>& v) {
	return Vector2<T>(
		std::log2(v.x),
		std::log2(v.y));
}
template <typename T>
Vector3<T> log2(const Vector3<T>& v) {
	return Vector3<T>(
		std::log2(v.x),
		std::log2(v.y),
		std::log2(v.z));
}
template <typename T>
Vector4<T> log2(const Vector4<T>& v) {
	return Vector4<T>(
		std::log2(v.x),
		std::log2(v.y),
		std::log2(v.z),
		std::log2(v.w));
}

template <typename T>
T sqrt(T v) {
	return std::sqrt(v);
}
template <typename T>
Vector2<T> sqrt(const Vector2<T>& v) {
	return Vector2<T>(
		std::sqrt(v.x),
		std::sqrt(v.y));
}
template <typename T>
Vector3<T> sqrt(const Vector3<T>& v) {
	return Vector3<T>(
		std::sqrt(v.x),
		std::sqrt(v.y),
		std::sqrt(v.z));
}
template <typename T>
Vector4<T> sqrt(const Vector4<T>& v) {
	return Vector4<T>(
		std::sqrt(v.x),
		std::sqrt(v.y),
		std::sqrt(v.z),
		std::sqrt(v.w));
}
}
}
