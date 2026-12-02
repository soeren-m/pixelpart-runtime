#pragma once

#include <cstdint>

namespace pixelpart {
enum class VertexAttributeUsage : std::uint32_t {
	index,
	position2d,
	position3d,
	normal,
	textureCoord,
	color,
	life,
	id,
	velocity2d,
	velocity3d,
	matrix4x4ColumnMajor,
	matrix4x3ColumnMajor,
	matrix4x4RowMajor,
	matrix4x3RowMajor
};
}
