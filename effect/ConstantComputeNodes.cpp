#include "ConstantComputeNodes.h"
#include <limits>

namespace pixelpart {
std::string BooleanConstantComputeNode::typeName = "compute_node_boolean";
std::string IntegerConstantComputeNode::typeName = "compute_node_integer";
std::string NumberConstantComputeNode::typeName = "compute_node_number";
std::string Vector2ConstantComputeNode::typeName = "compute_node_vector2";
std::string Vector3ConstantComputeNode::typeName = "compute_node_vector3";
std::string Vector4ConstantComputeNode::typeName = "compute_node_vector4";
std::string ColorConstantComputeNode::typeName = "compute_node_color";

BooleanConstantComputeNode::BooleanConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeBool } } },
	{ },
	{ VariantParameter::boolParameter("compute_param_value", false) }) {

}
std::vector<VariantValue> BooleanConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(parameterValue(0).valueBool()) };
}

IntegerConstantComputeNode::IntegerConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeInt } } },
	{ },
	{ VariantParameter::intParameter("compute_param_value", 0, std::numeric_limits<int>::lowest(), std::numeric_limits<int>::max()) }) {

}
std::vector<VariantValue> IntegerConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::intValue(parameterValue(0).valueInt()) };
}

NumberConstantComputeNode::NumberConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeFloat } } },
	{ },
	{ VariantParameter::floatParameter("compute_param_value", 0.0, std::numeric_limits<float>::lowest(), std::numeric_limits<float>::max()) }) {

}
std::vector<VariantValue> NumberConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::floatValue(parameterValue(0).valueFloat()) };
}

Vector2ConstantComputeNode::Vector2ConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeFloat2 } } },
	{ },
	{ VariantParameter::float2Parameter("compute_param_value", float2_t(0.0), float2_t(std::numeric_limits<float>::lowest()), float2_t(std::numeric_limits<float>::max())) }) {

}
std::vector<VariantValue> Vector2ConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::float2Value(parameterValue(0).valueFloat2()) };
}

Vector3ConstantComputeNode::Vector3ConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeFloat3 } } },
	{ },
	{ VariantParameter::float3Parameter("compute_param_value", float3_t(0.0), float3_t(std::numeric_limits<float>::lowest()), float3_t(std::numeric_limits<float>::max())) }) {

}
std::vector<VariantValue> Vector3ConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::float3Value(parameterValue(0).valueFloat3()) };
}

Vector4ConstantComputeNode::Vector4ConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeFloat4 } } },
	{ },
	{ VariantParameter::float4Parameter("compute_param_value", float4_t(0.0), float4_t(std::numeric_limits<float>::lowest()), float4_t(std::numeric_limits<float>::max())) }) {

}
std::vector<VariantValue> Vector4ConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::float4Value(parameterValue(0).valueFloat4()) };
}

ColorConstantComputeNode::ColorConstantComputeNode() : ComputeNodeBase(typeName,
	"compute_category_constant",
	{ },
	{ "compute_slot_value" },
	{ Signature{ { }, { VariantValue::typeFloat4 } } },
	{ },
	{ VariantParameter::colorParameter("compute_param_value", float4_t(1.0)) }) {

}
std::vector<VariantValue> ColorConstantComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::float4Value(parameterValue(0).valueFloat4()) };
}
}
