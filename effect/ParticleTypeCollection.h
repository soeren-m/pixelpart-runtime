#pragma once

#include "ParticleType.h"
#include "../types/Types.h"
#include "../types/Id.h"
#include <optional>
#include <vector>

namespace pixelpart {
class ParticleTypeCollection {
public:
	using iterator = typename std::vector<ParticleType>::iterator;
	using const_iterator = typename std::vector<ParticleType>::const_iterator;

	ParticleTypeCollection() = default;
	ParticleTypeCollection(const std::vector<ParticleType>& types);

	iterator begin();
	iterator end();

	const_iterator begin() const;
	const_iterator end() const;

	ParticleType& add();
	ParticleType& add(const ParticleType& particleType, Id baseId = Id(0));
	ParticleType& duplicate(Id id);
	void remove(Id id);
	void clear();

	bool contains(Id id) const;

	ParticleType& at(Id id);
	const ParticleType& at(Id id) const;

	void parent(Id id, Id parentId);
	Id parentId(Id id) const;
	std::vector<Id> childIds(Id id) const;
	std::vector<Id> siblingIds(Id id) const;
	std::vector<Id> rootIds() const;

	std::size_t count() const;

private:
	static constexpr std::size_t invalidIndex = 0xFFFFFFFF;

	void rebuildIndex();
	std::optional<std::size_t> indexOf(Id id) const;

	bool isDescendantOf(Id parentId, Id targetId) const;

	std::vector<ParticleType> collectionParticleTypes;
	std::vector<std::size_t> collectionIndexMap;
};

void to_json(nlohmann::ordered_json& j, const ParticleTypeCollection& collection);
void from_json(const nlohmann::ordered_json& j, ParticleTypeCollection& collection);
}
