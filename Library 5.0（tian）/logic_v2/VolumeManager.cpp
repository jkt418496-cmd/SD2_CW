#include "VolumeManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <cstdio>

void VolumeManager::displayBooks(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    std::cout << "\033[36m[Book List]\033[0m\n";
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string id, title, author, rating, qty;
        std::getline(ss, id, ',');
        std::getline(ss, title, ',');
        std::getline(ss, author, ',');
        std::getline(ss, rating, ',');
        std::getline(ss, qty, ',');

        std::cout << "\033[32m" << id << " | " << title << " | " << author << " | Rating: "
                  << rating << " | Quantity: " << qty << "\033[0m\n";
    }
}

void VolumeManager::displayBooksByRating(const std::string& filename, float minRating) {
    std::ifstream file(filename);
    std::string line;
    bool found = false;

    std::cout << "\033[36m[Books with Rating >= " << minRating << "]\033[0m\n";

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string id, name, author, ratingStr, qty;
        std::getline(ss, id, ',');
        std::getline(ss, name, ',');
        std::getline(ss, author, ',');
        std::getline(ss, ratingStr, ',');
        std::getline(ss, qty, ',');

        try {
            float rating = std::stof(ratingStr);
            if (rating >= minRating) {
                std::cout << "\033[32m" << id << " | " << name << " | " << author
                          << " | Rating: " << rating << " | Quantity: " << qty << "\033[0m\n";
                found = true;
            }
        } catch (...) {
            std::cout << "\033[31m[ERROR] Invalid rating format in line: " << line << "\033[0m\n";
        }
    }

    if (!found) {
        std::cout << "\033[31m[No books found with rating >= " << minRating << "]\033[0m\n";
    }
}

void VolumeManager::deleteBookById(const std::string& filename, const std::string& bookId) {
    std::ifstream file(filename);
    std::ofstream temp("data_v2/temp.csv");
    std::string line;
    bool found = false;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string id;
        std::getline(ss, id, ',');

        if (id == bookId) {
            found = true;
            continue;
        }

        temp << line << "\n";
    }

    file.close();
    temp.close();

    if (found) {
        std::remove(filename.c_str());
        std::rename("data_v2/temp.csv", filename.c_str());
        std::cout << "\033[32m[INFO] Book with ID " << bookId << " deleted successfully.\033[0m\n";
    } else {
        std::remove("data_v2/temp.csv");
        std::cout << "\033[31m[ERROR] Book ID " << bookId << " not found.\033[0m\n";
    }
}
