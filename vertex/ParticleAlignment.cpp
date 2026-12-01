#include "ParticleAlignment.h"
#include "../effect/Coordinates.h"
#include "../math/Geometry.h"
#include "../math/MatrixCommon.h"
#include "../math/Transformation.h"

namespace pixelpart {
matrix3_t directionAlignmentMatrix(float3_t particlePosition, float3_t cameraPosition, float3_t direction) {
	float3_t forward = math::normalize(cameraPosition - particlePosition);
	float3_t up = direction - forward * math::dot(direction, forward);

	if(math::length(up) < 0.001) {
		up = worldUpVector3 - forward * math::dot(worldUpVector3, forward);

		if(math::length(up) < 0.001) {
			up = worldRightVector3 - forward * math::dot(worldRightVector3, forward);
		}
	}

	up = math::normalize(up);

	float3_t right = math::normalize(math::cross(up, forward));
	up = math::cross(forward, right);

	return matrix3_t(right, up, forward);
}
matrix3_t directionPlaneAlignmentMatrix(float3_t direction) {
	float3_t forward = float3_t(0.0, 0.0, 1.0);

	float_t len = length(direction);
	if(len > 0.001) {
		forward = direction / len;
	}

	float3_t up = worldUpVector3;
	if(std::abs(std::abs(math::dot(forward, up)) - 1.0) < 0.001) {
		up = worldRightVector3;
	}

	float3_t right = normalize(cross(forward, up));
	up = normalize(cross(right, forward));

	return matrix3_t(right, up, -forward);
}
matrix3_t directionAlignmentMatrix2d(float2_t direction) {
	float2_t up = worldUpVector2;

	float_t len = math::length(direction);
	if(len > 0.001) {
		up = direction / len;
	}

	return matrix3_t(
		float3_t(up.y, -up.x, 0.0),
		float3_t(up.x, up.y, 0.0),
		float3_t(0.0, 0.0, 1.0));
}

matrix3_t viewDirectionAlignmentMatrix(const float3_t& cameraForward, const float3_t& cameraRight, const float3_t& cameraUp) {
	return matrix3_t(cameraRight, cameraUp, cameraForward);
}
matrix3_t viewPositionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition) {
	float3_t forward = math::normalize(cameraPosition - particlePosition);
	float3_t right = math::normalize(math::cross(worldUpVector3, forward));
	float3_t up = math::cross(forward, right);

	return matrix3_t(right, up, forward);
}
matrix3_t motionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition, const float3_t& direction) {
	return directionAlignmentMatrix(particlePosition, cameraPosition, direction);
}
matrix3_t emissionDirectionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition, const matrix4_t& emitterTransform) {
	return directionAlignmentMatrix(particlePosition, cameraPosition, math::extractTranslation(emitterTransform) - particlePosition);
}
matrix3_t emissionPlaneAlignmentMatrix(const float3_t& particlePosition, const matrix4_t& emitterTransform) {
	return directionPlaneAlignmentMatrix(math::extractTranslation(emitterTransform) - particlePosition);
}
matrix3_t emitterOrientationAlignmentMatrix(const matrix4_t& emitterTransform) {
	return matrix3_t(emitterTransform);
}

matrix3_t motionAlignmentMatrix2d(const float3_t& direction) {
	return directionAlignmentMatrix2d(float2_t(direction));
}
matrix3_t emissionDirectionAlignmentMatrix2d(const float3_t& particlePosition, const matrix4_t& emitterTransform) {
	return directionAlignmentMatrix2d(float2_t(math::extractTranslation(emitterTransform) - particlePosition));
}
}
