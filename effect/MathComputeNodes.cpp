#include "MathComputeNodes.h"
#include "../math/Common.h"
#include "../math/Exponent.h"
#include "../math/Trigonometry.h"
#include "../math/Geometry.h"
#include "../math/Interpolation.h"

namespace pixelpart {
std::string AddComputeNode::typeName = "add";
std::string SubtractComputeNode::typeName = "subtract";
std::string MultiplyComputeNode::typeName = "multiply";
std::string DivideComputeNode::typeName = "divide";
std::string ModComputeNode::typeName = "mod";
std::string PowComputeNode::typeName = "pow";
std::string ExpComputeNode::typeName = "exp";
std::string LogComputeNode::typeName = "log";
std::string SignComputeNode::typeName = "sign";
std::string AbsComputeNode::typeName = "abs";
std::string MinComputeNode::typeName = "min";
std::string MaxComputeNode::typeName = "max";
std::string ClampComputeNode::typeName = "clamp";
std::string LerpComputeNode::typeName = "lerp";
std::string FloorComputeNode::typeName = "floor";
std::string CeilComputeNode::typeName = "ceil";
std::string RoundComputeNode::typeName = "round";
std::string SqrtComputeNode::typeName = "sqrt";
std::string SinComputeNode::typeName = "sin";
std::string CosComputeNode::typeName = "cos";
std::string AsinComputeNode::typeName = "asin";
std::string AcosComputeNode::typeName = "acos";
std::string DotComputeNode::typeName = "dot";
std::string CrossComputeNode::typeName = "cross";
std::string NormalizeComputeNode::typeName = "normalize";
std::string VectorLengthComputeNode::typeName = "vectorlength";
std::string StepComputeNode::typeName = "step";
std::string SmoothstepComputeNode::typeName = "smoothstep";

AddComputeNode::AddComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue::intValue(0), VariantValue::intValue(0) },
	{ }) {

}
std::vector<VariantValue> AddComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0] + in[1] };
}

SubtractComputeNode::SubtractComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue::intValue(0), VariantValue::intValue(0) },
	{ }) {

}
std::vector<VariantValue> SubtractComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0] - in[1] };
}

MultiplyComputeNode::MultiplyComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue::intValue(1), VariantValue::intValue(1) },
	{ }) {

}
std::vector<VariantValue> MultiplyComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0] * in[1] };
}

DivideComputeNode::DivideComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue::intValue(1), VariantValue::intValue(1) },
	{ }) {

}
std::vector<VariantValue> DivideComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ in[0] / in[1] };
}

ModComputeNode::ModComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue::intValue(1) },
	{ }) {

}
std::vector<VariantValue> ModComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(in[0].get<int_t>() % in[1].cast<int_t>());
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::mod(in[0].get<float_t>(), in[1].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::mod(in[0].get<float2_t>(), in[1].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::mod(in[0].get<float3_t>(), in[1].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::mod(in[0].get<float4_t>(), in[1].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

PowComputeNode::PowComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue::floatValue(1.0) },
	{ }) {

}
std::vector<VariantValue> PowComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::pow(in[0].get<int_t>(), in[1].cast<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::pow(in[0].get<float_t>(), in[1].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::pow(in[0].get<float2_t>(), in[1].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::pow(in[0].get<float3_t>(), in[1].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::pow(in[0].get<float4_t>(), in[1].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

ExpComputeNode::ExpComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> ExpComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::exp(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::exp(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::exp(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::exp(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

LogComputeNode::LogComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> LogComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::log(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::log(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::log(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::log(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

SignComputeNode::SignComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> SignComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::sign(in[0].get<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::sign(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::sign(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::sign(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::sign(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

AbsComputeNode::AbsComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> AbsComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::abs(in[0].get<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::abs(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::abs(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::abs(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::abs(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

MinComputeNode::MinComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> MinComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::min(in[0].get<int_t>(), in[1].cast<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::min(in[0].get<float_t>(), in[1].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::min(in[0].get<float2_t>(), in[1].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::min(in[0].get<float3_t>(), in[1].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::min(in[0].get<float4_t>(), in[1].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

MaxComputeNode::MaxComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> MaxComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::max(in[0].get<int_t>(), in[1].cast<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::max(in[0].get<float_t>(), in[1].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::max(in[0].get<float2_t>(), in[1].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::max(in[0].get<float3_t>(), in[1].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::max(in[0].get<float4_t>(), in[1].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

ClampComputeNode::ClampComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value", "min", "max" },
	{ "result" },
	{
		Signature{ { VariantValue::typeInt, VariantValue::typeInt, VariantValue::typeInt }, { VariantValue::typeInt } },
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue::floatValue(0.0), VariantValue::floatValue(1.0) },
	{ }) {

}
std::vector<VariantValue> ClampComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeInt:
			result = VariantValue::intValue(math::clamp(in[0].get<int_t>(), in[1].cast<int_t>(), in[2].cast<int_t>()));
			break;
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::clamp(in[0].get<float_t>(), in[1].cast<float_t>(), in[2].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::clamp(in[0].get<float2_t>(), in[1].cast<float2_t>(), in[2].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::clamp(in[0].get<float3_t>(), in[1].cast<float3_t>(), in[2].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::clamp(in[0].get<float4_t>(), in[1].cast<float4_t>(), in[2].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

LerpComputeNode::LerpComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b", "factor" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2, VariantValue::typeFloat }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3, VariantValue::typeFloat }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4, VariantValue::typeFloat }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue(), VariantValue::floatValue(0.5) },
	{ }) {

}
std::vector<VariantValue> LerpComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::linearInterpolation(in[0].get<float_t>(), in[1].cast<float_t>(), in[2].cast<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::linearInterpolation(in[0].get<float2_t>(), in[1].cast<float2_t>(), in[2].cast<float_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::linearInterpolation(in[0].get<float3_t>(), in[1].cast<float3_t>(), in[2].cast<float_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::linearInterpolation(in[0].get<float4_t>(), in[1].cast<float4_t>(), in[2].cast<float_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

FloorComputeNode::FloorComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> FloorComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::floor(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::floor(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::floor(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::floor(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

CeilComputeNode::CeilComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> CeilComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::ceil(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::ceil(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::ceil(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::ceil(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

RoundComputeNode::RoundComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> RoundComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::round(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::round(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::round(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::round(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

SqrtComputeNode::SqrtComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> SqrtComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::sqrt(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::sqrt(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::sqrt(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::sqrt(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

SinComputeNode::SinComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> SinComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::sin(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::sin(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::sin(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::sin(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

CosComputeNode::CosComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> CosComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::cos(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::cos(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::cos(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::cos(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

AsinComputeNode::AsinComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> AsinComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::asin(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::asin(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::asin(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::asin(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

AcosComputeNode::AcosComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> AcosComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::acos(in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::acos(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::acos(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::acos(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

DotComputeNode::DotComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> DotComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat2:
			result = VariantValue::floatValue(math::dot(in[0].get<float2_t>(), in[1].cast<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::floatValue(math::dot(in[0].get<float3_t>(), in[1].cast<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::floatValue(math::dot(in[0].get<float4_t>(), in[1].cast<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

CrossComputeNode::CrossComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "a", "b" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } }
	},
	{ VariantValue(), VariantValue() },
	{ }) {

}
std::vector<VariantValue> CrossComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{ VariantValue::float3Value(math::cross(in[0].cast<float3_t>(), in[1].cast<float3_t>())) };
}

NormalizeComputeNode::NormalizeComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "vector" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> NormalizeComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::normalize(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::normalize(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::normalize(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

VectorLengthComputeNode::VectorLengthComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "vector" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat2 }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat3 }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat4 }, { VariantValue::typeFloat } }
	},
	{ VariantValue() },
	{ }) {

}
std::vector<VariantValue> VectorLengthComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat2:
			result = VariantValue::floatValue(math::length(in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::floatValue(math::length(in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::floatValue(math::length(in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

StepComputeNode::StepComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value", "edge" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> StepComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::stepInterpolation(0.0, 1.0, in[1].cast<float_t>(), in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::stepInterpolation(float2_t(0.0), float2_t(1.0), in[1].cast<float2_t>(), in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::stepInterpolation(float3_t(0.0), float3_t(1.0), in[1].cast<float3_t>(), in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::stepInterpolation(float4_t(0.0), float4_t(1.0), in[1].cast<float4_t>(), in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}

SmoothstepComputeNode::SmoothstepComputeNode() : ComputeNodeBase(typeName,
	"math",
	{ "value", "edge1", "edge2" },
	{ "result" },
	{
		Signature{ { VariantValue::typeFloat, VariantValue::typeFloat, VariantValue::typeFloat }, { VariantValue::typeFloat } },
		Signature{ { VariantValue::typeFloat2, VariantValue::typeFloat2, VariantValue::typeFloat2 }, { VariantValue::typeFloat2 } },
		Signature{ { VariantValue::typeFloat3, VariantValue::typeFloat3, VariantValue::typeFloat3 }, { VariantValue::typeFloat3 } },
		Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } }
	},
	{ VariantValue(), VariantValue::floatValue(0.0), VariantValue::floatValue(1.0) },
	{ }) {

}
std::vector<VariantValue> SmoothstepComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result;
	switch(in[0].type()) {
		case VariantValue::typeFloat:
			result = VariantValue::floatValue(math::smoothstepInterpolation(0.0, 1.0, in[1].cast<float_t>(), in[2].cast<float_t>(), in[0].get<float_t>()));
			break;
		case VariantValue::typeFloat2:
			result = VariantValue::float2Value(math::smoothstepInterpolation(float2_t(0.0), float2_t(1.0), in[1].cast<float2_t>(), in[2].cast<float2_t>(), in[0].get<float2_t>()));
			break;
		case VariantValue::typeFloat3:
			result = VariantValue::float3Value(math::smoothstepInterpolation(float3_t(0.0), float3_t(1.0), in[1].cast<float3_t>(), in[2].cast<float3_t>(), in[0].get<float3_t>()));
			break;
		case VariantValue::typeFloat4:
			result = VariantValue::float4Value(math::smoothstepInterpolation(float4_t(0.0), float4_t(1.0), in[1].cast<float4_t>(), in[2].cast<float4_t>(), in[0].get<float4_t>()));
			break;
		default:
			break;
	}

	return std::vector<VariantValue>{ result };
}
}
