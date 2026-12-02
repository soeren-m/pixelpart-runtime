#include "LogicComputeNodes.h"

namespace pixelpart {
std::string NegateComputeNode::typeName = "compute_node_negate";
std::string AndComputeNode::typeName = "compute_node_and";
std::string OrComputeNode::typeName = "compute_node_or";
std::string XorComputeNode::typeName = "compute_node_xor";
std::string BranchComputeNode::typeName = "compute_node_branch";

NegateComputeNode::NegateComputeNode() : ComputeNodeBase(typeName,
	"compute_category_logic",
	{ "compute_slot_value" },
	{ "compute_slot_result" },
	{ Signature{ { VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> NegateComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(!in[0].cast<bool>()) };
}

AndComputeNode::AndComputeNode() : ComputeNodeBase(typeName,
	"compute_category_logic",
	{ "compute_slot_a", "compute_slot_b" },
	{ "compute_slot_result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> AndComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() && in[1].cast<bool>()) };
}

OrComputeNode::OrComputeNode() : ComputeNodeBase(typeName,
	"compute_category_logic",
	{ "compute_slot_a", "compute_slot_b" },
	{ "compute_slot_result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> OrComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() || in[1].cast<bool>()) };
}

XorComputeNode::XorComputeNode() : ComputeNodeBase(typeName,
	"compute_category_logic",
	{ "compute_slot_a", "compute_slot_b" },
	{ "compute_slot_result" },
	{ Signature{ { VariantValue::typeBool, VariantValue::typeBool }, { VariantValue::typeBool } } },
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> XorComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::boolValue(in[0].cast<bool>() != in[1].cast<bool>()) };
}

BranchComputeNode::BranchComputeNode() : ComputeNodeBase(typeName,
	"compute_category_logic",
	{ "compute_slot_predicate", "compute_slot_true", "compute_slot_false" },
	{ "compute_slot_result" },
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
