#pragma once

#include <cstdint>

namespace pixelpart {
enum class VertexDataType : std::uint32_t {
	typeUInt8,
	typeUInt16,
	typeUInt32,
	typeInt8,
	typeInt16,
	typeInt32,
	typeFloat
};
}
