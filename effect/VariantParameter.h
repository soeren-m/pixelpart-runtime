#pragma once

#include "Curve.h"
#include "../types/Types.h"
#include "../json/json.hpp"
#include <string>
#include <vector>

namespace pixelpart {
class VariantParameter {
public:
	class Value {
	public:
		enum Type : std::uint32_t {
			typeInt,
			typeFloat,
			typeFloat2,
			typeFloat3,
			typeFloat4,
			typeBool,
			typeEnum,
			typeColor,
			typeCurve,
			typeGradient,
			typeResourceImage
		};

		static Value intValue(int_t v);
		static Value floatValue(float_t v);
		static Value float2Value(const float2_t& v);
		static Value float3Value(const float3_t& v);
		static Value float4Value(const float4_t& v);
		static Value boolValue(bool v);
		static Value enumValue(int_t v);
		static Value colorValue(const float4_t& v);
		static Value curveValue(const Curve<float_t>& v);
		static Value gradientValue(const Curve<float3_t>& v);
		static Value gradientValue(const Curve<float4_t>& v);
		static Value imageResourceValue(const std::string& v);

		Value() = default;

		Type type() const;

		int_t valueInt() const;
		float_t valueFloat() const;
		float2_t valueFloat2() const;
		float3_t valueFloat3() const;
		float4_t valueFloat4() const;
		bool valueBool() const;
		int_t valueEnum() const;
		float4_t valueColor() const;
		Curve<float_t> valueCurve() const;
		Curve<float3_t> valueGradient() const;
		Curve<float4_t> valueGradient4() const;
		std::string valueResourceId() const;

	private:
		struct Data {
			int_t integer = 0;
			float_t numbers[256] = { 0.0 };
			std::string string;
		};

		Type valueType = typeInt;
		Data valueData;
	};

	static VariantParameter intParameter(const std::string& name, int_t def, int_t min, int_t max);
	static VariantParameter floatParameter(const std::string& name, float_t def, float_t min, float_t max);
	static VariantParameter float2Parameter(const std::string& name, const float2_t& def, const float2_t& min, const float2_t& max);
	static VariantParameter float3Parameter(const std::string& name, const float3_t& def, const float3_t& min, const float3_t& max);
	static VariantParameter float4Parameter(const std::string& name, const float4_t& def, const float4_t& min, const float4_t& max);
	static VariantParameter boolParameter(const std::string& name, bool def);
	static VariantParameter enumParameter(const std::string& name, int_t def, const std::vector<std::string>& options);
	static VariantParameter colorParameter(const std::string& name, const float4_t& def);
	static VariantParameter curveParameter(const std::string& name, const Curve<float_t>& def);
	static VariantParameter gradientParameter(const std::string& name, const Curve<float3_t>& def);
	static VariantParameter gradientParameter(const std::string& name, const Curve<float4_t>& def);
	static VariantParameter imageResourceParameter(const std::string& name);

	VariantParameter() = default;
	VariantParameter(const std::string& paramName,
		const Value& paramDefault, const Value& paramMin, const Value& paramMax,
		const std::vector<std::string>& paramValueNames);

	void name(const std::string& name);
	const std::string& name() const;

	void def(const Value& value);
	const Value& def() const;

	void min(const Value& value);
	const Value& min() const;

	void max(const Value& value);
	const Value& max() const;

	std::vector<std::string>& options();
	const std::vector<std::string>& options() const;

private:
	std::string parameterName;
	Value parameterDefaultValue;
	Value parameterMinValue;
	Value parameterMaxValue;
	std::vector<std::string> parameterValueNames;
};

NLOHMANN_JSON_SERIALIZE_ENUM(VariantParameter::Value::Type, {
	{ VariantParameter::Value::typeInt, "int" },
	{ VariantParameter::Value::typeFloat, "float" },
	{ VariantParameter::Value::typeFloat2, "float2" },
	{ VariantParameter::Value::typeFloat3, "float3" },
	{ VariantParameter::Value::typeFloat4, "float4" },
	{ VariantParameter::Value::typeBool, "bool" },
	{ VariantParameter::Value::typeEnum, "enum" },
	{ VariantParameter::Value::typeColor, "color" },
	{ VariantParameter::Value::typeCurve, "curve" },
	{ VariantParameter::Value::typeGradient, "gradient" },
	{ VariantParameter::Value::typeResourceImage, "resource_image" }
})

void to_json(nlohmann::ordered_json& j, const VariantParameter::Value& value);
void to_json(nlohmann::ordered_json& j, const VariantParameter& parameter);
void from_json(const nlohmann::ordered_json& j, VariantParameter::Value& value);
void from_json(const nlohmann::ordered_json& j, VariantParameter& parameter);
}
