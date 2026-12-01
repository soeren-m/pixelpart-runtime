#pragma once

#include "../json/json.hpp"
#include <cstdint>

namespace pixelpart {
enum class AlignmentMode : std::uint32_t {
	none = 0,
	view_direction = 1,
	view_position = 2,
	motion = 3,
	emission_direction = 4,
	emission_plane = 5,
	emitter_orientation = 6
};

NLOHMANN_JSON_SERIALIZE_ENUM(AlignmentMode, {
	{ AlignmentMode::none, "none" },
	{ AlignmentMode::view_direction, "view_direction" },
	{ AlignmentMode::view_position, "view_position" },
	{ AlignmentMode::motion, "motion" },
	{ AlignmentMode::emission_direction, "emission_direction" },
	{ AlignmentMode::emission_plane, "emission_plane" },
	{ AlignmentMode::emitter_orientation, "emitter_orientation" }
})
}
