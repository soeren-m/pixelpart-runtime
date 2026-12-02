#pragma once

#include "ParticleModifier.h"

namespace pixelpart {
class ColorModifier : public ParticleModifier {
public:
	ColorModifier() = default;

	virtual void apply(ParticleCollection::WritePtr particles, std::uint32_t particleCount,
		const Effect* effect, Id particleEmitterId, Id particleTypeId, EffectRuntimeContext runtimeContext) const override;

	virtual void reset(const Effect* effect, EffectRuntimeContext runtimeContext) override;
};
}
