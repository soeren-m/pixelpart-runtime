#pragma once

#include "LightSource.h"

namespace pixelpart {
class DirectionalLightSource : public LightSource {
public:
	DirectionalLightSource() = default;
	DirectionalLightSource(Id ownId, Id parentId = Id());

	virtual LightSourceType lightSourceType() const override;

protected:
	virtual Node* cloneImpl() const override;
};

void to_json(nlohmann::ordered_json& j, const DirectionalLightSource& lightSource);
void from_json(const nlohmann::ordered_json& j, DirectionalLightSource& lightSource);
}
