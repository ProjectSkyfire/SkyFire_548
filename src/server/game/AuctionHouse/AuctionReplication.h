/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_AUCTION_REPLICATION_H
#define SKYFIRE_AUCTION_REPLICATION_H

#include "WorldPacket.h"
#include <vector>
#include <ctime>

namespace Skyfire { namespace AuctionReplication {
// The 5.4.8 client requests 1024 rows, and completes when a response has fewer
// rows than requested. Never silently clamp the count: that truncates a scan.
constexpr uint32 MaxBatchSize = 1024;
constexpr uint32 ScanCooldown = 15 * 60;
constexpr uint32 QueryDelay = 5000;

struct Request
{
    ObjectGuid Auctioneer;
    uint32 Count = 0, Cursor = 0, Global = 0, Tombstone = 0;
    void Read(ByteBuffer& data)
    {
        data >> Count >> Cursor >> Global >> Tombstone;
        data.ReadGuidMask(Auctioneer, 6, 0, 1, 5, 3, 2, 4, 7);
        data.ReadGuidBytes(Auctioneer, 7, 0, 6, 4, 1, 5, 3, 2);
    }
};

struct Enchantment
{
    uint32 Id = 0, Duration = 0, Charges = 0;
    uint8 Slot = 0;
};

struct Row
{
    ObjectGuid ItemGuid, Owner, Bidder;
    uint32 AuctionId = 0, ItemId = 0, Count = 0, Charges = 0;
    int32 RandomProperty = 0;
    uint32 SuffixFactor = 0, DurationLeft = 0, EndTime = 0, Flags = 0;
    uint64 MinBid = 0, MinIncrement = 0, Buyout = 0, Bid = 0;
    std::vector<Enchantment> Enchantments;
};

enum class Decision { Begin, Continue, Reset, Denied };

struct State
{
    uint32 Global = 0, Cursor = 0, Tombstone = 0, End = 0;
    time_t NextAllowed = 0;
    bool Active = false;

    bool Matches(Request const& request) const
    {
        return request.Global == Global && request.Cursor == Cursor && request.Tombstone == Tombstone;
    }
    bool CanBegin(time_t now) const { return now >= NextAllowed; }
    Decision Decide(Request const& request, time_t now, bool sameHouse) const
    {
        if (!request.Count || request.Count > MaxBatchSize)
            return Decision::Denied;
        if (Active && now < NextAllowed)
            return sameHouse && Matches(request) ? Decision::Continue : Decision::Denied;
        if (!CanBegin(now))
            return Decision::Denied;
        // The client retains its replication cache between scans and sessions.
        // Result 15 tells it to clear stale listings and retry with zero tokens.
        if (request.Global || request.Cursor || request.Tombstone)
            return Decision::Reset;
        return Decision::Begin;
    }
    void Begin(time_t now, uint32 lastAuction)
    {
        if (!++Global) ++Global;
        Cursor = Tombstone = 0;
        End = lastAuction;
        NextAllowed = now + ScanCooldown;
        Active = true;
    }
};

// Advance by auction IDs rather than page offsets; removed or invalid listings
// do not shift subsequent pages. A fixed end excludes auctions posted mid-scan.
template<class AuctionMap, class AppendRow>
void BuildBatch(AuctionMap const& auctions, uint32& cursor, uint32 end, uint32 count, AppendRow append)
{
    uint32 added = 0;
    for (auto itr = auctions.upper_bound(cursor); itr != auctions.end() && itr->first <= end && added < count; ++itr)
    {
        cursor = itr->first;
        if (append(itr->second))
            ++added;
    }
}

inline void WriteResponse(ByteBuffer& packet, uint32 result, State const& state, std::vector<Row> const& rows)
{
    packet << result << state.Global << uint32(QueryDelay) << state.Tombstone << state.Cursor;
    packet.WriteBits(rows.size(), 17);
    ByteBuffer body;
    for (Row const& row : rows)
    {
        ObjectGuid const& item = row.ItemGuid;
        ObjectGuid const& owner = row.Owner;
        ObjectGuid const& bidder = row.Bidder;
        packet.WriteGuidMask(bidder, 3, 1);
        packet.WriteGuidMask(item, 0);
        packet.WriteGuidMask(owner, 1, 6);
        packet.WriteGuidMask(bidder, 5);
        packet.WriteGuidMask(owner, 4);
        packet.WriteGuidMask(bidder, 7);
        packet.WriteGuidMask(owner, 7);
        packet.WriteGuidMask(item, 2, 1);
        packet.WriteGuidMask(owner, 5, 2, 3);
        packet.WriteGuidMask(bidder, 4);
        packet.WriteGuidMask(item, 7, 5);
        packet.WriteGuidMask(bidder, 0);
        packet.WriteGuidMask(owner, 0);
        packet.WriteGuidMask(item, 3);
        packet.WriteBits(row.Enchantments.size(), 20);
        packet.WriteGuidMask(bidder, 2, 6);
        packet.WriteGuidMask(item, 6, 4);

        body << uint32(0); // deletion reason: this is a live listing
        body.WriteGuidBytes(bidder, 5, 1);
        body.WriteGuidBytes(item, 1);
        body.WriteGuidBytes(owner, 4, 0);
        body.WriteGuidBytes(item, 5);
        body << row.SuffixFactor << row.DurationLeft;
        for (Enchantment const& enchantment : row.Enchantments)
            body << enchantment.Duration << enchantment.Charges << enchantment.Slot << enchantment.Id;
        body.WriteGuidBytes(owner, 5);
        body.WriteGuidBytes(bidder, 4);
        body.WriteGuidBytes(owner, 6);
        body << row.RandomProperty << row.Buyout << row.AuctionId;
        body.WriteGuidBytes(owner, 2);
        body.WriteGuidBytes(item, 2, 0);
        body.WriteGuidBytes(bidder, 7, 2);
        body << uint32(0); // client internal field
        body.WriteGuidBytes(owner, 7);
        body.WriteGuidBytes(bidder, 0);
        body << row.Count << row.Bid;
        body.WriteGuidBytes(bidder, 3);
        body.WriteGuidBytes(item, 4);
        body.WriteGuidBytes(bidder, 6);
        body << row.EndTime;
        body.WriteGuidBytes(item, 7, 6);
        body << row.MinIncrement;
        body.WriteGuidBytes(owner, 1);
        body << row.MinBid;
        body.WriteGuidBytes(item, 3);
        body.WriteGuidBytes(owner, 3);
        body << row.Charges << row.ItemId << row.Flags;
    }
    packet.FlushBits(); // including the empty-house / final empty response
    packet.append(body);
}
} }
#endif
