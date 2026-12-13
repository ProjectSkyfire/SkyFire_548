/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "BotClientUpdatePolicy.h"
#include <array>
#include <iostream>

namespace
{
    struct Recipient
    {
        bool bot = false;
        bool socket = false;
        bool instanceSocket = false;
        bool observerNeedsUpdates = true;
    };

    bool NeedsUpdates(Recipient const& recipient)
    {
        return BotClientUpdatePolicy::NeedsObjectUpdates(recipient.bot, recipient.socket,
            recipient.instanceSocket, recipient.observerNeedsUpdates);
    }

    bool Expect(bool value, char const* message)
    {
        if (!value)
            std::cerr << message << '\n';
        return value;
    }
}

int main()
{
    bool passed = true;
    passed &= Expect(NeedsUpdates({false, true, false, false}), "Human clients must receive object fields");
    passed &= Expect(NeedsUpdates({false, false, false, false}), "Keep existing behavior for disconnected non-bot sessions");
    passed &= Expect(NeedsUpdates({true, false, false, true}), "Legacy bot observers must retain object fields by default");
    passed &= Expect(NeedsUpdates({true, true, false, false}), "A bot with a main client socket must receive object fields");
    passed &= Expect(NeedsUpdates({true, false, true, false}), "A bot with an instance client socket must receive object fields");
    passed &= Expect(!NeedsUpdates({true, false, false, false}), "A socketless bot may explicitly opt out of object fields");

    // In 40v40 with one human, every unit (including all bots) must still send
    // its changed fields to the human, without serializing another 79 copies.
    std::array<Recipient, 80> recipients;
    recipients[0] = {false, true, false, false};
    for (unsigned i = 1; i < recipients.size(); ++i)
        recipients[i] = {true, false, false, false};
    unsigned packets = 0;
    std::array<unsigned, 80> visibleToHuman{};
    for (unsigned source = 0; source < visibleToHuman.size(); ++source)
        for (unsigned recipient = 0; recipient < recipients.size(); ++recipient)
            if (NeedsUpdates(recipients[recipient]))
            {
                ++packets;
                if (recipient == 0)
                    ++visibleToHuman[source];
            }
    passed &= Expect(packets == 80, "40v40 field updates should serialize for the human recipient only");
    for (unsigned count : visibleToHuman)
        passed &= Expect(count == 1, "Every bot source must retain its human-visible updates");

    // A separate bot observer can still request full object updates.
    recipients[1].observerNeedsUpdates = true;
    unsigned recipientsNeedingUpdates = 0;
    for (Recipient const& recipient : recipients)
        recipientsNeedingUpdates += NeedsUpdates(recipient) ? 1 : 0;
    passed &= Expect(recipientsNeedingUpdates == 2, "An observer opt-in must preserve its field stream alongside the human");
    return passed ? 0 : 1;
}
