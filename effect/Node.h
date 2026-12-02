#pragma once

#include "AnimatedProperty.h"
#include "EffectRuntimeContext.h"
#include "ComputeGraph.h"
#include "Transform.h"
#include "../types/Types.h"
#include "../types/Id.h"
#include <cstdint>
#include <memory>
#include <string>

namespace pixelpart {
class Node {
public:
	friend class SceneGraph;

	Node() = default;
	Node(Id ownId, Id parentId = Id());
	virtual ~Node() = default;

	std::unique_ptr<Node> clone() const;

	virtual void applyInputs(const ComputeGraph::InputSet& inputs);
	virtual bool usesResource(const std::string& resourceId) const;

	Id id() const;

	void parent(const Node& parentNode);
	void parent(Id parentNodeId);
	Id parentId() const;

	void name(const std::string& name);
	const std::string& name() const;

	void displayOrder(std::uint32_t order);
	std::uint32_t displayOrder() const;

	void lifetimeStart(float_t time);
	float_t lifetimeStart() const;

	void lifetimeDuration(float_t time);
	float_t lifetimeDuration() const;

	void repeat(bool repeat);
	bool repeat() const;

	void startTrigger(Id triggerId);
	Id startTrigger() const;

	void stopTrigger(Id triggerId);
	Id stopTrigger() const;

	float_t timeSinceStart(const EffectRuntimeContext& runtimeContext, bool useTriggers = true) const;
	float_t life(const EffectRuntimeContext& runtimeContext, bool useTriggers = true) const;
	bool active(const EffectRuntimeContext& runtimeContext, bool useTriggers = true) const;
	bool activatedByTrigger(const EffectRuntimeContext& runtimeContext) const;

	AnimatedProperty<float3_t>& position();
	const AnimatedProperty<float3_t>& position() const;

	AnimatedProperty<float3_t>& rotation();
	const AnimatedProperty<float3_t>& rotation() const;

	AnimatedProperty<float3_t>& scale();
	const AnimatedProperty<float3_t>& scale() const;

	Transform transform(const EffectRuntimeContext& runtimeContext, bool useTriggers = true) const;
	Transform baseTransform(const EffectRuntimeContext& runtimeContext) const;

protected:
	virtual Node* cloneImpl() const;

private:
	Id nodeId;
	Id nodeParentId;
	std::string nodeName;
	std::uint32_t nodeDisplayOrder = 0;

	float_t nodeLifetimeStart = 0.0;
	float_t nodeLifetimeDuration = 1.0;
	bool nodeRepeat = true;

	Id nodeStartTriggerId;
	Id nodeStopTriggerId;

	AnimatedProperty<float3_t> nodePosition = AnimatedProperty<float3_t>(0.0, float3_t(0.0));
	AnimatedProperty<float3_t> nodeRotation = AnimatedProperty<float3_t>(float3_t(0.0));
	AnimatedProperty<float3_t> nodeScale = AnimatedProperty<float3_t>(float3_t(1.0));
};

void to_json(nlohmann::ordered_json& j, const Node& node);
void from_json(const nlohmann::ordered_json& j, Node& node);
}
