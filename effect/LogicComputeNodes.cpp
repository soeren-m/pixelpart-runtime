#include "LogicComputeNodes.h"

namespace pixelpart {
std::string NegateComputeNode::typeName = "negate";
std::string AndComputeNode::typeName = "and";
std::string OrComputeNode::typeName = "or";
std::string XorComputeNode::typeName = "xor";
std::string BranchComputeNode::typeName = "branch";

NegateComputeNode::NegateComputeNode() : ComputeNodeBase(typeName,
	"logic",
	{ "value" },
	{ "result" },
	{ Signature{ { VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> NegateComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(!in[0].cast<bool>()) };
}

AndComputeNode::AndComputeNode() : ComputeNodeBase(typeName,
	"logic",
	{ "a", "b" },
	{ "result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> AndComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() && in[1].cast<bool>()) };
}

OrComputeNode::OrComputeNode() : ComputeNodeBase(typeName,
	"logic",
	{ "a", "b" },
	{ "result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> OrComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() || in[1].cast<bool>()) };
}

XorComputeNode::XorComputeNode() : ComputeNodeBase(typeName,
	"logic",
	{ "a", "b" },
	{ "result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> XorComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() != in[1].cast<bool>()) };
}

BranchComputeNode::BranchComputeNode() : ComputeNodeBase(typeName,
	"logic",
	{ "predicate", "true", "false" },
	{ "result" },
	{
		Signature{ { VariantValue::typeBool, VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } },
		Signature{ { VariantValue::typeBool, VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeBool, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeBool, VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeBool, VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeBool, VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> BranchComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0].cast<bool>() ? in[1] : in[2] };
}
}
