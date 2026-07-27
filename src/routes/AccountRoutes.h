/*
    Public Interface: 1st Entry Pt.
    Exposes account-related endpoints.
    Routes translate incoming requests into controller calls.
    No business logic belongs here.
*/

#pragma once
#include "../controllers/AccountController.h"

class AccountRoutes
{
private:
    AccountController& accountController;

public:
    AccountRoutes(AccountController& controller);

    OperationResult createAccount(
        int id,
        const std::string& name,
        double balance
    );

    OperationResult deposit(
        int id,
        double amount
    );

    OperationResult withdraw(
        int id,
        double amount
    );

    OperationResult transfer(
        int fromId,
        int toId,
        double amount
    );

    double getBalance(int id);

    std::vector<Transaction> getTransactions();
};