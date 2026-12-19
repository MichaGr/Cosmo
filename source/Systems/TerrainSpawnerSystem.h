#ifndef TERRAINSPAWNERSYSTEM_H
#define TERRAINSPAWNERSYSTEM_H

#include "System.h"

#include <map>
#include <queue>
#include <utility>
#include <vector>

namespace Cosmo
{
namespace Systems
{

class TerrainSpawnerSystem : public System
{
public:
    TerrainSpawnerSystem();
    void init(World* world) override;

private:
    using ChunkPosition = std::pair<int, int>;

    void onUpdate() override;
    ChunkPosition cameraChunk() const;
    void queueChunks(ChunkPosition center);
    EntityID generateChunk(ChunkPosition position);

    ChunkPosition m_centerChunk;
    std::map<ChunkPosition, EntityID> m_loadedChunks;
    std::queue<ChunkPosition> m_pendingChunks;
    std::vector<EntityID> m_reusableEntities;
};

} // namespace Systems
} // namespace Cosmo

#endif // TERRAINSPAWNERSYSTEM_H
