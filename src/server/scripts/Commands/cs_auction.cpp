/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "Chat.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldSession.h"

class auction_commandscript : public CommandScript
{
public:
    auction_commandscript() : CommandScript("auction_commandscript") { }

    std::vector<ChatCommand> GetCommands() const override
    {
        static std::vector<ChatCommand> mailCommands =
        {
            { "now", rbac::RBAC_PERM_COMMAND_AUCTION_MAIL_NOW, false, &HandleMailNow,
                "Syntax: .auction mail now - Deliver your pending auction-sale payments immediately." },
        };
        static std::vector<ChatCommand> auctionCommands =
        {
            { "mail", rbac::RBAC_PERM_COMMAND_AUCTION_MAIL_NOW, false, nullptr, "", mailCommands },
        };
        static std::vector<ChatCommand> commands =
        {
            { "auction", rbac::RBAC_PERM_COMMAND_AUCTION_MAIL_NOW, false, nullptr, "", auctionCommands },
        };
        return commands;
    }

    static bool HandleMailNow(ChatHandler* handler, char const* args)
    {
        WorldSession* session = handler->GetSession();
        if (!session || !session->HasPermission(rbac::RBAC_PERM_COMMAND_AUCTION_MAIL_NOW) || (args && *args))
            return false;

        // Always the caller, regardless of the currently selected character.
        uint32 count = session->GetPlayer()->DeliverPendingAuctionPayments();
        if (count)
            handler->PSendSysMessage("Delivered %u pending auction payment(s). Reopen your mailbox to collect them.", count);
        else
            handler->SendSysMessage("You have no pending auction payments.");
        return true;
    }
};

void AddSC_auction_commandscript()
{
    new auction_commandscript();
}
