/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "DatabaseEnv.h"
#include "Mail.h"
#include <iostream>
#include <map>
#include <stdexcept>
uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;
void Check(bool value, char const* message) { if (!value) throw std::runtime_error(message); }
int main()
{
    try
    {
        Mail payment;
        payment.receiver = 42;
        payment.messageType = MAIL_AUCTION;
        payment.money = 12345;
        payment.deliver_time = 200;
        payment.expire_time = 300;
        payment.subject = "117:0:2:99:1";
        Check(payment.IsPendingAuctionSalePaymentFor(42, 100), "pending own sale payment");
        Check(!payment.IsPendingAuctionSalePaymentFor(43, 100), "another player's payment");
        Check(!payment.IsPendingAuctionSalePaymentFor(42, 200), "already delivered");
        Check(!payment.IsPendingAuctionSalePaymentFor(42, 300), "expired payment");
        for (auto subject : {"117:0:0:99:1", "117:0:1:99:1", "117:0:6:99:1", "117:0:12:99:1", "117:0:2", "normal mail", ""})
        {
            Mail other = payment; other.subject = subject;
            Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "refund, item, pending notice or malformed subject");
        }
        Mail other = payment; other.messageType = MAIL_NORMAL;
        Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "normal money mail");
        other = payment; other.money = 0;
        Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "empty payment");
        other = payment; other.COD = 1;
        Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "COD mail");
        other = payment; other.AddItem(1, 117);
        Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "item delivery");
        other = payment; other.state = MailState::MAIL_STATE_DELETED;
        Check(!other.IsPendingAuctionSalePaymentFor(42, 100), "deleted mail");
        payment.deliver_time = 100;
        Check(!payment.IsPendingAuctionSalePaymentFor(42, 100), "repeated command must do nothing");
        Check(payment.money == 12345, "delivery never changes the payment amount");
        std::cout << "Auction mail delivery checks passed\n";
    }
    catch (std::exception const& e) { std::cerr << e.what() << '\n'; return 1; }
}
