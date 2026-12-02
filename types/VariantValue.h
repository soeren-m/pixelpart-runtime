#pragma once

#include "Types.h"
#include "../json/json.hpp"

namespace pixelpart {
struct BoolTag { };
struct IntTag { };
struct FloatTag { };
struct Float2Tag { };
struct Float3Tag { };
struct Float4Tag { };

template <typename T>
struct VariantTag;
template <>
struct VariantTag<bool> { typedef BoolTag Type; };
template <>
struct VariantTag<int_t> { typedef IntTag Type; };
template <>
struct VariantTag<float_t> { typedef FloatTag Type; };
template <>
struct VariantTag<float2_t> { typedef Float2Tag Type; };
template <>
struct VariantTag<float3_t> { typedef Float3Tag Type; };
template <>
struct VariantTag<float4_t> { typedef Float4Tag Type; };

class VariantValue {
public:
	enum Type : std::int32_t {
		typeNull = -1,
		typeBool,
		typeInt,
		typeFloat,
		typeFloat2,
		typeFloat3,
		typeFloat4
	};

	static VariantValue boolValue(bool v);
	static VariantValue intValue(int_t v);
	static VariantValue floatValue(float_t v);
	static VariantValue float2Value(const float2_t& v);
	static VariantValue float3Value(const float3_t& v);
	static VariantValue float4Value(const float4_t& v);

	VariantValue() = default;
	VariantValue(Type varType);

	template <typename T>
	T get() const {
		typedef typename VariantTag<T>::Type TagType;

		return get(TagType());
	}

	template <typename T>
	T cast() const {
		typedef typename VariantTag<T>::Type TagType;

		return cast(TagType());
	}

	VariantValue cast(Type targetType) const;

	Type type() const;

private:
	bool get(BoolTag t) const;
	int_t get(IntTag t) const;
	float_t get(FloatTag t) const;
	float2_t get(Float2Tag t) const;
	float3_t get(Float3Tag t) const;
	float4_t get(Float4Tag t) const;

	bool cast(BoolTag t) const;
	int_t cast(IntTag t) const;
	float_t cast(FloatTag t) const;
	float2_t cast(Float2Tag t) const;
	float3_t cast(Float3Tag t) const;
	float4_t cast(Float4Tag t) const;

	Type variantType = typeNull;

	union {
		bool boolean;
		int_t integer;
		float_t number[4];
	} variantData;
};

VariantValue operator+(const VariantValue& v1, const VariantValue& v2);
VariantValue operator-(const VariantValue& v1, const VariantValue& v2);
VariantValue operator*(const VariantValue& v1, const VariantValue& v2);
VariantValue operator/(const VariantValue& v1, const VariantValue& v2);

bool operator==(const VariantValue& v1, const VariantValue& v2);
bool operator!=(const VariantValue& v1, const VariantValue& v2);
bool operator<(const VariantValue& v1, const VariantValue& v2);
bool operator>(const VariantValue& v1, const VariantValue& v2);
bool operator<=(const VariantValue& v1, const VariantValue& v2);
bool operator>=(const VariantValue& v1, const VariantValue& v2);

NLOHMANN_JSON_SERIALIZE_ENUM(VariantValue::Type, {
	{ VariantValue::Type::typeNull, nullptr },
	{ VariantValue::Type::typeBool, "bool" },
	{ VariantValue::Type::typeInt, "int" },
	{ VariantValue::Type::typeFloat, "float" },
	{ VariantValue::Type::typeFloat2, "float2" },
	{ VariantValue::Type::typeFloat3, "float3" },
	{ VariantValue::Type::typeFloat4, "float4" }
})

void to_json(nlohmann::ordered_json& j, const VariantValue& value);
void from_json(const nlohmann::ordered_json& j, VariantValue& value);
}
