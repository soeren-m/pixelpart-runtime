#include "VariantValue.h"

namespace pixelpart {
VariantValue VariantValue::boolValue(bool v) {
	VariantValue value(typeBool);
	value.variantData.boolean = v;

	return value;
}
VariantValue VariantValue::intValue(int_t v) {
	VariantValue value(typeInt);
	value.variantData.integer = v;

	return value;
}
VariantValue VariantValue::floatValue(float_t v) {
	VariantValue value(typeFloat);
	value.variantData.number[0] = v;

	return value;
}
VariantValue VariantValue::float2Value(const float2_t& v) {
	VariantValue value(typeFloat2);
	value.variantData.number[0] = v.x;
	value.variantData.number[1] = v.y;

	return value;
}
VariantValue VariantValue::float3Value(const float3_t& v) {
	VariantValue value(typeFloat3);
	value.variantData.number[0] = v.x;
	value.variantData.number[1] = v.y;
	value.variantData.number[2] = v.z;

	return value;
}
VariantValue VariantValue::float4Value(const float4_t& v) {
	VariantValue value(typeFloat4);
	value.variantData.number[0] = v.x;
	value.variantData.number[1] = v.y;
	value.variantData.number[2] = v.z;
	value.variantData.number[3] = v.w;

	return value;
}

VariantValue::VariantValue(Type varType) : variantType(varType) {
	switch(varType) {
		case typeBool:
			variantData.boolean = false;
			break;
		case typeInt:
			variantData.integer = 0;
			break;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			variantData.number[0] = 0.0;
			variantData.number[1] = 0.0;
			variantData.number[2] = 0.0;
			variantData.number[3] = 0.0;
			break;
		default:
			break;
	}
}

VariantValue VariantValue::cast(Type targetType) const {
	switch(targetType) {
		case typeBool:
			return VariantValue::boolValue(cast<bool>());
		case typeInt:
			return VariantValue::intValue(cast<int_t>());
		case typeFloat:
			return VariantValue::floatValue(cast<float_t>());
		case typeFloat2:
			return VariantValue::float2Value(cast<float2_t>());
		case typeFloat3:
			return VariantValue::float3Value(cast<float3_t>());
		case typeFloat4:
			return VariantValue::float4Value(cast<float4_t>());
		default:
			return VariantValue();
	}
}

VariantValue::Type VariantValue::type() const {
	return variantType;
}

bool VariantValue::get(BoolTag t) const {
	return variantData.boolean;
}
int_t VariantValue::get(IntTag t) const {
	return variantData.integer;
}
float_t VariantValue::get(FloatTag t) const {
	return variantData.number[0];
}
float2_t VariantValue::get(Float2Tag t) const {
	return float2_t(variantData.number[0], variantData.number[1]);
}
float3_t VariantValue::get(Float3Tag t) const {
	return float3_t(variantData.number[0], variantData.number[1], variantData.number[2]);
}
float4_t VariantValue::get(Float4Tag t) const {
	return float4_t(variantData.number[0], variantData.number[1], variantData.number[2], variantData.number[3]);
}

bool VariantValue::cast(BoolTag t) const {
	switch(variantType) {
		case typeBool:
			return variantData.boolean;
		case typeInt:
			return variantData.integer != 0;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return variantData.number[0] != 0.0;
		default:
			return false;
	}
}
int_t VariantValue::cast(IntTag t) const {
	switch(variantType) {
		case typeBool:
			return variantData.boolean ? 1 : 0;
		case typeInt:
			return variantData.integer;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return static_cast<int_t>(variantData.number[0]);
		default:
			return 0;
	}
}
float_t VariantValue::cast(FloatTag t) const {
	switch(variantType) {
		case typeBool:
			return variantData.boolean ? 1.0 : 0.0;
		case typeInt:
			return static_cast<float_t>(variantData.integer);
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return variantData.number[0];
		default:
			return 0.0;
	}
}
float2_t VariantValue::cast(Float2Tag t) const {
	switch(variantType) {
		case typeBool:
			return float2_t(variantData.boolean ? 1.0 : 0.0);
		case typeInt:
			return float2_t(static_cast<float_t>(variantData.integer));
		case typeFloat:
			return float2_t(variantData.number[0]);
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return float2_t(variantData.number[0], variantData.number[1]);
		default:
			return float2_t(0.0);
	}
}
float3_t VariantValue::cast(Float3Tag t) const {
	switch(variantType) {
		case typeBool:
			return float3_t(variantData.boolean ? 1.0 : 0.0);
		case typeInt:
			return float3_t(static_cast<float_t>(variantData.integer));
		case typeFloat:
		case typeFloat2:
			return float3_t(variantData.number[0]);
		case typeFloat3:
		case typeFloat4:
			return float3_t(variantData.number[0], variantData.number[1], variantData.number[2]);
		default:
			return float3_t(0.0);
	}
}
float4_t VariantValue::cast(Float4Tag t) const {
	switch(variantType) {
		case typeBool:
			return float4_t(variantData.boolean ? 1.0 : 0.0);
		case typeInt:
			return float4_t(static_cast<float_t>(variantData.integer));
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
			return float4_t(variantData.number[0]);
		case typeFloat4:
			return float4_t(variantData.number[0], variantData.number[1], variantData.number[2], variantData.number[3]);
		default:
			return float4_t(0.0);
	}
}

VariantValue operator+(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() == VariantValue::typeNull || v2.type() == VariantValue::typeNull) {
		return VariantValue();
	}

	switch(v1.type()) {
		case VariantValue::typeInt:
			return VariantValue::intValue(v1.cast<int_t>() + v2.cast<int_t>());
		case VariantValue::typeFloat:
			return VariantValue::floatValue(v1.cast<float_t>() + v2.cast<float_t>());
		case VariantValue::typeFloat2:
			return VariantValue::float2Value(v1.cast<float2_t>() + v2.cast<float2_t>());
		case VariantValue::typeFloat3:
			return VariantValue::float3Value(v1.cast<float3_t>() + v2.cast<float3_t>());
		case VariantValue::typeFloat4:
			return VariantValue::float4Value(v1.cast<float4_t>() + v2.cast<float4_t>());
		default:
			return VariantValue();
	}
}
VariantValue operator-(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() == VariantValue::typeNull || v2.type() == VariantValue::typeNull) {
		return VariantValue();
	}

	switch(v1.type()) {
		case VariantValue::typeInt:
			return VariantValue::intValue(v1.cast<int_t>() - v2.cast<int_t>());
		case VariantValue::typeFloat:
			return VariantValue::floatValue(v1.cast<float_t>() - v2.cast<float_t>());
		case VariantValue::typeFloat2:
			return VariantValue::float2Value(v1.cast<float2_t>() - v2.cast<float2_t>());
		case VariantValue::typeFloat3:
			return VariantValue::float3Value(v1.cast<float3_t>() - v2.cast<float3_t>());
		case VariantValue::typeFloat4:
			return VariantValue::float4Value(v1.cast<float4_t>() - v2.cast<float4_t>());
		default:
			return VariantValue();
	}
}
VariantValue operator*(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() == VariantValue::typeNull || v2.type() == VariantValue::typeNull) {
		return VariantValue();
	}

	switch(v1.type()) {
		case VariantValue::typeInt:
			return VariantValue::intValue(v1.cast<int_t>() * v2.cast<int_t>());
		case VariantValue::typeFloat:
			return VariantValue::floatValue(v1.cast<float_t>() * v2.cast<float_t>());
		case VariantValue::typeFloat2:
			return VariantValue::float2Value(v1.cast<float2_t>() * v2.cast<float2_t>());
		case VariantValue::typeFloat3:
			return VariantValue::float3Value(v1.cast<float3_t>() * v2.cast<float3_t>());
		case VariantValue::typeFloat4:
			return VariantValue::float4Value(v1.cast<float4_t>() * v2.cast<float4_t>());
		default:
			return VariantValue();
	}
}
VariantValue operator/(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() == VariantValue::typeNull || v2.type() == VariantValue::typeNull) {
		return VariantValue();
	}

	switch(v1.type()) {
		case VariantValue::typeInt:
			return VariantValue::intValue(v1.cast<int_t>() / v2.cast<int_t>());
		case VariantValue::typeFloat:
			return VariantValue::floatValue(v1.cast<float_t>() / v2.cast<float_t>());
		case VariantValue::typeFloat2:
			return VariantValue::float2Value(v1.cast<float2_t>() / v2.cast<float2_t>());
		case VariantValue::typeFloat3:
			return VariantValue::float3Value(v1.cast<float3_t>() / v2.cast<float3_t>());
		case VariantValue::typeFloat4:
			return VariantValue::float4Value(v1.cast<float4_t>() / v2.cast<float4_t>());
		default:
			return VariantValue();
	}
}

bool operator==(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() != v2.type()) {
		return false;
	}

	switch(v1.type()) {
		case VariantValue::typeBool:
			return v1.get<bool>() == v2.get<bool>();
		case VariantValue::typeInt:
			return v1.get<int_t>() == v2.get<int_t>();
		case VariantValue::typeFloat:
			return v1.get<float_t>() == v2.get<float_t>();
		case VariantValue::typeFloat2:
			return v1.get<float2_t>() == v2.get<float2_t>();
		case VariantValue::typeFloat3:
			return v1.get<float3_t>() == v2.get<float3_t>();
		case VariantValue::typeFloat4:
			return v1.get<float4_t>() == v2.get<float4_t>();
		default:
			return true;
	}
}
bool operator!=(const VariantValue& v1, const VariantValue& v2) {
	return !operator==(v1, v2);
}
bool operator<(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() != v2.type()) {
		return v1.type() < v2.type();
	}

	switch(v1.type()) {
		case VariantValue::typeBool:
		case VariantValue::typeInt:
			return v1.cast<int_t>() < v2.cast<int_t>();
		case VariantValue::typeFloat:
		case VariantValue::typeFloat2:
		case VariantValue::typeFloat3:
		case VariantValue::typeFloat4:
			return v1.cast<float_t>() < v2.cast<float_t>();
		default:
			return true;
	}
}
bool operator>(const VariantValue& v1, const VariantValue& v2) {
	return operator<(v2, v1);
}
bool operator<=(const VariantValue& v1, const VariantValue& v2) {
	return !operator>(v1, v2);
}
bool operator>=(const VariantValue& v1, const VariantValue& v2) {
	return !operator<(v1, v2);
}

void to_json(nlohmann::ordered_json& j, const VariantValue& value) {
	j = nlohmann::ordered_json{
		{ "type", value.type() },
		{ "value", nullptr }
	};

	switch(value.type()) {
		case VariantValue::typeBool:
			j["value"] = value.get<bool>();
			break;
		case VariantValue::typeInt:
			j["value"] = value.get<int_t>();
			break;
		case VariantValue::typeFloat:
			j["value"] = value.get<float_t>();
			break;
		case VariantValue::typeFloat2:
			j["value"] = value.get<float2_t>();
			break;
		case VariantValue::typeFloat3:
			j["value"] = value.get<float3_t>();
			break;
		case VariantValue::typeFloat4:
			j["value"] = value.get<float4_t>();
			break;
		default:
			break;
	}
}
void from_json(const nlohmann::ordered_json& j, VariantValue& value) {
	VariantValue::Type type = j.at("type");

	switch(type) {
		case VariantValue::typeBool:
			value = VariantValue::boolValue(j.at("value").get<bool>());
			break;
		case VariantValue::typeInt:
			value = VariantValue::intValue(j.at("value").get<int_t>());
			break;
		case VariantValue::typeFloat:
			value = VariantValue::floatValue(j.at("value").get<float_t>());
			break;
		case VariantValue::typeFloat2:
			value = VariantValue::float2Value(j.at("value").get<float2_t>());
			break;
		case VariantValue::typeFloat3:
			value = VariantValue::float3Value(j.at("value").get<float3_t>());
			break;
		case VariantValue::typeFloat4:
			value = VariantValue::float4Value(j.at("value").get<float4_t>());
			break;
		default:
			value = VariantValue();
			break;
	}
}
}
