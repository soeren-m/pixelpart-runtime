#include "Id.h"

namespace pixelpart {
Id::Id(std::uint32_t id) : idValue(id) {

}

Id::operator std::uint32_t() const {
	return idValue;
}
Id::operator bool() const {
	return valid();
}

Id Id::operator++(int) {
	Id tmp = *this;
	if(valid()) {
		idValue++;
	}

	return tmp;
}
Id Id::operator--(int) {
	Id tmp = *this;
	if(valid()) {
		idValue--;
	}

	return tmp;
}

std::uint32_t Id::value() const {
	return idValue;
}
bool Id::valid() const {
	return idValue != invalidValue;
}

bool operator==(const Id& lhs, const Id& rhs) {
	return lhs.value() == rhs.value();
}
bool operator!=(const Id& lhs, const Id& rhs) {
	return lhs.value() != rhs.value();
}
bool operator<(const Id& lhs, const Id& rhs) {
	return lhs.value() < rhs.value();
}
bool operator>(const Id& lhs, const Id& rhs) {
	return lhs.value() > rhs.value();
}
bool operator<=(const Id& lhs, const Id& rhs) {
	return lhs.value() <= rhs.value();
}
bool operator>=(const Id& lhs, const Id& rhs) {
	return lhs.value() >= rhs.value();
}

void to_json(nlohmann::ordered_json& j, const Id& id) {
	j = id.valid()
		? nlohmann::ordered_json(static_cast<std::uint32_t>(id))
		: nlohmann::ordered_json(nullptr);
}
void from_json(const nlohmann::ordered_json& j, Id& id) {
	id = j.is_number_unsigned()
		? Id(j.get<std::uint32_t>())
		: Id();
}
}
