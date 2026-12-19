#include "Math/SurfaceGeneration/Voxels/src/stdafx.h"
#include "VoxelProc.h"

#include "glm/glm.hpp"
#include "glm/gtc/noise.hpp"

namespace Voxels
{

VoxelProc::VoxelProc(const glm::vec3& normal, float d, const ProceduralParams& params)
    : m_plane(glm::vec4(normal.x,normal.y,normal.z,d)),
      m_params(params)
{
    m_plane = glm::normalize(m_plane);
}

VoxelProc::~VoxelProc()
{

}

float VoxelProc::sampleDensity(const glm::vec3& position) const
{
    const glm::vec3 point = position * 0.5f;
    return glm::dot(m_plane, glm::vec4(point, 1.0f))
        + glm::perlin(point * m_params.DimensionFactor) * m_params.ScaleFactor * 4.0f;
}

void VoxelProc::GetSurface(float xStart, float xEnd, float xStep,
                           float yStart, float yEnd, float yStep,
                           float zStart, float zEnd, float zStep,
                           float *output,
                           unsigned char *materialId,
                           unsigned char *blend)
{
    auto id = 0;

    for (auto z = zStart; z < zEnd; z += zStep)
    {
        for (auto y = yStart; y < yEnd; y += yStep)
        {
            for (auto x = xStart; x < xEnd; x += xStep)
            {
                output[id] = sampleDensity(glm::vec3(x, y, z));
                if (materialId != nullptr)
                {
                    materialId[id] = 0;
                    blend[id] = 0;
                }
                ++id;
            }
        }
    }
}

}
