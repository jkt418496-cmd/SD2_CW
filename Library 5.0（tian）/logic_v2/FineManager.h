#pragma once
#include <string>

class FineManager {
public:
    void addFine(const std::string& userId, const std::string& bookId, float amount);
    void viewFines(const std::string& userId);
    void viewAllFines();
};
