/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_GROUPMGR_H
#define SF_GROUPMGR_H

#include "Group.h"
#include <mutex>
#include "Platform/Singleton.h"

class GroupMgr
{
    friend class Skyfire::Singleton<GroupMgr, Skyfire::NullMutex>;
private:
    GroupMgr() : NextGroupId(1), NextGroupDbStoreId(1) { }
    ~GroupMgr();

public:
    typedef std::map<uint32, Group*> GroupContainer;
    typedef std::vector<Group*>      GroupDbContainer;

    Group* GetGroupByGUID(uint32 guid) const;

    uint32 GenerateNewGroupDbStoreId();
    void   RegisterGroupDbStoreId(uint32 storageId, Group* group);
    void   FreeGroupDbStoreId(Group* group);
    void   SetNextGroupDbStoreId(uint32 storageId) { NextGroupDbStoreId = storageId; };
    Group* GetGroupByDbStoreId(uint32 storageId) const;
    void   SetGroupDbStoreSize(uint32 newSize) { GroupDbStore.resize(newSize); }

    void   LoadGroups();
    uint32 GenerateGroupId();
    void   AddGroup(Group* group);
    void   RemoveGroup(Group* group);

protected:
    // Groups are made and disbanded from every map update thread.
    mutable std::mutex _lock;
    uint32           NextGroupId;
    uint32           NextGroupDbStoreId;
    GroupContainer   GroupStore;
    GroupDbContainer GroupDbStore;
};

#define sGroupMgr Skyfire::Singleton<GroupMgr, Skyfire::NullMutex>::instance()

#endif
