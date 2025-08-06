#include "admin_menu_v2.h"
#include "../logic_v2/VolumeManager.h"
#include "../logic_v2/ReturnManager.h"
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include <ctime>

void adminMenu() {
    VolumeManager vm;
    ReturnManager rm;
    std::string choice;

    while (true) {
        std::cout << "\n\033[36m========== [Admin Menu] =========\033[0m\n";
        std::cout << "1. View All Books\n";
        std::cout << "2. Delete Book by ID\n";
        std::cout << "3. View Books by Rating\n";
        std::cout << "4. Approve Return Requests\n";
        std::cout << "5. Register New Book\n";
        std::cout << "6. View All Fines\n";
        std::cout << "7. Logout\n";
        std::cout << "8. View All Borrow Records\n";
        std::cout << "9. Borrow Book\n";
        std::cout << "10. Exit\n";
        std::cout << "==================================\n";
        std::cout << "\033[33m>>> Enter your choice: \033[0m";
        std::getline(std::cin, choice);

        if (choice == "1") {
            vm.displayBooks("data_v2/volumes.csv");
        } else if (choice == "2") {
            std::string bookId;
            std::cout << "\033[33m>>> Enter Book ID to delete: \033[0m";
            std::getline(std::cin, bookId);
            vm.deleteBookById("data_v2/volumes.csv", bookId);
        } else if (choice == "3") {
            float minRating;
            std::cout << "\033[33m>>> Enter minimum rating (0.0 - 5.0): \033[0m";
            std::cin >> minRating;
            std::cin.ignore();
            vm.displayBooksByRating("data_v2/volumes.csv", minRating);
        } else if (choice == "4") {
            rm.approveReturnRequests();
        } else if (choice == "5") {
        std::string id, title, author, rating, qty;
        std::cout << "\033[33m>>> Enter Book ID: \033[0m"; std::getline(std::cin, id);
        std::cout << "\033[33m>>> Enter Title: \033[0m"; std::getline(std::cin, title);
        std::cout << "\033[33m>>> Enter Author: \033[0m"; std::getline(std::cin, author);
        std::cout << "\033[33m>>> Enter Rating (0.0 - 5.0): \033[0m"; std::getline(std::cin, rating);
        std::cout << "\033[33m>>> Enter Quantity: \033[0m"; std::getline(std::cin, qty);

        std::ofstream file("data_v2/volumes.csv", std::ios::app);
        file << id << "," << title << "," << author << "," << rating << "," << qty << "\n";
        file.close();
        std::cout << "\033[32m[INFO] Book registered successfully.\033[0m\n";
    } else if (choice == "6") {
        std::ifstream file("data_v2/fines_v2.csv");
        std::string line;
        std::cout << "\033[36m[All Student Fines]\033[0m\n";
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string uid, bid, amount;
            std::getline(ss, uid, ',');
            std::getline(ss, bid, ',');
            std::getline(ss, amount, ',');
            std::cout << "User: " << uid << " | Book: " << bid << " | Fine: " << amount << "\n";
        }
    } else if (choice == "8") {
        std::ifstream file("data_v2/borrow_v2.csv");
        std::string line;
        std::cout << "\033[36m[All Borrow Records]\033[0m\n";
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string uid, bid, date;
            std::getline(ss, uid, ',');
            std::getline(ss, bid, ',');
            std::getline(ss, date, ',');
            std::cout << "User: " << uid << " | Book: " << bid << " | Date: " << date << "\n";
        }
    } else if (choice == "10") {
            std::cout << "\033[32m[INFO] Logging out...\033[0m\n";
            break;
        } else {
            std::cout << "\033[31m[ERROR] Invalid choice. Try again.\033[0m\n";
        }
    }
}
