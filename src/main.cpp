/*
    ============ Application Entry Point ============
    1. Build application
    2. Wire dependencies
    3. Start the application

    ** Creates objects and connects them
*/

#include <iostream>
#include "routes/AccountRoutes.h"
#include "controllers/AccountController.h"
#include "services/AccountService.h"

int main() {
    // Build dependency graph: One instance of each layer is created and shared across app
    AccountService accountService;
    AccountController accountController(accountService); // controller requires services
    AccountRoutes accountRoutes(accountController); // routes requires controller

    // temp testing: creation
    accountRoutes.createAccount(1, "Jim Halpert", 1000);
    accountRoutes.createAccount(2, "Dwight Schrute", 2000);

    // temp testing: depoit/transfers
    accountRoutes.deposit(1, 500);
    accountRoutes.transfer(1, 2, 500);

    std::cout<<"Account 1 Balance: "<<accountRoutes.getBalance(1)<<std::endl;
    std::cout<<"Account 2 Balance: "<<accountRoutes.getBalance(2)<<std::endl;

    return 0;
}