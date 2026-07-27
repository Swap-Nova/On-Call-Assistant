/* manager of accounts where Account is the actual entity */
#include "AccountService.h"

/* ========== map: place individual accounts ==========*/
OperationResult AccountService::createAccount(
    int id,
    const std::string& name,
    double balance
) {
    auto result =
        accounts.emplace(
            id,
            Account(id, name, balance)
        );

    if(result.second)
        return {true, "ACCOUNT CREATED"};

    return {false, "ACCOUNT ALREADY EXISTS"};
}

Account* AccountService::getAccount(int id) {
    // search across map
    auto it = accounts.find(id);
    if(it == accounts.end()) return nullptr;
    // return account details
    return &it->second;
}

AccountService::AccountService() {
    // start with counter '1'
    nextTransactionId = 1;
}

/* ============== HANDLE: Recording Transactions ============== */

// deposit will help in recording transaction + we audit failure
OperationResult AccountService::deposit(int id, double amount)
{
    Account* acc = getAccount(id);

    if(!acc)
    {
        recordTransaction(
            -1,
            id,
            amount,
            "DEPOSIT",
            "FAILED",
            "ACCOUNT_NOT_FOUND"
        );

        return {false, "ACCOUNT NOT FOUND"};
    }

    bool success = acc->deposit(amount);

    if(success)
    {
        recordTransaction(
            -1,
            id,
            amount,
            "DEPOSIT",
            "SUCCESS",
            ""
        );

        return {true, "AMOUNT DEPOSITED"};
    }
    else
    {
        recordTransaction(
            -1,
            id,
            amount,
            "DEPOSIT",
            "FAILED",
            "INVALID_AMOUNT"
        );

        return {false, "INVALID AMOUNT"};
    }
}

// record transactions
OperationResult AccountService::withdraw(int id, double amount)
{
    Account* acc = getAccount(id);

    if(!acc)
    {
        recordTransaction(
            id,
            -1,
            amount,
            "WITHDRAW",
            "FAILED",
            "ACCOUNT_NOT_FOUND"
        );

        return {false, "ACCOUNT NOT FOUND"};
    }

    bool success = acc->withdraw(amount);

    if(success)
    {
        recordTransaction(
            id,
            -1,
            amount,
            "WITHDRAW",
            "SUCCESS",
            ""
        );

        return {true, "AMOUNT WITHDRAWN"};
    }
    else
    {
        recordTransaction(
            id,
            -1,
            amount,
            "WITHDRAW",
            "FAILED",
            "INSUFFICIENT_FUNDS"
        );

        return {false, "INSUFFICIENT FUNDS"};
    }
}

// one of the main ops: perform transfer of amount
// Rollback is handled in AccountService because it coordinates multi-account operations and must maintain system consistency across multiple state changes.
// also we handle monitoring transactions
OperationResult AccountService::transfer(int fromId, int toId, double amount)
{
    Account* src = getAccount(fromId);
    Account* dst = getAccount(toId);

    if(!src)
    {
        recordTransaction(
            fromId,
            toId,
            amount,
            "TRANSFER",
            "FAILED",
            "SOURCE_ACCOUNT_NOT_FOUND"
        );

        return {false, "SOURCE ACCOUNT NOT FOUND"};
    }

    if(!dst)
    {
        recordTransaction(
            fromId,
            toId,
            amount,
            "TRANSFER",
            "FAILED",
            "DESTINATION_ACCOUNT_NOT_FOUND"
        );

        return {false, "DESTINATION ACCOUNT NOT FOUND"};
    }

    if(!src->withdraw(amount))
    {
        recordTransaction(
            fromId,
            toId,
            amount,
            "TRANSFER",
            "FAILED",
            "INSUFFICIENT_FUNDS"
        );

        return {false, "INSUFFICIENT FUNDS"};
    }

    if(!dst->deposit(amount))
    {
        src->deposit(amount); // rollback

        recordTransaction(
            fromId,
            toId,
            amount,
            "TRANSFER",
            "FAILED",
            "ROLLBACK_TRIGGERED"
        );

        return {false, "TRANSFER FAILED - ROLLBACK TRIGGERED"};
    }

    recordTransaction(
        fromId,
        toId,
        amount,
        "TRANSFER",
        "SUCCESS",
        ""
    );

    return {true, "TRANSFER COMPLETED"};
}

// retrieve transactions
const std::vector<Transaction>&
AccountService::getTransactions() const
{
    return transactions;
}

/* ========= service-level getters: since that is in Account ========= */
double AccountService::getBalance(int id) {
    Account* acc = getAccount(id);
    if(!acc) return -1;
    return acc->getBalance();
}

/* =========== transaction worflow capturing =========== */
void AccountService::recordTransaction(
    int sourceId,
    int destinationId,
    double amount,
    const std::string& type,
    const std::string& status,
    const std::string& reason
) {
    transactions.emplace_back(
        nextTransactionId++,
        sourceId,
        destinationId,
        amount,
        type,
        status,
        reason
    );
}