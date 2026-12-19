#include "TerrainSpawnerSystem.h"

#include "../Components/MeshComponent.h"
#ifndef COSMO_VOXEL_TERRAIN
#include "../Terrain/HeightMap.h"
#else
#include "../Math/SurfaceGeneration/DualMarchingCubes/dualmc.h"
#include "../VoxelProc.h"
#endif
#include "../World.h"

#include <algorithm>
#include <cmath>

namespace Cosmo
{
namespace Systems
{

namespace
{
constexpr int terrainChunkSize = 32;
constexpr int terrainChunkRadius = 5;
}

TerrainSpawnerSystem::TerrainSpawnerSystem()
{
    m_name = "TerrainSpawnerSystem";
}

void TerrainSpawnerSystem::init(World* world)
{
    m_world = world;
    queueChunks(cameraChunk());
}

void TerrainSpawnerSystem::onUpdate()
{
    const auto center = cameraChunk();
    if (center != m_centerChunk)
    {
        queueChunks(center);
    }
    if (m_pendingChunks.empty())
    {
        return;
    }

    const auto position = m_pendingChunks.front();
    m_loadedChunks.emplace(position, generateChunk(position));
    m_pendingChunks.pop();
    if (m_pendingChunks.empty())
    {
        std::cout << "Terrain: " << m_loadedChunks.size() << " chunks loaded around ("
                  << m_centerChunk.first << ", " << m_centerChunk.second << ")." << std::endl;
    }
}

TerrainSpawnerSystem::ChunkPosition TerrainSpawnerSystem::cameraChunk() const
{
    const auto& position = m_world->getCamera()->position;
    return {static_cast<int>(std::floor(position.x / terrainChunkSize)),
            static_cast<int>(std::floor(position.z / terrainChunkSize))};
}

void TerrainSpawnerSystem::queueChunks(ChunkPosition center)
{
    m_centerChunk = center;
    m_pendingChunks = {};
    auto* manager = m_world->getManager();
    for (auto chunk = m_loadedChunks.begin(); chunk != m_loadedChunks.end();)
    {
        const auto& position = chunk->first;
        if (std::abs(position.first - center.first) <= terrainChunkRadius &&
            std::abs(position.second - center.second) <= terrainChunkRadius)
        {
            ++chunk;
            continue;
        }

        manager->getComponent<Components::Mesh>(chunk->second).clear();
        m_reusableEntities.push_back(chunk->second);
        chunk = m_loadedChunks.erase(chunk);
    }

    for (int radius = 0; radius <= terrainChunkRadius; ++radius)
    {
        for (int z = -radius; z <= radius; ++z)
        {
            for (int x = -radius; x <= radius; ++x)
            {
                if (std::max(std::abs(x), std::abs(z)) != radius)
                {
                    continue;
                }
                const ChunkPosition position(center.first + x, center.second + z);
                if (m_loadedChunks.count(position) == 0)
                {
                    m_pendingChunks.push(position);
                }
            }
        }
    }
}

EntityID TerrainSpawnerSystem::generateChunk(ChunkPosition chunk)
{
#ifndef COSMO_VOXEL_TERRAIN
    // Sample one extra row on each side so adjacent chunks compute identical normals.
    constexpr int stride = terrainChunkSize + 1;
    float heights[stride + 2][stride + 2];
    const int x0 = chunk.first * terrainChunkSize;
    const int z0 = chunk.second * terrainChunkSize;
    for (int z = -1; z <= stride; ++z)
        for (int x = -1; x <= stride; ++x)
            heights[z + 1][x + 1] = Terrain::heightAt(x0 + x, z0 + z);

    std::vector<Components::Mesh::Vertex> vertices;
    std::vector<unsigned int> indices;
    vertices.reserve(stride * stride);
    indices.reserve(terrainChunkSize * terrainChunkSize * 6);
    for (int z = 0; z < stride; ++z)
    {
        for (int x = 0; x < stride; ++x)
        {
            const float h = heights[z + 1][x + 1];
            const glm::vec3 normal = glm::normalize(glm::vec3(
                heights[z + 1][x] - heights[z + 1][x + 2], 2.0f,
                heights[z][x + 1] - heights[z + 2][x + 1]));
            const float elevation = glm::clamp(0.5f + h / 14.0f, 0.0f, 1.0f);
            const auto color = glm::mix(glm::vec3(0.18f, 0.42f, 0.25f),
                                        glm::vec3(0.75f, 0.88f, 0.34f), elevation);
            vertices.push_back({glm::vec3(x0 + x, h, z0 + z), glm::vec2(0), normal, color});
            if (x < terrainChunkSize && z < terrainChunkSize)
            {
                const unsigned int i = z * stride + x;
                indices.insert(indices.end(), {i, i + stride, i + 1,
                                               i + 1, i + stride, i + stride + 1});
            }
        }
    }
#else
    // The leading samples cover the cell across each edge and its manifold lookup neighbor.
    constexpr int leadingSamples = 2;
    constexpr int side = terrainChunkSize + leadingSamples + 2;
    constexpr int height = 34;
    const glm::vec3 origin(chunk.first * terrainChunkSize - leadingSamples, -16.0f,
                           chunk.second * terrainChunkSize - leadingSamples);
    Voxels::VoxelProc density(glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, {0.14f, 1.25f});
    std::vector<float> samples(side * height * side);
    density.GetSurface(origin.x, origin.x + side, 1.0f,
                       origin.y, origin.y + height, 1.0f,
                       origin.z, origin.z + side, 1.0f,
                       samples.data(), nullptr, nullptr);

    std::vector<dualmc::Vertex> points;
    std::vector<dualmc::Quad> quads;
    dualmc::DualMC<float> mesher;
    mesher.build(samples.data(), side, height, side, 0.0f, true, false, points, quads,
                 leadingSamples, leadingSamples);

    std::vector<Components::Mesh::Vertex> vertices;
    vertices.reserve(points.size());
    const glm::vec3 lowColor(0.23f, 0.42f, 0.16f);
    const glm::vec3 highColor(0.59f, 0.65f, 0.32f);
    const glm::vec3 sampleX(0.5f, 0.0f, 0.0f);
    const glm::vec3 sampleY(0.0f, 0.5f, 0.0f);
    const glm::vec3 sampleZ(0.0f, 0.0f, 0.5f);
    for (const auto& point : points)
    {
        const glm::vec3 position = origin + glm::vec3(point.x, point.y, point.z);
        const float elevation = glm::clamp((position.y + 5.0f) / 10.0f, 0.0f, 1.0f);
        // Use the density gradient so duplicated boundary vertices get the same normal.
        const glm::vec3 gradient(density.sampleDensity(position + sampleX) - density.sampleDensity(position - sampleX),
                                 density.sampleDensity(position + sampleY) - density.sampleDensity(position - sampleY),
                                 density.sampleDensity(position + sampleZ) - density.sampleDensity(position - sampleZ));
        const float length = glm::length(gradient);
        const auto normal = length > 0.0f ? gradient / length : glm::vec3(0.0f, 1.0f, 0.0f);
        vertices.push_back({position, glm::vec2(0.0f), normal,
                            glm::mix(lowColor, highColor, elevation)});
    }

    std::vector<unsigned int> indices;
    indices.reserve(quads.size() * 6);
    for (const auto& quad : quads)
    {
        // Density is positive above ground. Flip winding so the front faces point outward.
        const auto first = static_cast<unsigned int>(quad.i0);
        const auto second = static_cast<unsigned int>(quad.i1);
        const auto third = static_cast<unsigned int>(quad.i2);
        const auto fourth = static_cast<unsigned int>(quad.i3);
        indices.insert(indices.end(), {first, third, second, first, fourth, third});
    }

#endif
    auto* manager = m_world->getManager();
    EntityID id;
    if (m_reusableEntities.empty())
    {
        id = manager->createNewEntity();
        manager->addComponent<Components::Mesh>(id);
        manager->finalizeEntity(id);
    }
    else
    {
        // The renderer already tracks these entities. Reuse the mesh slot after unloading.
        id = m_reusableEntities.back();
        m_reusableEntities.pop_back();
    }
    if (!indices.empty())
    {
        auto& mesh = manager->getComponent<Components::Mesh>(id);
        mesh.m_entries.emplace_back();
        mesh.m_entries.back().init(vertices, indices);
    }
    return id;
}

} // namespace Systems
} // namespace Cosmo
