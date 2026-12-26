/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

#ifndef _MMAP_MANAGER_H
#define _MMAP_MANAGER_H

#include "Define.h"
#include "DetourAlloc.h"
#include "DetourNavMesh.h"
#include "DetourNavMeshQuery.h"
#include "World.h"
#include <string>
#include <unordered_map>
#include <set>
#include <mutex>

// move map related classes
namespace MMAP
{
    typedef UNORDERED_MAP<uint32, dtTileRef> MMapTileSet;
    typedef UNORDERED_MAP<uint32, dtNavMeshQuery*> NavMeshQuerySet;


    typedef std::set<uint32> TerrainSet;

    struct NavMeshHolder
    {
        // Pre-built navMesh
        dtNavMesh* navMesh;

        // List of terrain swap map ids used to build the navMesh
        TerrainSet terrainIds;

        MMapTileSet loadedTileRefs;
    };

    struct PhasedTile
    {
        unsigned char* data;
        MmapTileHeader fileHeader;
        int32 dataSize;
    };

    typedef UNORDERED_MAP<uint32, PhasedTile*> PhaseTileContainer;
    typedef UNORDERED_MAP<uint32, PhaseTileContainer> PhaseTileMap;


    typedef UNORDERED_MAP<uint32, TerrainSet> TerrainSetMap;

    class MMapData
    {
    public:
        MMapData(dtNavMesh* mesh, uint32 mapId) : navMesh(mesh), _mapId(mapId) { }
        
        ~MMapData();

        dtNavMesh* GetNavMesh(TerrainSet swaps);
        // Forget terrain swaps applied to a tile that is being unloaded.
        void DropSwapsOnTile(uint32 packedXY);
        // True while a terrain swap tile, owned by MMapManager's phase tiles, sits in the navmesh at this position.
        bool HasSwapOnTile(uint32 packedXY) const;
        // Frees the data of a tile that was removed from the navmesh for good, and the base copy kept for its swaps.
        void ReleaseTileData(uint32 packedXY, unsigned char* removedData, bool removedIsSwap);

        // we have to use single dtNavMeshQuery for every instance, since those are not thread safe
        NavMeshQuerySet navMeshQueries;     // instanceId to query

        dtNavMesh* navMesh;
        MMapTileSet loadedTileRefs;
        TerrainSetMap loadedPhasedTiles;

    private:
        uint32 _mapId;
        PhaseTileContainer _baseTiles;
        std::set<uint32> _activeSwaps;
        void RemoveSwap(PhasedTile* ptile, uint32 swap, uint32 packedXY);
        void AddSwap(PhasedTile* tile, uint32 swap, uint32 packedXY);
    };


    typedef UNORDERED_MAP<uint32, MMapData*> MMapDataSet;

    // singleton class
    // holds all all access to mmap loading unloading and meshes
    class MMapManager
    {
    public:
        MMapManager() : loadedTiles(0) { }
        ~MMapManager();

        bool loadMap(const std::string& basePath, uint32 mapId, int32 x, int32 y);
        bool unloadMap(uint32 mapId, int32 x, int32 y);
        bool unloadMap(uint32 mapId);
        bool unloadMapInstance(uint32 mapId, uint32 instanceId);

        // the returned [dtNavMeshQuery const*] is NOT threadsafe
        dtNavMeshQuery const* GetNavMeshQuery(uint32 mapId, uint32 instanceId, TerrainSet swaps);
        dtNavMesh const* GetNavMesh(uint32 mapId, TerrainSet swaps);

        uint32 getLoadedTilesCount() const { return loadedTiles; }
        uint32 getLoadedMapsCount() const { return loadedMMaps.size(); }

        // The caller holds the lock (MMapData::GetNavMesh runs inside GetNavMesh).
        PhaseTileContainer GetPhaseTileContainer(uint32 mapId) { return _phaseTiles[mapId]; }

    private:
        void LoadPhaseTiles(uint32 mapId, int32 x, int32 y);
        void UnloadPhaseTile(uint32 mapId, int32 x, int32 y);

        bool loadMapData(uint32 mapId);
        uint32 packTileID(int32 x, int32 y);

        // Map update threads load, unload and swap tiles of the shared navmeshes at the same time.
        std::mutex _lock;
        MMapDataSet loadedMMaps;
        uint32 loadedTiles;

        PhasedTile* LoadTile(uint32 mapId, int32 x, int32 y);
        // True when the buffer is the data of a phase tile loaded for this root map and grid position.
        bool IsPhaseTileData(uint32 rootMapId, uint32 packedGridPos, unsigned char const* data) const;
        PhaseTileMap _phaseTiles;
    };
}

#endif