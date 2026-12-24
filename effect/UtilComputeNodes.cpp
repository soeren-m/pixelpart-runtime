#include "UtilComputeNodes.h"

namespace pixelpart {
std::string CurveComputeNode::typeName = "curve";
std::string Split2ComputeNode::typeName = "split2";
std::string Split3ComputeNode::typeName = "split3";
std::string Split4ComputeNode::typeName = "split4";
std::string Merge2ComputeNode::typeName = "merge2";
std::string Merge3ComputeNode::typeName = "merge3";
std::string Merge4ComputeNode::typeName = "merge4";

CurveComputeNode::CurveComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "value" },
	{ "result" },
	{ Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } } },
	{ VariantValue::floatValue(0.0) },
	{ VariantParameter::curveParameter("curve", Curve<float_t>(0.5, CurveInterpolation::linear)) }) {

}
std::vector<VariantValue> CurveComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::floatValue(parameterValue(0).valueCurve().at(in[0].cast<float_t>())) };
}

Split2ComputeNode::Split2ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "vector" },
	{ "x", "y" },
	{ Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat, VariantValue::typeFloat } } },
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> Split2ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::floatValue(in[0].cast<float2_t>().x),
		VariantValue::floatValue(in[0].cast<float2_t>().y)
	};
}

Split3ComputeNode::Split3ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "vector" },
	{ "x", "y", "z" },
	{ Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat } } },
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> Split3ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::floatValue(in[0].cast<float3_t>().x),
		VariantValue::floatValue(in[0].cast<float3_t>().y),
		VariantValue::floatValue(in[0].cast<float3_t>().z)
	};
}

Split4ComputeNode::Split4ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "vector" },
	{ "x", "y", "z", "w" },
	{ Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat } } },
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> Split4ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::floatValue(in[0].cast<float4_t>().x),
		VariantValue::floatValue(in[0].cast<float4_t>().y),
		VariantValue::floatValue(in[0].cast<float4_t>().z),
		VariantValue::floatValue(in[0].cast<float4_t>().w)
	};
}

Merge2ComputeNode::Merge2ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "x", "y" },
	{ "vector" },
	{ Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat2 } } },
	{ VariantValue::floatValue(0.0), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> Merge2ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float2Value(float2_t(in[0].cast<float_t>(), in[1].cast<float_t>()))
	};
}

Merge3ComputeNode::Merge3ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "x", "y", "z" },
	{ "vector" },
	{ Signature{ { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat3 } } },
	{ VariantValue::floatValue(0.0), VariantValue::floatValue(0.0), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> Merge3ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float3Value(float3_t(in[0].cast<float_t>(), in[1].cast<float_t>(), in[2].cast<float_t>()))
	};
}

Merge4ComputeNode::Merge4ComputeNode() : ComputeNodeBase(typeName,
	"util",
	{ "x", "y", "z", "w" },
	{ "vector" },
	{ Signature{ { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue::floatValue(0.0), VariantValue::floatValue(0.0), VariantValue::floatValue(0.0), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> Merge4ComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(float4_t(in[0].cast<float_t>(), in[1].cast<float_t>(), in[2].cast<float_t>(), in[3].cast<float_t>()))
	};
}
}
