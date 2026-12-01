#pragma once

#include "../types/Types.h"

namespace pixelpart {
matrix3_t viewDirectionAlignmentMatrix(const float3_t& cameraForward, const float3_t& cameraRight, const float3_t& cameraUp);
matrix3_t viewPositionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition);
matrix3_t motionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition, const float3_t& direction);
matrix3_t emissionDirectionAlignmentMatrix(const float3_t& particlePosition, const float3_t& cameraPosition, const matrix4_t& emitterTransform);
matrix3_t emissionPlaneAlignmentMatrix(const float3_t& particlePosition, const matrix4_t& emitterTransform);
matrix3_t emitterOrientationAlignmentMatrix(const matrix4_t& emitterTransform);

matrix3_t motionAlignmentMatrix2d(const float3_t& direction);
matrix3_t emissionDirectionAlignmentMatrix2d(const float3_t& particlePosition, const matrix4_t& emitterTransform);
}
