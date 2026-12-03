/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "AuthnetRealmPresentation.h"

#include <iostream>

namespace
{
    bool ReadCount(Skyfire::Authnet::BitReader& reader, uint32 expectedRealm, uint32 expectedCount)
    {
        uint32 region = 0, reserved = 0, battlegroup = 0, realm = 0, count = 0;
        return reader.ReadBits(8, region) && reader.ReadBits(12, reserved)
            && reader.ReadBits(8, battlegroup) && reader.ReadUInt32(realm)
            && reader.ReadBits(16, count) && region == 1 && reserved == 0
            && battlegroup == 2 && realm == expectedRealm && count == expectedCount;
    }
}

int main()
{
    using namespace Skyfire::Authnet;
    BitWriter fixture;
    WriteRealmCharacterCount(fixture, 1, 2, 0x10203040, 0x1234);
    // Fixed 76-bit wire fixture, including the reserved key bits and final nibble.
    std::vector<uint8> expected = { 0x01, 0x00, 0x00, 0x12, 0x02, 0x03, 0x04, 0x10, 0x23, 0x04 };
    if (fixture.BitPosition() != 76 || fixture.Data() != expected)
    {
        std::cerr << "Realm character-count wire format changed" << std::endl;
        return 1;
    }

    BitWriter list;
    list.WriteBits(3, 7); // Subscribe entry count leaves records unaligned.
    WriteRealmCharacterCount(list, 1, 2, 7, 11);
    WriteRealmCharacterCount(list, 1, 2, 9, 0);
    WriteRealmCharacterCount(list, 1, 2, 15, 65535);
    BitReader reader(list.Data().data(), list.Data().size());
    uint32 entryCount = 0;
    if (!reader.ReadBits(7, entryCount) || entryCount != 3
        || !ReadCount(reader, 7, 11) || !ReadCount(reader, 9, 0) || !ReadCount(reader, 15, 65535))
    {
        std::cerr << "Realm counts leaked across entries or lost their realm key" << std::endl;
        return 1;
    }
    return 0;
}
