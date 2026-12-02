#pragma once

#include "../json/json.hpp"
#include <cstdint>

namespace pixelpart {
class Id {
public:
	Id() = default;
	Id(std::uint32_t id);

	explicit operator std::uint32_t() const;
	explicit operator bool() const;

	Id operator++(int);
	Id operator--(int);

	std::uint32_t value() const;
	bool valid() const;

	friend bool operator==(const Id& lhs, const Id& rhs);
	friend bool operator!=(const Id& lhs, const Id& rhs);
	friend bool operator<(const Id& lhs, const Id& rhs);
	friend bool operator>(const Id& lhs, const Id& rhs);
	friend bool operator<=(const Id& lhs, const Id& rhs);
	friend bool operator>=(const Id& lhs, const Id& rhs);

private:
	static constexpr std::uint32_t invalidValue = 0xFFFFFFFF;

	std::uint32_t idValue = invalidValue;
};

void to_json(nlohmann::ordered_json& j, const Id& id);
void from_json(const nlohmann::ordered_json& j, Id& id);
}

template <>
struct std::hash<pixelpart::Id> {
	std::size_t operator()(const pixelpart::Id& id) const {
		return std::hash<std::uint32_t>()(id.value());
	}
};
