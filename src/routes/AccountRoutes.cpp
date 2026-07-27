#include "AccountRoutes.h"

AccountRoutes::AccountRoutes(AccountController& controller)
    : accountController(controller)
{
}

OperationResult AccountRoutes::createAccount(
    int id,
    const std::string& name,
    double balance
)
{
    return accountController.createAccount(id, name, balance);
}

OperationResult AccountRoutes::deposit(
    int id,
    double amount
)
{
    return accountController.deposit(id, amount);
}

OperationResult AccountRoutes::withdraw(
    int id,
    double amount
)
{
    return accountController.withdraw(id, amount);
}

OperationResult AccountRoutes::transfer(
    int fromId,
    int toId,
    double amount
)
{
    return accountController.transfer(fromId, toId, amount);
}

double AccountRoutes::getBalance(int id)
{
    return accountController.getBalance(id);
}

std::vector<Transaction> AccountRoutes::getTransactions()
{
    return accountController.getTransactions();
}