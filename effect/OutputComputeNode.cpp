#include "OutputComputeNode.h"

namespace pixelpart {
std::string OutputComputeNode::typeName = "compute_node_output";

OutputComputeNode::OutputComputeNode() : ComputeNodeBase(typeName,
	"compute_category_output",
	{ "compute_slot_value" },
	{ },
	{
		Signature{ { VariantValue::typeBool }, { } },
		Signature{ { VariantValue::typeInt }, { } },
		Signature{ { VariantValue::typeFloat }, { } },
		Signature{ { VariantValue::typeFloat2 }, { } },
		Signature{ { VariantValue::typeFloat3 }, { } },
		Signature{ { VariantValue::typeFloat4 }, { } },
	},
	{ VariantValue() },
	{ }) {

}

std::vector<VariantValue> OutputComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0] };
}
}
