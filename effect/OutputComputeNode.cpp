#include "OutputComputeNode.h"

namespace pixelpart {
std::string OutputComputeNode::typeName = "output";

OutputComputeNode::OutputComputeNode() : ComputeNodeBase(typeName,
	"output",
	{ "value" },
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
