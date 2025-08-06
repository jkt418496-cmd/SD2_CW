#pragma once
#include <string>

class ReturnManager {
public:
    void submitReturnRequest(const std::string& userId, const std::string& bookId);
    void approveReturnRequests();
};
