#include "ParticleTypeCollection.h"

namespace pixelpart {
ParticleTypeCollection::ParticleTypeCollection(const std::vector<ParticleType>& types) {
	collectionParticleTypes = types;

	for(ParticleType& particleType : collectionParticleTypes) {
		if(particleType.id()) {
			continue;
		}

		Id newId = 0;
		bool used = true;

		while(used) {
			newId++;
			used = false;

			for(const ParticleType& otherParticleType : collectionParticleTypes) {
				if(otherParticleType.particleTypeId == newId) {
					used = true;
					break;
				}
			}
		}

		particleType.particleTypeId = newId;
	}

	rebuildIndex();
}

ParticleTypeCollection::iterator ParticleTypeCollection::begin() {
	return collectionParticleTypes.begin();
}
ParticleTypeCollection::iterator ParticleTypeCollection::end() {
	return collectionParticleTypes.end();
}

ParticleTypeCollection::const_iterator ParticleTypeCollection::begin() const {
	return collectionParticleTypes.begin();
}
ParticleTypeCollection::const_iterator ParticleTypeCollection::end() const {
	return collectionParticleTypes.end();
}

ParticleType& ParticleTypeCollection::add() {
	Id id = 0;
	while(contains(id)) {
		id++;
	}

	collectionParticleTypes.emplace_back(id);
	rebuildIndex();

	return collectionParticleTypes.back();
}
ParticleType& ParticleTypeCollection::add(const ParticleType& particleType, Id baseId) {
	Id id = particleType.id()
		? Id(baseId.value() + particleType.id().value())
		: baseId;
	Id parentId = particleType.parentId()
		? Id(baseId.value() + particleType.parentId().value())
		: Id();

	while(contains(id)) {
		id++;
	}

	collectionParticleTypes.emplace_back(particleType);

	ParticleType& insertedParticleType = collectionParticleTypes.back();
	insertedParticleType.particleTypeId = id;
	insertedParticleType.parentParticleTypeId = parentId;
	rebuildIndex();

	return insertedParticleType;
}
ParticleType& ParticleTypeCollection::duplicate(Id id) {
	const ParticleType& particleType = at(id);

	return add(particleType);
}
void ParticleTypeCollection::remove(Id id) {
	std::optional<std::size_t> index = indexOf(id);
	if(!index) {
		return;
	}

	const ParticleType& particleType = collectionParticleTypes[index.value()];
	for(ParticleType& otherParticleType : collectionParticleTypes) {
		if(otherParticleType.parentId() == particleType.id()) {
			otherParticleType.parent(particleType.parentId());
		}
	}

	collectionParticleTypes.erase(collectionParticleTypes.begin() + index.value());
	rebuildIndex();
}
void ParticleTypeCollection::clear() {
	collectionParticleTypes.clear();
	rebuildIndex();
}

bool ParticleTypeCollection::contains(Id id) const {
	return indexOf(id).has_value();
}

ParticleType& ParticleTypeCollection::at(Id id) {
	return collectionParticleTypes.at(indexOf(id).value());
}
const ParticleType& ParticleTypeCollection::at(Id id) const {
	return collectionParticleTypes.at(indexOf(id).value());
}

void ParticleTypeCollection::parent(Id id, Id parentId) {
	if(parentId == id) {
		return;
	}

	ParticleType& particleType = at(id);

	if(isDescendantOf(id, parentId)) {
		for(ParticleType& otherParticleType : collectionParticleTypes) {
			if(otherParticleType.parentId() == id) {
				otherParticleType.parent(particleType.parentId());
			}
		}
	}

	particleType.parent(parentId);
}
Id ParticleTypeCollection::parentId(Id id) const {
	return at(id).parentId();
}
std::vector<Id> ParticleTypeCollection::childIds(Id id) const {
	std::vector<Id> result;
	for(const ParticleType& otherParticleType : collectionParticleTypes) {
		if(otherParticleType.parentId() == id) {
			result.push_back(otherParticleType.id());
		}
	}

	return result;
}
std::vector<Id> ParticleTypeCollection::siblingIds(Id id) const {
	std::vector<Id> result;
	std::optional<std::size_t> index = indexOf(id);
	if(!index) {
		return result;
	}

	const ParticleType& particleType = collectionParticleTypes[index.value()];

	for(const ParticleType& otherParticleType : collectionParticleTypes) {
		if(otherParticleType.id() != id && otherParticleType.parentId() == particleType.parentId()) {
			result.push_back(otherParticleType.id());
		}
	}

	return result;
}
std::vector<Id> ParticleTypeCollection::rootIds() const {
	std::vector<Id> result;
	for(const ParticleType& particleType : collectionParticleTypes) {
		if(!particleType.parentId()) {
			result.push_back(particleType.id());
		}
	}

	return result;
}

std::size_t ParticleTypeCollection::count() const {
	return collectionParticleTypes.size();
}

void ParticleTypeCollection::rebuildIndex() {
	collectionIndexMap.clear();
	collectionIndexMap.reserve(collectionParticleTypes.size());

	for(std::size_t index = 0; index < collectionParticleTypes.size(); index++) {
		Id id = collectionParticleTypes[index].particleTypeId;
		if(id.value() >= collectionIndexMap.size()) {
			collectionIndexMap.resize(id.value() + 1, invalidIndex);
		}

		collectionIndexMap[id.value()] = index;
	}
}
std::optional<std::size_t> ParticleTypeCollection::indexOf(Id id) const {
	if(id.value() < collectionIndexMap.size() && collectionIndexMap[id.value()] != invalidIndex) {
		return collectionIndexMap[id.value()];
	}

	return std::nullopt;
}

bool ParticleTypeCollection::isDescendantOf(Id parentId, Id targetId) const {
	if(!parentId) {
		return false;
	}

	for(Id childId : childIds(parentId)) {
		if(childId == targetId) {
			return true;
		}

		if(isDescendantOf(childId, targetId)) {
			return true;
		}
	}

	return false;
}

void to_json(nlohmann::ordered_json& j, const ParticleTypeCollection& collection) {
	j = nlohmann::ordered_json::array();
	for(const ParticleType& particleType : collection) {
		j.emplace_back(particleType);
	}
}
void from_json(const nlohmann::ordered_json& j, ParticleTypeCollection& collection) {
	collection = ParticleTypeCollection(j.get<std::vector<ParticleType>>());
}
}
