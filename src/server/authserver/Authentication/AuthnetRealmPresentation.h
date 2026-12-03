/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_AUTHNET_REALM_PRESENTATION_H
#define SKYFIRE_AUTHNET_REALM_PRESENTATION_H

#include "BsnBitStream.h"

namespace Skyfire::Authnet
{
    // RealmListSubscribe associates a character count with a realm key. The
    // client uses that count to highlight realms containing this account's characters.
    inline void WriteRealmCharacterCount(BitWriter& writer, uint8 region, uint8 battlegroup,
        uint32 realmId, uint16 characterCount)
    {
        writer.WriteBits(region, 8);
        writer.WriteBits(0, 12);
        writer.WriteBits(battlegroup, 8);
        writer.WriteUInt32(realmId);
        writer.WriteBits(characterCount, 16);
    }
}

#endif
