#pragma once

#include "HashCombine.h"
#include "../types/Types.h"
#include "../types/Id.h"

namespace pixelpart {
struct ParticleEmissionPair {
	ParticleEmissionPair() = default;
	ParticleEmissionPair(Id emitter, Id type);

	Id emitterId;
	Id typeId;
};

bool operator==(const ParticleEmissionPair& lhs, const ParticleEmissionPair& rhs);
}

template <>
struct std::hash<pixelpart::ParticleEmissionPair> {
	std::size_t operator()(const pixelpart::ParticleEmissionPair& pair) const {
		std::size_t seed = 0;
		pixelpart::combineHash(seed, pair.emitterId);
		pixelpart::combineHash(seed, pair.typeId);

		return seed;
	}
};
