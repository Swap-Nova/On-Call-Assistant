/*
    1. The goal of this to return a string message for failure -> Routes
    2. Allows rotues, tests and FE to consume common format
*/

#pragma once
#include <string>

struct OperationResult {
    bool success;
    std::string message;
};