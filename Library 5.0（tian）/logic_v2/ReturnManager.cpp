#include "ReturnManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>

void ReturnManager::submitReturnRequest(const std::string& userId, const std::string& bookId) {
    std::ifstream borrow("data_v2/borrow_v2.csv");
    std::string line;
    bool found = false;

    while (std::getline(borrow, line)) {
        std::stringstream ss(line);
        std::string uid, bid, date;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, date, ',');
        if (uid == userId && bid == bookId) {
            found = true;
            break;
        }
    }
    borrow.close();

    if (!found) {
        std::cout << "\033[31m[ERROR] You have not borrowed this book.\033[0m\n";
        return;
    }

    std::ofstream file("data_v2/return_requests.csv", std::ios::app);
    file << userId << "," << bookId << "\n";
    file.close();
    std::cout << "\033[32m[INFO] Return request submitted. Awaiting admin approval.\033[0m\n";
}

void ReturnManager::approveReturnRequests() {
    std::ifstream requests("data_v2/return_requests.csv");
    std::ifstream borrow("data_v2/borrow_v2.csv");
    std::ofstream tempBorrow("data_v2/temp_borrow.csv");
    std::string line;
    std::vector<std::pair<std::string, std::string>> pending;

    while (std::getline(requests, line)) {
        std::stringstream ss(line);
        std::string uid, bid;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        pending.emplace_back(uid, bid);
    }
    requests.close();

    while (std::getline(borrow, line)) {
        bool keep = true;
        for (auto& p : pending) {
            if (line.find(p.first + "," + p.second) == 0) {
                keep = false;
                break;
            }
        }
        if (keep) tempBorrow << line << "\n";
    }
    borrow.close();
    tempBorrow.close();

    std::remove("data_v2/borrow_v2.csv");
    std::rename("data_v2/temp_borrow.csv", "data_v2/borrow_v2.csv");

    std::ofstream clear("data_v2/return_requests.csv", std::ios::trunc);
    clear.close();

    std::cout << "\033[32m[INFO] All pending return requests have been approved.\033[0m\n";
}
