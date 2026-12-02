#include "VariantValue.h"

namespace pixelpart {
VariantValue VariantValue::Bool(bool v) {
	VariantValue value;
	value.dataType = typeBool;
	value.data.boolean = v;

	return value;
}
VariantValue VariantValue::Int(int_t v) {
	VariantValue value;
	value.dataType = typeInt;
	value.data.integer = v;

	return value;
}
VariantValue VariantValue::Float(float_t v) {
	VariantValue value;
	value.dataType = typeFloat;
	value.data.number[0] = v;

	return value;
}
VariantValue VariantValue::Float2(const float2_t& v) {
	VariantValue value;
	value.dataType = typeFloat2;
	value.data.number[0] = v.x;
	value.data.number[1] = v.y;

	return value;
}
VariantValue VariantValue::Float3(const float3_t& v) {
	VariantValue value;
	value.dataType = typeFloat3;
	value.data.number[0] = v.x;
	value.data.number[1] = v.y;
	value.data.number[2] = v.z;

	return value;
}
VariantValue VariantValue::Float4(const float4_t& v) {
	VariantValue value;
	value.dataType = typeFloat4;
	value.data.number[0] = v.x;
	value.data.number[1] = v.y;
	value.data.number[2] = v.z;
	value.data.number[3] = v.w;

	return value;
}

VariantValue::VariantValue(Type varType) : dataType(varType) {
	switch(varType) {
		case typeBool:
			data.boolean = false;
			break;
		case typeInt:
			data.integer = 0;
			break;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			data.number[0] = 0.0;
			data.number[1] = 0.0;
			data.number[2] = 0.0;
			data.number[3] = 0.0;
			break;
		default:
			break;
	}
}

VariantValue::Type VariantValue::type() const {
	return dataType;
}

bool VariantValue::valueBool() const {
	return data.boolean;
}
int_t VariantValue::valueInt() const {
	return data.integer;
}
float_t VariantValue::valueFloat() const {
	return data.number[0];
}
float2_t VariantValue::valueFloat2() const {
	return float2_t(data.number[0], data.number[1]);
}
float3_t VariantValue::valueFloat3() const {
	return float3_t(data.number[0], data.number[1], data.number[2]);
}
float4_t VariantValue::valueFloat4() const {
	return float4_t(data.number[0], data.number[1], data.number[2], data.number[3]);
}

bool VariantValue::toBool() const {
	switch(dataType) {
		case typeBool:
			return data.boolean;
		case typeInt:
			return data.integer != 0;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return data.number[0] != 0.0;
		default:
			return false;
	}
}
int_t VariantValue::toInt() const {
	switch(dataType) {
		case typeBool:
			return data.boolean ? 1 : 0;
		case typeInt:
			return data.integer;
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return static_cast<int_t>(data.number[0]);
		default:
			return 0;
	}
}
float_t VariantValue::toFloat() const {
	switch(dataType) {
		case typeBool:
			return data.boolean ? 1.0 : 0.0;
		case typeInt:
			return static_cast<float_t>(data.integer);
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return data.number[0];
		default:
			return 0.0;
	}
}
float2_t VariantValue::toFloat2() const {
	switch(dataType) {
		case typeBool:
			return float2_t(data.boolean ? 1.0 : 0.0);
		case typeInt:
			return float2_t(static_cast<float_t>(data.integer));
		case typeFloat:
			return float2_t(data.number[0]);
		case typeFloat2:
		case typeFloat3:
		case typeFloat4:
			return float2_t(data.number[0], data.number[1]);
		default:
			return float2_t(0.0);
	}
}
float3_t VariantValue::toFloat3() const {
	switch(dataType) {
		case typeBool:
			return float3_t(data.boolean ? 1.0 : 0.0);
		case typeInt:
			return float3_t(static_cast<float_t>(data.integer));
		case typeFloat:
		case typeFloat2:
			return float3_t(data.number[0]);
		case typeFloat3:
		case typeFloat4:
			return float3_t(data.number[0], data.number[1], data.number[2]);
		default:
			return float3_t(0.0);
	}
}
float4_t VariantValue::toFloat4() const {
	switch(dataType) {
		case typeBool:
			return float4_t(data.boolean ? 1.0 : 0.0);
		case typeInt:
			return float4_t(static_cast<float_t>(data.integer));
		case typeFloat:
		case typeFloat2:
		case typeFloat3:
			return float4_t(data.number[0]);
		case typeFloat4:
			return float4_t(data.number[0], data.number[1], data.number[2], data.number[3]);
		default:
			return float4_t(0.0);
	}
}

VariantValue VariantValue::cast(Type targetType) const {
	switch(targetType) {
		case typeBool:
			return VariantValue::Bool(toBool());
		case typeInt:
			return VariantValue::Int(toInt());
		case typeFloat:
			return VariantValue::Float(toFloat());
		case typeFloat2:
			return VariantValue::Float2(toFloat2());
		case typeFloat3:
			return VariantValue::Float3(toFloat3());
		case typeFloat4:
			return VariantValue::Float4(toFloat4());
		default:
			return VariantValue();
	}
}

bool VariantValue::value(BoolTag t) const {
	return toBool();
}
int_t VariantValue::value(IntTag t) const {
	return toInt();
}
float_t VariantValue::value(FloatTag t) const {
	return toFloat();
}
float2_t VariantValue::value(Float2Tag t) const {
	return toFloat2();
}
float3_t VariantValue::value(Float3Tag t) const {
	return toFloat3();
}
float4_t VariantValue::value(Float4Tag t) const {
	return toFloat4();
}

VariantValue operator+(const VariantValue& v1, const VariantValue& v2) {
	if(v1.type() == VariantValue::typeNull || v2.type() == VariantValue::typeNull) {
		return VariantValue();
	}

	switch(v1.type()) {
		case VariantValue::typeInt:
			return VariantValue::Int(v1.toInt() + v2.toInt());
		case VariantValue::typeFloat:
			return VariantValue::Float(v1.toFloat() + v2.toFloat());
		case VariantValue::typeFloat2:
			return VariantValue::Float2(v1.toFloat2() + v2.toFloat2());
		case VariantValue::typeFloat3:
			return VariantValue::Float3(v1.toFloat3() + v2.toFloat3());
		case VariantValue::typeFloat4:
			return VariantValue::Float4(v1.toFloat4() + v2.toFloat4());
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
			return VariantValue::Int(v1.toInt() - v2.toInt());
		case VariantValue::typeFloat:
			return VariantValue::Float(v1.toFloat() - v2.toFloat());
		case VariantValue::typeFloat2:
			return VariantValue::Float2(v1.toFloat2() - v2.toFloat2());
		case VariantValue::typeFloat3:
			return VariantValue::Float3(v1.toFloat3() - v2.toFloat3());
		case VariantValue::typeFloat4:
			return VariantValue::Float4(v1.toFloat4() - v2.toFloat4());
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
			return VariantValue::Int(v1.toInt() * v2.toInt());
		case VariantValue::typeFloat:
			return VariantValue::Float(v1.toFloat() * v2.toFloat());
		case VariantValue::typeFloat2:
			return VariantValue::Float2(v1.toFloat2() * v2.toFloat2());
		case VariantValue::typeFloat3:
			return VariantValue::Float3(v1.toFloat3() * v2.toFloat3());
		case VariantValue::typeFloat4:
			return VariantValue::Float4(v1.toFloat4() * v2.toFloat4());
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
			return VariantValue::Int(v1.toInt() / v2.toInt());
		case VariantValue::typeFloat:
			return VariantValue::Float(v1.toFloat() / v2.toFloat());
		case VariantValue::typeFloat2:
			return VariantValue::Float2(v1.toFloat2() / v2.toFloat2());
		case VariantValue::typeFloat3:
			return VariantValue::Float3(v1.toFloat3() / v2.toFloat3());
		case VariantValue::typeFloat4:
			return VariantValue::Float4(v1.toFloat4() / v2.toFloat4());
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
			return v1.valueBool() == v2.valueBool();
		case VariantValue::typeInt:
			return v1.valueInt() == v2.valueInt();
		case VariantValue::typeFloat:
			return v1.valueFloat() == v2.valueFloat();
		case VariantValue::typeFloat2:
			return v1.valueFloat2() == v2.valueFloat2();
		case VariantValue::typeFloat3:
			return v1.valueFloat3() == v2.valueFloat3();
		case VariantValue::typeFloat4:
			return v1.valueFloat4() == v2.valueFloat4();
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
			return v1.toInt() < v2.toInt();
		case VariantValue::typeFloat:
		case VariantValue::typeFloat2:
		case VariantValue::typeFloat3:
		case VariantValue::typeFloat4:
			return v1.toFloat() < v2.toFloat();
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
			j["value"] = value.valueBool();
			break;
		case VariantValue::typeInt:
			j["value"] = value.valueInt();
			break;
		case VariantValue::typeFloat:
			j["value"] = value.valueFloat();
			break;
		case VariantValue::typeFloat2:
			j["value"] = value.valueFloat2();
			break;
		case VariantValue::typeFloat3:
			j["value"] = value.valueFloat3();
			break;
		case VariantValue::typeFloat4:
			j["value"] = value.valueFloat4();
			break;
		default:
			break;
	}
}
void from_json(const nlohmann::ordered_json& j, VariantValue& value) {
	VariantValue::Type type = j.at("type");

	switch(type) {
		case VariantValue::typeBool:
			value = VariantValue::Bool(j.at("value").get<bool>());
			break;
		case VariantValue::typeInt:
			value = VariantValue::Int(j.at("value").get<int_t>());
			break;
		case VariantValue::typeFloat:
			value = VariantValue::Float(j.at("value").get<float_t>());
			break;
		case VariantValue::typeFloat2:
			value = VariantValue::Float2(j.at("value").get<float2_t>());
			break;
		case VariantValue::typeFloat3:
			value = VariantValue::Float3(j.at("value").get<float3_t>());
			break;
		case VariantValue::typeFloat4:
			value = VariantValue::Float4(j.at("value").get<float4_t>());
			break;
		default:
			value = VariantValue();
			break;
	}
}
}
