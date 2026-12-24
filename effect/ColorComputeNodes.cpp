#include "ColorComputeNodes.h"
#include "../math/Common.h"
#include "../math/Geometry.h"
#include "../math/Interpolation.h"

namespace pixelpart {
std::string BlendComputeNode::typeName = "blend";
std::string ColorRampComputeNode::typeName = "colorramp";
std::string BrightnessComputeNode::typeName = "brightness";
std::string ExposureComputeNode::typeName = "exposure";
std::string ContrastComputeNode::typeName = "contrast";
std::string SaturationComputeNode::typeName = "saturation";
std::string PosterizeComputeNode::typeName = "posterize";

BlendComputeNode::BlendComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "a", "b" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat4 }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue() },
	{
		VariantParameter::enumParameter("mode", 0, std::vector<std::string>{
			"blend_multiply",
			"blend_add",
			"blend_subtract",
			"blend_difference",
			"blend_screen",
			"blend_overlay",
			"blend_lighten",
			"blend_darken",
			"blend_coloronly"})
	}) {

}
std::vector<VariantValue> BlendComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	VariantValue result = VariantValue::float4Value(float4_t(1.0));
	switch(parameterValue(0).valueEnum()) {
		case 0:
			result = VariantValue::float4Value(in[0].cast<float4_t>() * in[1].cast<float4_t>());
			break;
		case 1:
			result = VariantValue::float4Value(float4_t(
				math::clamp(in[0].cast<float3_t>() + in[1].cast<float3_t>(), float3_t(0.0), float3_t(1.0)),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 2:
			result = VariantValue::float4Value(float4_t(
				math::clamp(in[0].cast<float3_t>() - in[1].cast<float3_t>(), float3_t(0.0), float3_t(1.0)),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 3:
			result = VariantValue::float4Value(float4_t(
				math::abs(in[0].cast<float3_t>() - in[1].cast<float3_t>()),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 4:
			result = VariantValue::float4Value(float4_t(
				float3_t(1.0) - (float3_t(1.0) - in[0].cast<float3_t>()) * (float3_t(1.0) - in[1].cast<float3_t>()),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 5:
			result = VariantValue::float4Value(float4_t(
				(in[0].cast<float4_t>().x < 0.5) ? (2.0 * in[0].cast<float4_t>().x * in[1].cast<float4_t>().x) : (1.0 - 2.0 * (1.0 - in[0].cast<float4_t>().x) * (1.0 - in[1].cast<float4_t>().x)),
				(in[0].cast<float4_t>().y < 0.5) ? (2.0 * in[0].cast<float4_t>().y * in[1].cast<float4_t>().y) : (1.0 - 2.0 * (1.0 - in[0].cast<float4_t>().y) * (1.0 - in[1].cast<float4_t>().y)),
				(in[0].cast<float4_t>().z < 0.5) ? (2.0 * in[0].cast<float4_t>().z * in[1].cast<float4_t>().z) : (1.0 - 2.0 * (1.0 - in[0].cast<float4_t>().z) * (1.0 - in[1].cast<float4_t>().z)),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 6:
			result = VariantValue::float4Value(float4_t(
				math::max(in[0].cast<float3_t>(), in[1].cast<float3_t>()),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 7:
			result = VariantValue::float4Value(float4_t(
				math::min(in[0].cast<float3_t>(), in[1].cast<float3_t>()),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
		case 8:
			result = VariantValue::float4Value(float4_t(
				in[1].cast<float3_t>(),
				in[0].cast<float4_t>().w * in[1].cast<float4_t>().w));
			break;
	}

	return std::vector<VariantValue>{ result };
}

ColorRampComputeNode::ColorRampComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "value" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue::floatValue(0.0) },
	{ VariantParameter::gradientParameter("gradient", Curve<float4_t>(float4_t(0.5), CurveInterpolation::linear)) }) {

}
std::vector<VariantValue> ColorRampComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(parameterValue(0).valueGradient4().at(in[0].cast<float_t>()))
	};
}

BrightnessComputeNode::BrightnessComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "color", "brightness" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> BrightnessComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(float4_t(
			in[0].cast<float3_t>() + float3_t(in[1].cast<float_t>()),
			in[0].cast<float4_t>().w))
	};
}

ExposureComputeNode::ExposureComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "color", "exposure" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> ExposureComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(float4_t(
			in[0].cast<float3_t>() * float3_t(1.0 + in[1].cast<float_t>()),
			in[0].cast<float4_t>().w))
	};
}

ContrastComputeNode::ContrastComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "color", "contrast" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> ContrastComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(float4_t(
			float3_t(0.5) + (in[0].cast<float3_t>() - float3_t(0.5)) * (1.0 + in[1].cast<float_t>()),
			in[0].cast<float4_t>().w))
	};
}

SaturationComputeNode::SaturationComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "color", "saturation" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeFloat }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue::floatValue(0.0) },
	{ }) {

}
std::vector<VariantValue> SaturationComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(float4_t(
			math::linearInterpolation(
				float3_t(math::dot(in[0].cast<float3_t>(), float3_t(0.2126, 0.7152, 0.0722))),
				in[0].cast<float3_t>(),
				0.0, 1.0, 1.0 + in[1].cast<float_t>()),
			in[0].cast<float4_t>().w))
	};
}

PosterizeComputeNode::PosterizeComputeNode() : ComputeNodeBase(typeName,
	"color",
	{ "color", "number" },
	{ "color" },
	{ Signature{ { VariantValue::typeFloat4, VariantValue::typeInt }, { VariantValue::typeFloat4 } } },
	{ VariantValue(), VariantValue::intValue(256) },
	{ }) {

}
std::vector<VariantValue> PosterizeComputeNode::evaluate(const std::vector<VariantValue>& in) const {
	return std::vector<VariantValue>{
		VariantValue::float4Value(math::round(in[0].cast<float4_t>() * in[1].cast<float_t>()) / in[1].cast<float_t>())
	};
}
}
