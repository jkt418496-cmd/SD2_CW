#include "RatingManager.h"
#include <fstream>
#include <iostream>

void RatingManager::submitRating(const std::string& userId, const std::string& bookId, float rating) {
    std::ofstream file("data_v2/ratings_v2.csv", std::ios::app);
    if (file.is_open()) {
        file << userId << "," << bookId << "," << rating << "\n";
        file.close();
        std::cout << "\033[32m[INFO] Rating submitted successfully.\033[0m\n";
    } else {
        std::cout << "\033[31m[ERROR] Unable to open ratings file.\033[0m\n";
    }
}
