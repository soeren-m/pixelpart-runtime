#pragma once

#include "ComputeNode.h"
#include "ComputeNodeFactory.h"
#include "../types/Types.h"
#include "../types/VariantValue.h"
#include "../types/Id.h"
#include "../json/json.hpp"
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>

namespace pixelpart {
class ComputeGraph {
public:
	using ComputeNodeCollection = std::unordered_map<Id, std::unique_ptr<ComputeNode>>;
	using InputSet = std::unordered_map<Id, VariantValue>;

	class EvaluationException : public std::runtime_error {
	public:
		EvaluationException(const char* msg, Id node = Id(), std::optional<std::uint32_t> slot = std::nullopt);
		EvaluationException(const std::string& msg, Id node = Id(), std::optional<std::uint32_t> slot = std::nullopt);

		Id nodeId() const;
		std::optional<std::uint32_t> slotIndex() const;

	private:
		Id exceptionNodeId;
		std::optional<std::uint32_t> exceptionSlotIndex;
	};

	struct BuildResult {
		std::unordered_map<Id, std::uint32_t> nodeSignatures;
		std::unordered_map<Id, std::vector<VariantValue>> nodeOutputs;
	};

	static ComputeNodeFactory nodeFactory;

	ComputeGraph() = default;
	ComputeGraph(const ComputeNodeCollection& initialNodes);
	ComputeGraph(const ComputeGraph& other);
	ComputeGraph(ComputeGraph&& other);

	ComputeGraph& operator=(const ComputeGraph& other);
	ComputeGraph& operator=(ComputeGraph&& other);

	std::vector<VariantValue> evaluate(const InputSet& graphInputs) const;
	std::vector<VariantValue> evaluate(const InputSet& graphInputs, BuildResult& result, Id nodeId = Id(0)) const;

	template <typename TNode>
	Id addNode() {
		Id nodeId = graphNextNodeId;
		graphNodes[nodeId] = std::make_unique<TNode>();
		graphNextNodeId++;

		return nodeId;
	}

	Id addNode(const std::string& typeName);
	void removeNode(Id nodeId);
	bool containsNode(Id nodeId) const;

	void linkNodes(Id sourceNodeId, Id targetNodeId, std::uint32_t sourceSlot, std::uint32_t targetSlot);
	void linkNodes(Id sourceNodeId, Id targetNodeId, const std::string& sourceSlotName, const std::string& targetSlotName);
	void linkNodeToInput(Id targetNodeId, std::uint32_t targetSlot, Id inputId);
	void unlinkNodes(Id sourceNodeId, Id targetNodeId, std::uint32_t targetSlot);
	void unlinkNodes(Id linkId);
	void unlinkRemovedInputs(const InputSet& graphInputs);

	void nodeName(Id nodeId, const std::string& name);
	void nodeParameter(Id nodeId, std::uint32_t parameterIndex, VariantParameter::Value value);
	void nodeParameter(Id nodeId, const std::string& parameterName, VariantParameter::Value value);
	void nodePosition(Id nodeId, const float2_t& position);

	const ComputeNode& node(Id nodeId) const;
	const ComputeNodeCollection& nodes() const;

	bool empty() const;

private:
	enum class TypeMatch : std::uint32_t {
		exact,
		upcast,
		downcast,
		none
	};

	std::optional<std::uint32_t> findNodeSignature(const InputSet& graphInputs, const BuildResult& result, const ComputeNode& activeNode, std::vector<TypeMatch>& typeMatch) const;

	ComputeNodeCollection graphNodes;
	Id graphNextNodeId = Id(0);
	Id graphNextLinkId = Id(0);
};

void to_json(nlohmann::ordered_json& j, const ComputeGraph& computeGraph);
void from_json(const nlohmann::ordered_json& j, ComputeGraph& computeGraph);
}
