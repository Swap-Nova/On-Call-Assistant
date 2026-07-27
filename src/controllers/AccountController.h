/*
    ==========================================
    Entry pt. for Business Layer: Coordinate Incoming Requests: 2nd Entry Pt after Routes
    Responsibility:
        1. Receive requests
        2. Input validation
        3. Delegate work to AccountService
        4. Return ops status
    ==========================================
*/

# pragma once
#include "../services/AccountService.h"
#include "../models/Transaction.h"
#include "../models/OperationResult.h" // for all bool: return a std. string
#include <string>

class AccountController {
    private:
        // controller: user of service -> reference
        AccountService& accountService;

    public:
        // since controllers calls the services of the system
        AccountController(AccountService& service);

        /* ==== Account Ops ==== */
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

        /* ==== Retrieval ==== */
        double getBalance(int id);

        std::vector<Transaction> getTransactions();
};