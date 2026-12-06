/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "AuctionReplication.h"
#include "DatabaseEnv.h"
#include <iostream>
#include <stdexcept>
#include <limits>
#include <map>
uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;
using namespace Skyfire::AuctionReplication;
namespace {
void Check(bool value, char const* message) { if (!value) throw std::runtime_error(message); }
void RequestLayout()
{
    // Captured layout of the 18414 serializer, including sparse packed GUID bytes.
    uint8 const bytes[] = {0,4,0,0, 2,0,0,0, 3,0,0,0, 4,0,0,0, 0xe1,0xf0,0x35,0x31,0x13};
    ByteBuffer packet; packet.append(bytes, sizeof(bytes));
    Request request; request.Read(packet);
    Check(request.Count == 1024 && request.Cursor == 2 && request.Global == 3 && request.Tombstone == 4, "request field order");
    Check(uint64(request.Auctioneer) == UI64LIT(0xf130000000001234), "request GUID order");
    Check(packet.rpos() == packet.size(), "request consumed");
    ByteBuffer shortPacket; shortPacket.append(bytes, 15);
    bool rejected = false;
    try { Request invalid; invalid.Read(shortPacket); } catch (ByteBufferException const&) { rejected = true; }
    Check(rejected, "truncated request must be rejected");
}
void StateLifecycle()
{
    State state;
    Check(state.CanBegin(100), "first scan allowed");
    state.Begin(100, 5000);
    Check(state.Global != 0 && state.Active && state.End == 5000, "scan begins with generation and fixed end");
    Check(!state.CanBegin(101), "active scan cannot restart");
    Request request; request.Global = state.Global;
    Check(state.Matches(request), "first continuation accepted");
    state.Cursor = 1024; state.Tombstone = 5000;
    Check(!state.Matches(request), "replayed continuation rejected");
    request.Cursor = 1024; request.Tombstone = 5000;
    Check(state.Matches(request), "next continuation accepted");
    ++request.Global; Check(!state.Matches(request), "forged generation rejected");
    --request.Global; ++request.Tombstone; Check(!state.Matches(request), "forged bound rejected");
    state.Active = false;
    Check(!state.CanBegin(999) && state.CanBegin(1000), "15-minute cooldown boundary");
    state.Begin(1000, 6000);
    Check(state.Cursor == 0 && state.Tombstone == 0 && state.Global == 2, "fresh scan clears old cursor");
    request.Count = MaxBatchSize; request.Global = state.Global; request.Cursor = request.Tombstone = 0;
    Check(state.Decide(request, 1001, true) == Decision::Continue, "valid active continuation");
    Check(state.Decide(request, 1001, false) == Decision::Denied, "cannot continue in another auction house");
    ++request.Cursor; Check(state.Decide(request, 1001, true) == Decision::Denied, "forged cursor rejected");
    --request.Cursor;
    Check(state.Decide(request, 1900, true) == Decision::Reset, "expired / repeated scan resets client cache");
    request.Global = 0;
    Check(state.Decide(request, 1900, false) == Decision::Begin, "abandoned scan recovers after cooldown");
    request.Count = 0; Check(state.Decide(request, 1900, true) == Decision::Denied, "zero count rejected");
    request.Count = MaxBatchSize + 1; Check(state.Decide(request, 1900, true) == Decision::Denied, "oversized count rejected rather than truncated");
    State newSession; request.Count = MaxBatchSize; request.Global = 7;
    Check(newSession.Decide(request, 2000, false) == Decision::Reset, "cached tokens after reconnect request a clean scan");
    state.Global = std::numeric_limits<uint32>::max(); state.Begin(1900, 0);
    Check(state.Global == 1, "generation wrap must not use zero");
}
void Pagination()
{
    std::map<uint32, bool> auctions;
    for (uint32 id = 1; id <= 15000; ++id) auctions[id] = id % 19 != 0;
    uint32 cursor = 0;
    std::vector<uint32> seen;
    for (unsigned batch = 0; batch < 20; ++batch)
    {
        unsigned count = 0;
        BuildBatch(auctions, cursor, 15000, MaxBatchSize, [&](bool valid)
        {
            if (valid) { seen.push_back(cursor); ++count; }
            return valid;
        });
        Check(count <= MaxBatchSize, "bounded batch");
        if (batch == 0) { auctions.erase(1200); auctions[15001] = true; }
        if (count < MaxBatchSize) break;
    }
    Check(seen.size() == 15000 - 15000 / 19 - 1, "complete scan with missing and expired listings");
    Check(seen.back() == 15000, "new postings excluded from this scan");
    for (size_t i = 1; i < seen.size(); ++i) Check(seen[i] > seen[i-1], "no skipped or duplicate pages");
    std::map<uint32, bool> exact;
    for (uint32 id = 1; id <= MaxBatchSize; ++id) exact[id] = true;
    cursor = 0; unsigned count = 0;
    BuildBatch(exact, cursor, MaxBatchSize, MaxBatchSize, [&](bool) { ++count; return true; });
    Check(count == MaxBatchSize, "exact final batch must request continuation");
    count = 0;
    BuildBatch(exact, cursor, MaxBatchSize, MaxBatchSize, [&](bool) { ++count; return true; });
    Check(count == 0, "exact multiple terminates with empty batch");
    std::map<uint32, bool> empty; cursor = 0;
    BuildBatch(empty, cursor, 0, MaxBatchSize, [&](bool) { throw std::runtime_error("empty scan visited a row"); return false; });
}
void EmptyAndErrorPackets()
{
    State state; state.Global = 0x11223344; state.Cursor = 0x99aabbcc; state.Tombstone = 0x55667788;
    ByteBuffer packet; WriteResponse(packet, 0, state, {});
    uint8 const expected[] = {0,0,0,0,0x44,0x33,0x22,0x11,0x88,0x13,0,0,0x88,0x77,0x66,0x55,0xcc,0xbb,0xaa,0x99,0,0,0};
    Check(packet.size() == sizeof(expected), "empty response must flush the 17-bit count");
    for (size_t i = 0; i < sizeof(expected); ++i) Check(packet[i] == expected[i], "response header golden bytes");
    ByteBuffer error; WriteResponse(error, 2, state, {});
    Check(error.read<uint32>() == 2 && error.size() == 23, "busy / invalid request response");
    ByteBuffer reset; WriteResponse(reset, 15, state, {});
    Check(reset.read<uint32>() == 15 && reset.size() == 23, "cache reset response");
}
// Independent client-side decoder of one row: verifies masks, byte sequences,
// field widths, random suffix, enchantments, and 64-bit prices/bids.
void RowPacket()
{
    Row row;
    row.ItemGuid = UI64LIT(0x0102030405060708);
    row.Owner = UI64LIT(0x1112131415161718);
    row.Bidder = UI64LIT(0x2122232425262728);
    row.SuffixFactor = 12345; row.DurationLeft = 3600000; row.EndTime = 1700000000;
    row.RandomProperty = -77; row.Buyout = UI64LIT(0x123456789); row.AuctionId = 456;
    row.Count = 20; row.Bid = UI64LIT(0x23456789a); row.MinIncrement = 54321; row.MinBid = UI64LIT(0x3456789ab);
    row.Charges = uint32(-1); row.ItemId = 1234; row.Flags = 9;
    Enchantment enchant; enchant.Id = 42; enchant.Duration = 500; enchant.Charges = 2; enchant.Slot = 6;
    row.Enchantments.push_back(enchant);
    State state; state.Global = 123; state.Cursor = 456; state.Tombstone = 999;
    ByteBuffer data; WriteResponse(data, 0, state, {row});
    data.read_skip(20);
    Check(data.ReadBits(17) == 1, "17-bit row count");
    ObjectGuid item, owner, bidder;
    bidder[3]=data.ReadBit(); bidder[1]=data.ReadBit(); item[0]=data.ReadBit(); owner[1]=data.ReadBit();
    owner[6]=data.ReadBit(); bidder[5]=data.ReadBit(); owner[4]=data.ReadBit(); bidder[7]=data.ReadBit();
    owner[7]=data.ReadBit(); item[2]=data.ReadBit(); item[1]=data.ReadBit(); owner[5]=data.ReadBit();
    owner[2]=data.ReadBit(); owner[3]=data.ReadBit(); bidder[4]=data.ReadBit(); item[7]=data.ReadBit();
    item[5]=data.ReadBit(); bidder[0]=data.ReadBit(); owner[0]=data.ReadBit(); item[3]=data.ReadBit();
    Check(data.ReadBits(20) == 1, "20-bit enchantment count");
    bidder[2]=data.ReadBit(); bidder[6]=data.ReadBit(); item[6]=data.ReadBit(); item[4]=data.ReadBit();
    Check(data.read<uint32>() == 0, "live row deletion reason");
    data.ReadGuidBytes(bidder,5,1); data.ReadGuidBytes(item,1); data.ReadGuidBytes(owner,4,0); data.ReadGuidBytes(item,5);
    Check(data.read<uint32>() == row.SuffixFactor, "suffix factor");
    Check(data.read<uint32>() == row.DurationLeft, "remaining time");
    Check(data.read<uint32>() == enchant.Duration && data.read<uint32>() == enchant.Charges && data.read<uint8>() == enchant.Slot && data.read<uint32>() == enchant.Id, "enchantment row");
    data.ReadGuidBytes(owner,5); data.ReadGuidBytes(bidder,4); data.ReadGuidBytes(owner,6);
    Check(data.read<int32>() == row.RandomProperty, "negative random property");
    Check(data.read<uint64>() == row.Buyout && data.read<uint32>() == row.AuctionId, "buyout and auction id");
    data.ReadGuidBytes(owner,2); data.ReadGuidBytes(item,2,0); data.ReadGuidBytes(bidder,7,2);
    Check(data.read<uint32>() == 0, "client internal field");
    data.ReadGuidBytes(owner,7); data.ReadGuidBytes(bidder,0);
    Check(data.read<uint32>() == row.Count && data.read<uint64>() == row.Bid, "stack count and bid");
    data.ReadGuidBytes(bidder,3); data.ReadGuidBytes(item,4); data.ReadGuidBytes(bidder,6);
    Check(data.read<uint32>() == row.EndTime, "auction end time");
    data.ReadGuidBytes(item,7,6);
    Check(data.read<uint64>() == row.MinIncrement, "minimum increment");
    data.ReadGuidBytes(owner,1);
    Check(data.read<uint64>() == row.MinBid, "minimum bid");
    data.ReadGuidBytes(item,3); data.ReadGuidBytes(owner,3);
    Check(data.read<uint32>() == row.Charges && data.read<uint32>() == row.ItemId && data.read<uint32>() == row.Flags, "item fields");
    Check(uint64(item)==uint64(row.ItemGuid) && uint64(owner)==uint64(row.Owner) && uint64(bidder)==uint64(row.Bidder), "decoded GUIDs");
    Check(data.rpos() == data.size(), "row consumes exactly its packet");
    row.Enchantments.resize(8, enchant);
    std::vector<Row> full(MaxBatchSize, row);
    ByteBuffer large; WriteResponse(large, 0, state, full);
    Check(large.size() < (1u << 19), "maximum batch fits the 19-bit world packet header");
    large.read_skip(20); Check(large.ReadBits(17) == MaxBatchSize, "full batch count preserved");
}
}
int main()
{
    try { RequestLayout(); StateLifecycle(); Pagination(); EmptyAndErrorPackets(); RowPacket(); }
    catch (std::exception const& error) { std::cerr << error.what() << '\n'; return 1; }
    std::cout << "Auction replication checks passed\n"; return 0;
}
