#pragma once

#include "VariantParameter.h"
#include "ShaderNode.h"
#include "ShaderNodeType.h"
#include "ShaderGraphSpecification.h"
#include "../types/Types.h"
#include "../types/Id.h"
#include "../json/json.hpp"
#include <optional>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>

namespace pixelpart {
class ShaderGraph {
public:
	using ShaderNodeCollection = std::unordered_map<Id, ShaderNode>;

	class BuildException : public std::runtime_error {
	public:
		BuildException(const char* msg, Id node = Id(), std::optional<std::uint32_t> slot = std::nullopt);
		BuildException(const std::string& msg, Id node = Id(), std::optional<std::uint32_t> slot = std::nullopt);

		Id nodeId() const;
		std::optional<std::uint32_t> slotIndex() const;

	private:
		Id exceptionNodeId;
		std::optional<std::uint32_t> exceptionSlotIndex;
	};

	struct BuildResult {
		std::string mainCode;
		std::string parameterCode;
		std::unordered_map<Id, std::vector<std::string>> nodeOutputVariables;
		std::unordered_map<Id, std::uint32_t> nodeSignatures;
		std::unordered_set<Id> resolvedNodes;
		std::vector<std::string> textureResourceIds;
		std::unordered_map<Id, std::string> parameterNames;
		std::uint32_t variableCount = 0;
	};

	static ShaderGraphSpecification specification;

	ShaderGraph() = default;
	ShaderGraph(const ShaderNodeCollection& nodes);

	std::string build(BuildResult& result, Id nodeId = Id(0)) const;

	Id addNode(const std::string& typeName);
	void removeNode(Id nodeId);

	void linkNodes(Id sourceNodeId, Id targetNodeId, std::uint32_t sourceSlot, std::uint32_t targetSlot);
	void linkNodes(Id sourceNodeId, Id targetNodeId, const std::string& sourceSlotName, const std::string& targetSlotName);
	void unlinkNodes(Id sourceNodeId, Id targetNodeId, std::uint32_t targetSlot);
	void unlinkNodes(Id linkId);

	void nodeName(Id nodeId, const std::string& name);
	void nodeParameter(Id nodeId, std::uint32_t parameterIndex, VariantParameter::Value value);
	void nodeParameter(Id nodeId, const std::string& parameterName, VariantParameter::Value value);
	void nodeParameterNode(Id nodeId, bool enable);
	void nodePosition(Id nodeId, const float2_t& position);

	bool containsNode(Id nodeId) const;
	const ShaderNode& node(Id nodeId) const;
	const ShaderNodeCollection& nodes() const;

	std::unordered_map<Id, VariantParameter> shaderParameters() const;

	bool containsNodeType(const std::string& typeName) const;
	const ShaderNodeType& nodeType(const std::string& typeName) const;
	const ShaderNodeType& nodeType(Id nodeId) const;

private:
	enum class TypeMatch : std::uint32_t {
		exact,
		upcast,
		downcast,
		none
	};

	static constexpr std::int32_t floatPrecision = 6;
	static constexpr std::uint32_t curveInterpolationPointCount = 100;

	std::string buildValueString(const VariantValue& value, Id nodeId, BuildResult& buildResult) const;
	std::string buildParameterValueString(const VariantParameter::Value& parameterValue, Id nodeId, BuildResult& buildResult) const;

	std::optional<std::uint32_t> findNodeType(const std::string& typeName) const;
	std::optional<std::uint32_t> findNodeSignature(const ShaderNode& node, const BuildResult& buildResult, std::vector<TypeMatch>& typeMatch) const;

	ShaderNodeCollection graphNodes;
	Id graphNextNodeId = Id(0);
	Id graphNextLinkId = Id(0);
};

void to_json(nlohmann::ordered_json& j, const ShaderGraph& shader);
void from_json(const nlohmann::ordered_json& j, ShaderGraph& shader);
}
