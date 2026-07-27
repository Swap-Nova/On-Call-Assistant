/*
    1. No business logic should be implemeneted here
    2. The controller performs only lightweight validation before fwd the req.
*/

#include "AccountController.h"
// Transaction.h is handelled in Controller.h
// constructor
AccountController::AccountController(AccountService& service): accountService(service) { }

// ============ Operations ============
OperationResult AccountController::createAccount(
    int id,
    const std::string& name,
    double balance
) {
    // req. validation
    if(id <= 0 || name.empty() || balance < 0) return {false, "INVALID ACCOUNT ID"};
    accountService.createAccount(id, name, balance);
    return {true, "ACCOUNT CREATED"};
}

OperationResult AccountController::deposit(
    int id,
    double amount
) {
    if (id <= 0 || amount <= 0)
        return {false, "INVALID ACCOUNT ID OR AMOUNT"};

    accountService.deposit(id, amount);
    return {true, "AMOUNT DEPOSITED"};
}

OperationResult AccountController::withdraw(
    int id,
    double amount
) {
    if (id <= 0 || amount <= 0)
        return {false, "INVALID ACCOUNT ID OR AMOUNT"};

    accountService.withdraw(id, amount);
    return {true, "AMOUNT WITHDRAWN"};
}


OperationResult AccountController::transfer(
    int fromId,
    int toId,
    double amount
) {
    if (fromId <= 0 || toId <= 0)
        return {false, "INVALID ACCOUNT ID"};

    if (amount <= 0)
        return {false, "INVALID TRANSFER AMOUNT"};

    if (fromId == toId)
        return {false, "SOURCE AND DESTINATION ACCOUNTS CANNOT BE THE SAME"};

    accountService.transfer(fromId, toId, amount);
    return {true, "TRANSFER COMPLETED"};
}

// ============ Retrieval ============
double AccountController::getBalance(int id){
    if(id <= 0) return -1;
    return accountService.getBalance(id);
}

std::vector<Transaction> AccountController::getTransactions() {
    return accountService.getTransactions();
}