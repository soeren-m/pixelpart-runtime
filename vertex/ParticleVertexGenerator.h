#pragma once

#include "VertexGenerator.h"
#include "../effect/ParticleRendererType.h"
#include "../platform/ThreadPool.h"
#include <memory>

namespace pixelpart {
class ParticleVertexGenerator : public VertexGenerator {
public:
	ParticleVertexGenerator(const Effect& effect, Id particleEmitterId, Id particleTypeId,
		const VertexFormat& vertexFormat,
		std::shared_ptr<ThreadPool> threadPool);

	virtual VertexDataBufferDimensions buildGeometry(
		ParticleCollection::ReadPtr particles, std::uint32_t particleCount,
		const EffectRuntimeContext& runtimeContext, const SceneContext& sceneContext) override;

	virtual void generateVertexData(const VertexDataBufferCollection& dataBuffers,
		ParticleCollection::ReadPtr particles, std::uint32_t particleCount,
		const EffectRuntimeContext& runtimeContext, const SceneContext& sceneContext) const override;

private:
	void updateBaseGenerator();

	const Effect& generatorEffect;
	Id generatorParticleEmitterId;
	Id generatorParticleTypeId;

	VertexFormat generatorVertexFormat;

	std::shared_ptr<ThreadPool> generatorThreadPool;

	std::unique_ptr<VertexGenerator> generatorBaseGenerator;
	ParticleRendererType generatorCurrentRendererType = ParticleRendererType::sprite;
};
}
