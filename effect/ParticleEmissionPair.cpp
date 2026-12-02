#include "ParticleEmissionPair.h"

namespace pixelpart {
ParticleEmissionPair::ParticleEmissionPair(Id emitter, Id type) :
	emitterId(emitter), typeId(type) {

}

bool operator==(const ParticleEmissionPair& lhs, const ParticleEmissionPair& rhs) {
	return lhs.emitterId == rhs.emitterId && lhs.typeId == rhs.typeId;
}
}
