#include "ComparisonComputeNodes.h"
#include <cmath>
#include <limits>

namespace pixelpart {
std::string EqualComputeNode::typeName = "equal";
std::string NotEqualComputeNode::typeName = "notequal";
std::string ApproxEqualComputeNode::typeName = "approxequal";
std::string LessComputeNode::typeName = "less";
std::string LessOrEqualComputeNode::typeName = "lessorequal";
std::string GreaterComputeNode::typeName = "greater";
std::string GreaterOrEqualComputeNode::typeName = "greaterorequal";

EqualComputeNode::EqualComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> EqualComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] == in[1]) };
}

NotEqualComputeNode::NotEqualComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> NotEqualComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] != in[1]) };
}

ApproxEqualComputeNode::ApproxEqualComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ VariantParameter::floatParameter("epsilon", 0.001, 0.0, std::numeric_limits<float>::max()) }) {

}
std::vector<VariantValue> ApproxEqualComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::boolValue(std::abs(in[0].cast<float_t>() - in[1].cast<float_t>()) <= parameterValue(0).valueFloat())
	};
}

LessComputeNode::LessComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> LessComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] < in[1]) };
}

LessOrEqualComputeNode::LessOrEqualComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> LessOrEqualComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] <= in[1]) };
}

GreaterComputeNode::GreaterComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> GreaterComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] > in[1]) };
}

GreaterOrEqualComputeNode::GreaterOrEqualComputeNode() : ComputeNodeBase(typeName,
	"comparison",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeBool } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> GreaterOrEqualComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0] >= in[1]) };
}
}
