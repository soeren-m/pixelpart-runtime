#pragma once

#include "../json/json.hpp"
#include <cstdint>

namespace pixelpart {
enum class AlignmentMode : std::uint32_t {
	none = 0,
	viewDirection = 1,
	viewPosition = 2,
	motion = 3,
	emissionDirection = 4,
	emissionPlane = 5,
	emitterOrientation = 6
};

NLOHMANN_JSON_SERIALIZE_ENUM(AlignmentMode, {
	{ AlignmentMode::none, "none" },
	{ AlignmentMode::viewDirection, "view_direction" },
	{ AlignmentMode::viewPosition, "view_position" },
	{ AlignmentMode::motion, "motion" },
	{ AlignmentMode::emissionDirection, "emission_direction" },
	{ AlignmentMode::emissionPlane, "emission_plane" },
	{ AlignmentMode::emitterOrientation, "emitter_orientation" }
})
}
