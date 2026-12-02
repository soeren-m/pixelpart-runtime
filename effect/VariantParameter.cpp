#include "VariantParameter.h"
#include <algorithm>

namespace pixelpart {
VariantParameter::Value VariantParameter::Value::intValue(int_t v) {
	VariantParameter::Value value;
	value.valueType = typeInt;
	value.valueData.integer = v;

	return value;
}
VariantParameter::Value VariantParameter::Value::floatValue(float_t v) {
	VariantParameter::Value value;
	value.valueType = typeFloat;
	value.valueData.numbers[0] = v;

	return value;
}
VariantParameter::Value VariantParameter::Value::float2Value(const float2_t& v) {
	VariantParameter::Value value;
	value.valueType = typeFloat2;
	value.valueData.numbers[0] = v.x;
	value.valueData.numbers[1] = v.y;

	return value;
}
VariantParameter::Value VariantParameter::Value::float3Value(const float3_t& v) {
	VariantParameter::Value value;
	value.valueType = typeFloat3;
	value.valueData.numbers[0] = v.x;
	value.valueData.numbers[1] = v.y;
	value.valueData.numbers[2] = v.z;

	return value;
}
VariantParameter::Value VariantParameter::Value::float4Value(const float4_t& v) {
	VariantParameter::Value value;
	value.valueType = typeFloat4;
	value.valueData.numbers[0] = v.x;
	value.valueData.numbers[1] = v.y;
	value.valueData.numbers[2] = v.z;
	value.valueData.numbers[3] = v.w;

	return value;
}
VariantParameter::Value VariantParameter::Value::boolValue(bool v) {
	VariantParameter::Value value;
	value.valueType = typeBool;
	value.valueData.integer = v ? 1 : 0;

	return value;
}
VariantParameter::Value VariantParameter::Value::enumValue(int_t v) {
	VariantParameter::Value value;
	value.valueType = typeEnum;
	value.valueData.integer = v;

	return value;
}
VariantParameter::Value VariantParameter::Value::colorValue(const float4_t& v) {
	VariantParameter::Value value;
	value.valueType = typeColor;
	value.valueData.numbers[0] = v.x;
	value.valueData.numbers[1] = v.y;
	value.valueData.numbers[2] = v.z;
	value.valueData.numbers[3] = v.w;

	return value;
}
VariantParameter::Value VariantParameter::Value::curveValue(const Curve<float_t>& v) {
	VariantParameter::Value value;
	value.valueType = typeCurve;
	value.valueData.integer = static_cast<int_t>(v.interpolation());

	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(pointIndex < v.pointCount()) {
			const Curve<float_t>::Point& point = v.point(pointIndex);

			value.valueData.numbers[pointIndex * 2 + 0] = point.position;
			value.valueData.numbers[pointIndex * 2 + 1] = point.value;
		}
		else {
			value.valueData.numbers[pointIndex * 2 + 0] = -1.0;
			value.valueData.numbers[pointIndex * 2 + 1] = -1.0;
		}
	}

	return value;
}
VariantParameter::Value VariantParameter::Value::gradientValue(const Curve<float3_t>& v) {
	VariantParameter::Value value;
	value.valueType = typeGradient;
	value.valueData.integer = static_cast<int_t>(v.interpolation());

	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(pointIndex < v.pointCount()) {
			const Curve<float3_t>::Point& point = v.point(pointIndex);

			value.valueData.numbers[pointIndex * 4 + 0] = point.position;
			value.valueData.numbers[pointIndex * 4 + 1] = point.value.x;
			value.valueData.numbers[pointIndex * 4 + 2] = point.value.y;
			value.valueData.numbers[pointIndex * 4 + 3] = point.value.z;
		}
		else {
			value.valueData.numbers[pointIndex * 4 + 0] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 1] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 2] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 3] = -1.0;
		}
	}

	return value;
}
VariantParameter::Value VariantParameter::Value::gradientValue(const Curve<float4_t>& v) {
	VariantParameter::Value value;
	value.valueType = typeGradient;
	value.valueData.integer = static_cast<int_t>(v.interpolation());

	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(pointIndex < v.pointCount()) {
			const Curve<float4_t>::Point& point = v.point(pointIndex);

			value.valueData.numbers[pointIndex * 4 + 0] = point.position;
			value.valueData.numbers[pointIndex * 4 + 1] = point.value.x;
			value.valueData.numbers[pointIndex * 4 + 2] = point.value.y;
			value.valueData.numbers[pointIndex * 4 + 3] = point.value.z;
		}
		else {
			value.valueData.numbers[pointIndex * 4 + 0] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 1] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 2] = -1.0;
			value.valueData.numbers[pointIndex * 4 + 3] = -1.0;
		}
	}

	return value;
}
VariantParameter::Value VariantParameter::Value::imageResourceValue(const std::string& v) {
	VariantParameter::Value value;
	value.valueType = typeResourceImage;
	value.valueData.string = v;

	return value;
}

VariantParameter::Value::Type VariantParameter::Value::type() const {
	return valueType;
}

int_t VariantParameter::Value::valueInt() const {
	return valueData.integer;
}
float_t VariantParameter::Value::valueFloat() const {
	return valueData.numbers[0];
}
float2_t VariantParameter::Value::valueFloat2() const {
	return float2_t(valueData.numbers[0], valueData.numbers[1]);
}
float3_t VariantParameter::Value::valueFloat3() const {
	return float3_t(valueData.numbers[0], valueData.numbers[1], valueData.numbers[2]);
}
float4_t VariantParameter::Value::valueFloat4() const {
	return float4_t(valueData.numbers[0], valueData.numbers[1], valueData.numbers[2], valueData.numbers[3]);
}
bool VariantParameter::Value::valueBool() const {
	return valueData.integer != 0;
}
int_t VariantParameter::Value::valueEnum() const {
	return valueData.integer;
}
float4_t VariantParameter::Value::valueColor() const {
	return float4_t(valueData.numbers[0], valueData.numbers[1], valueData.numbers[2], valueData.numbers[3]);
}
Curve<float_t> VariantParameter::Value::valueCurve() const {
	std::vector<Curve<float_t>::Point> points;
	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(valueData.numbers[pointIndex * 2] < 0.0) {
			break;
		}

		points.push_back(Curve<float_t>::Point{
			valueData.numbers[pointIndex * 2 + 0],
			valueData.numbers[pointIndex * 2 + 1]
		});
	}

	return Curve<float_t>(points, static_cast<CurveInterpolation>(valueData.integer));
}
Curve<float3_t> VariantParameter::Value::valueGradient() const {
	std::vector<Curve<float3_t>::Point> points;
	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(valueData.numbers[pointIndex * 4] < 0.0) {
			break;
		}

		points.push_back(Curve<float3_t>::Point{
			valueData.numbers[pointIndex * 4 + 0],
			float3_t(
				valueData.numbers[pointIndex * 4 + 1],
				valueData.numbers[pointIndex * 4 + 2],
				valueData.numbers[pointIndex * 4 + 3])
		});
	}

	return Curve<float3_t>(points, static_cast<CurveInterpolation>(valueData.integer));
}
Curve<float4_t> VariantParameter::Value::valueGradient4() const {
	std::vector<Curve<float4_t>::Point> points;
	for(std::size_t pointIndex = 0; pointIndex < 64; pointIndex++) {
		if(valueData.numbers[pointIndex * 4] < 0.0) {
			break;
		}

		points.push_back(Curve<float4_t>::Point{
			valueData.numbers[pointIndex * 4 + 0],
			float4_t(
				valueData.numbers[pointIndex * 4 + 1],
				valueData.numbers[pointIndex * 4 + 2],
				valueData.numbers[pointIndex * 4 + 3],
				1.0)
		});
	}

	return Curve<float4_t>(points, static_cast<CurveInterpolation>(valueData.integer));
}
std::string VariantParameter::Value::valueResourceId() const {
	return valueData.string;
}

VariantParameter VariantParameter::intParameter(const std::string& name, int_t def, int_t min, int_t max) {
	return VariantParameter{
		name,
		Value::intValue(def),
		Value::intValue(min),
		Value::intValue(max),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::floatParameter(const std::string& name, float_t def, float_t min, float_t max) {
	return VariantParameter{
		name,
		Value::floatValue(def),
		Value::floatValue(min),
		Value::floatValue(max),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::float2Parameter(const std::string& name, const float2_t& def, const float2_t& min, const float2_t& max) {
	return VariantParameter{
		name,
		Value::float2Value(def),
		Value::float2Value(min),
		Value::float2Value(max),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::float3Parameter(const std::string& name, const float3_t& def, const float3_t& min, const float3_t& max) {
	return VariantParameter{
		name,
		Value::float3Value(def),
		Value::float3Value(min),
		Value::float3Value(max),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::float4Parameter(const std::string& name, const float4_t& def, const float4_t& min, const float4_t& max) {
	return VariantParameter{
		name,
		Value::float4Value(def),
		Value::float4Value(min),
		Value::float4Value(max),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::boolParameter(const std::string& name, bool def) {
	return VariantParameter{
		name,
		Value::boolValue(def),
		Value::boolValue(false),
		Value::boolValue(true),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::enumParameter(const std::string& name, int_t def, const std::vector<std::string>& options) {
	return VariantParameter{
		name,
		Value::enumValue(std::max(def, static_cast<int_t>(0))),
		Value::enumValue(0),
		Value::enumValue(std::max(static_cast<int_t>(options.size()) - 1, static_cast<int_t>(0))),
		options
	};
}
VariantParameter VariantParameter::colorParameter(const std::string& name, const float4_t& def) {
	return VariantParameter{
		name,
		Value::colorValue(def),
		Value::colorValue(float4_t(0.0)),
		Value::colorValue(float4_t(1.0)),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::curveParameter(const std::string& name, const Curve<float_t>& def) {
	return VariantParameter{
		name,
		Value::curveValue(def),
		Value::curveValue(Curve<float_t>()),
		Value::curveValue(Curve<float_t>()),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::gradientParameter(const std::string& name, const Curve<float3_t>& def) {
	return VariantParameter{
		name,
		Value::gradientValue(def),
		Value::gradientValue(Curve<float3_t>()),
		Value::gradientValue(Curve<float3_t>()),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::gradientParameter(const std::string& name, const Curve<float4_t>& def) {
	return VariantParameter{
		name,
		Value::gradientValue(def),
		Value::gradientValue(Curve<float4_t>()),
		Value::gradientValue(Curve<float4_t>()),
		std::vector<std::string>()
	};
}
VariantParameter VariantParameter::imageResourceParameter(const std::string& name) {
	return VariantParameter{
		name,
		Value::imageResourceValue(""),
		Value::imageResourceValue(""),
		Value::imageResourceValue(""),
		std::vector<std::string>()
	};
}

VariantParameter::VariantParameter(const std::string& paramName,
	const Value& paramDefault, const Value& paramMin, const Value& paramMax,
	const std::vector<std::string>& paramValueNames) :
	parameterName(paramName), parameterDefaultValue(paramDefault), parameterMinValue(paramMin), parameterMaxValue(paramMax), parameterValueNames(paramValueNames) {

}

void VariantParameter::name(const std::string& name) {
	parameterName = name;
}
const std::string& VariantParameter::name() const {
	return parameterName;
}

void VariantParameter::def(const Value& value) {
	parameterDefaultValue = value;
}
const VariantParameter::Value& VariantParameter::def() const {
	return parameterDefaultValue;
}

void VariantParameter::min(const Value& value) {
	parameterMinValue = value;
}
const VariantParameter::Value& VariantParameter::min() const {
	return parameterMinValue;
}

void VariantParameter::max(const Value& value) {
	parameterMaxValue = value;
}
const VariantParameter::Value& VariantParameter::max() const {
	return parameterMaxValue;
}

std::vector<std::string>& VariantParameter::options() {
	return parameterValueNames;
}
const std::vector<std::string>& VariantParameter::options() const {
	return parameterValueNames;
}

void to_json(nlohmann::ordered_json& j, const VariantParameter::Value& value) {
	j = nlohmann::ordered_json{
		{ "type", value.type() },
		{ "value", nullptr }
	};

	switch(value.type()) {
		case VariantParameter::Value::typeInt:
		case VariantParameter::Value::typeBool:
		case VariantParameter::Value::typeEnum:
			j["value"] = value.valueInt();
			break;
		case VariantParameter::Value::typeFloat:
			j["value"] = value.valueFloat();
			break;
		case VariantParameter::Value::typeFloat2:
			j["value"] = value.valueFloat2();
			break;
		case VariantParameter::Value::typeFloat3:
			j["value"] = value.valueFloat3();
			break;
		case VariantParameter::Value::typeFloat4:
		case VariantParameter::Value::typeColor:
			j["value"] = value.valueFloat4();
			break;
		case VariantParameter::Value::typeCurve:
			j["value"] = value.valueCurve();
			break;
		case VariantParameter::Value::typeGradient:
			j["value"] = value.valueGradient();
			break;
		case VariantParameter::Value::typeResourceImage:
			j["value"] = value.valueResourceId();
			break;
		default:
			break;
	}
}
void to_json(nlohmann::ordered_json& j, const VariantParameter& parameter) {
	j = nlohmann::ordered_json{
		{ "name", parameter.name() },
		{ "default_value", parameter.def() },
		{ "min_value", parameter.min() },
		{ "max_value", parameter.max() },
		{ "value_names", parameter.options() }
	};
}
void from_json(const nlohmann::ordered_json& j, VariantParameter::Value& value) {
	VariantParameter::Value::Type type = j.at("type");

	switch(type) {
		case VariantParameter::Value::typeInt:
			value = VariantParameter::Value::intValue(j.at("value").get<int_t>());
			break;
		case VariantParameter::Value::typeFloat:
			value = VariantParameter::Value::floatValue(j.at("value").get<float_t>());
			break;
		case VariantParameter::Value::typeFloat2:
			value = VariantParameter::Value::float2Value(j.at("value").get<float2_t>());
			break;
		case VariantParameter::Value::typeFloat3:
			value = VariantParameter::Value::float3Value(j.at("value").get<float3_t>());
			break;
		case VariantParameter::Value::typeFloat4:
			value = VariantParameter::Value::float4Value(j.at("value").get<float4_t>());
			break;
		case VariantParameter::Value::typeBool:
			value = VariantParameter::Value::boolValue(static_cast<bool>(j.at("value").get<int_t>()));
			break;
		case VariantParameter::Value::typeEnum:
			value = VariantParameter::Value::enumValue(j.at("value").get<int_t>());
			break;
		case VariantParameter::Value::typeColor:
			value = VariantParameter::Value::colorValue(j.at("value").get<float4_t>());
			break;
		case VariantParameter::Value::typeCurve:
			value = VariantParameter::Value::curveValue(j.at("value").get<Curve<float_t>>());
			break;
		case VariantParameter::Value::typeGradient:
			value = VariantParameter::Value::gradientValue(j.at("value").get<Curve<float3_t>>());
			break;
		case VariantParameter::Value::typeResourceImage:
			value = VariantParameter::Value::imageResourceValue(j.at("value").get<std::string>());
			break;
		default:
			value = VariantParameter::Value();
			break;
	}
}
void from_json(const nlohmann::ordered_json& j, VariantParameter& parameter) {
	parameter = VariantParameter(
		j.at("name"),
		j.value("default_value", VariantParameter::Value()),
		j.value("min_value", VariantParameter::Value()),
		j.value("max_value", VariantParameter::Value()),
		j.value("value_names", std::vector<std::string>()));
}
}
