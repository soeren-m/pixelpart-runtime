#pragma once

#include "../json/json.hpp"
#include <cstdint>

namespace pixelpart {
enum class NodeType : std::uint32_t {
	group,
	particleEmitter,
	forceField,
	collider,
	lightSource
};

NLOHMANN_JSON_SERIALIZE_ENUM(NodeType, {
	{ NodeType::group, "group" },
	{ NodeType::particleEmitter, "particle_emitter" },
	{ NodeType::forceField, "force_field" },
	{ NodeType::collider, "collider" },
	{ NodeType::lightSource, "light_source" }
})
}
