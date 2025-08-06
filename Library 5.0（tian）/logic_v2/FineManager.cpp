#include "FineManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

void FineManager::addFine(const std::string& userId, const std::string& bookId, float amount) {
    std::ofstream file("data_v2/fines_v2.csv", std::ios::app);
    if (file.is_open()) {
        file << userId << "," << bookId << "," << amount << "\n";
        file.close();
        std::cout << "\033[32m[INFO] Fine added successfully.\033[0m\n";
    }
}

void FineManager::viewFines(const std::string& userId) {
    std::ifstream file("data_v2/fines_v2.csv");
    std::string line;
    bool found = false;
    std::cout << "\033[36m[Your Fines]\033[0m\n";
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string uid, bid, amt;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, amt, ',');
        if (uid == userId) {
            std::cout << "Book ID: " << bid << " | Fine: £" << amt << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "\033[32m[INFO] You have no fines.\033[0m\n";
}

void FineManager::viewAllFines() {
    std::ifstream file("data_v2/fines_v2.csv");
    std::string line;
    std::cout << "\033[36m[All Fines]\033[0m\n";
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string uid, bid, amt;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, amt, ',');
        std::cout << "User: " << uid << " | Book: " << bid << " | Fine: £" << amt << "\n";
    }
}
