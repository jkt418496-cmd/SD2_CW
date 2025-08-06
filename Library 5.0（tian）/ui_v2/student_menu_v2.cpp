#include "student_menu_v2.h"
#include "../logic_v2/VolumeManager.h"
#include "../logic_v2/ReturnManager.h"
#include "../logic_v2/RatingManager.h"
#include "../logic_v2/FineManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include <iomanip>

void studentMenu(const std::string& userId) {
    VolumeManager vm;
    ReturnManager rm;
    RatingManager rate;
    FineManager fine;
    std::string choice;

    while (true) {
        std::cout << "\n\033[36m========== [Student Menu] =========\033[0m\n";
        std::cout << "1. View All Books\n";
        std::cout << "2. Submit Return Request\n";
        std::cout << "3. View Books by Rating\n";
        std::cout << "4. Rate a Book\n";
        std::cout << "5. Borrow a Book\n";
        std::cout << "6. View My Fines\n";
        std::cout << "7. Logout\n";
        std::cout << "===================================\n";
        std::cout << "\033[33m>>> Enter your choice: \033[0m";
        std::getline(std::cin, choice);

        if (choice == "1") {
            vm.displayBooks("data_v2/volumes.csv");

        } else if (choice == "2") {
            std::cout << "\033[36m[Your Borrowed Books]\033[0m\n";
            std::ifstream myborrows("data_v2/borrow_v2.csv");
            std::ifstream books("data_v2/volumes.csv");
            std::string line;
            std::vector<std::pair<std::string, std::string>> borrowed;
            while (std::getline(myborrows, line)) {
                std::stringstream ss(line);
                std::string uid, bid, date;
                std::getline(ss, uid, ',');
                std::getline(ss, bid, ',');
                std::getline(ss, date, ',');
                if (uid == userId) {
                    borrowed.push_back(std::make_pair(bid, date));
                }
            }

            if (borrowed.empty()) {
                std::cout << "\033[33m[INFO] You have no books to return.\033[0m\n";
            } else {
                for (const auto& pair : borrowed) {
                    std::string bid = pair.first;
                    std::string date = pair.second;

                    books.clear();
                    books.seekg(0);
                    std::string bline;
                    while (std::getline(books, bline)) {
                        std::stringstream bss(bline);
                        std::string id, title;
                        std::getline(bss, id, ',');
                        std::getline(bss, title, ',');
                        if (id == bid) {
                            std::cout << "Book ID: " << id << " | Title: " << title
                                      << " | Borrowed: " << date;
                            std::tm tm = {};
                            std::istringstream iss(date);
                            iss >> std::get_time(&tm, "%Y-%m-%d");
                            std::time_t t = std::mktime(&tm);
                            auto now = std::time(nullptr);
                            double days = std::difftime(now, t) / (60 * 60 * 24);
                            if (days > 14)
                                std::cout << " | \033[31m Overdue\033[0m";
                            else
                                std::cout << " | \033[32m On time\033[0m";
                            std::cout << "\n";
                            break;
                        }
                    }
                }
            }

            std::cout << "\033[33m>>> Enter Book ID to return: \033[0m";
            std::string bookId;
            std::getline(std::cin, bookId);
            rm.submitReturnRequest(userId, bookId);

        } else if (choice == "3") {
            float minRating;
            std::cout << "\033[33m>>> Enter minimum rating (0.0 - 5.0): \033[0m";
            std::cin >> minRating;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            vm.displayBooksByRating("data_v2/volumes.csv", minRating);

        } else if (choice == "4") {
            std::string bookId;
            float rating;
            std::cout << "\033[33m>>> Enter Book ID to rate: \033[0m";
            std::getline(std::cin, bookId);
            std::cout << "\033[33m>>> Enter rating (0.0 - 5.0): \033[0m";
            std::cin >> rating;
            std::cin.ignore();
            rate.submitRating(userId, bookId, rating);

        } else if (choice == "5") {
            std::string bookId;
            std::cout << "\033[33m>>> Enter Book ID to borrow: \033[0m";
            std::getline(std::cin, bookId);
            std::ofstream borrow("data_v2/borrow_v2.csv", std::ios::app);
            borrow << userId << "," << bookId << ",2025-06-13\n";
            borrow.close();
            std::cout << "\033[32m[INFO] Book borrowed successfully.\033[0m\n";

        } else if (choice == "6") {
            fine.viewFines(userId);

        } else if (choice == "7") {
            std::cout << "\033[32m[INFO] Logging out...\033[0m\n";
            break;

        } else {
            std::cout << "\033[31m[ERROR] Invalid choice. Try again.\033[0m\n";
        }
    }
}
