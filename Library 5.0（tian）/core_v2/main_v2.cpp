#include "../ui_v2/student_menu_v2.h"
#include "../ui_v2/admin_menu_v2.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

void loginProcess();

int main() {
    while (true) {
        std::string choice;
        std::cout << "\n\033[36m========== Welcome to LibrarySystemV2 =========\033[0m\n";
        std::cout << "1. Login\n";
        std::cout << "2. Register as New Student\n";
        std::cout << "3. Exit\n";
        std::cout << "===============================================\n";
        std::cout << "\033[33m>>> Enter your choice: \033[0m";
        std::getline(std::cin, choice);

        if (choice == "1") {
            loginProcess();
        } else if (choice == "2") {
            // 注册功能待补充
            std::string name, password;
            std::cout << "\033[33m>>> Enter your name: \033[0m"; std::getline(std::cin, name);
            std::cout << "\033[33m>>> Enter your password: \033[0m"; std::getline(std::cin, password);

            std::ifstream infile("data_v2/users_v2.csv");
            std::string line, lastId = "S000";
            while (std::getline(infile, line)) {
                std::stringstream ss(line);
                std::string id;
                std::getline(ss, id, ',');
                if (id[0] == 'S') lastId = id;
            }
            int newIdNum = std::stoi(lastId.substr(1)) + 1;
            std::string newId = "S" + std::string(3 - std::to_string(newIdNum).length(), '0') + std::to_string(newIdNum);

            std::ofstream outfile("data_v2/users_v2.csv", std::ios::app);
            outfile << newId << "," << name << "," << password << ",Student\n";
            std::cout << "\033[32m[INFO] Registration successful! Your ID is: " << newId << "\033[0m\n";
        } else if (choice == "3") {
            std::cout << "\033[32m[INFO] Exiting system. Goodbye!\033[0m\n";
            break;
        } else {
            std::cout << "\033[31m[ERROR] Invalid input. Please try again.\033[0m\n";
        }
    }
    return 0;
}

void loginProcess() {
    while (true) {
        std::string role, userInput, password;
        std::cout << "\n\033[36m========== Login =========\033[0m\n";
        std::cout << "1. Student\n";
        std::cout << "2. Admin\n";
        std::cout << "===========================\n";
        std::cout << "\033[33m>>> Select role: \033[0m";
        std::getline(std::cin, role);

        std::cout << "\033[33m>>> Enter UserID or Name: \033[0m";
        std::getline(std::cin, userInput);
        std::cout << "\033[33m>>> Enter Password: \033[0m";
        std::getline(std::cin, password);

        std::ifstream file("data_v2/users_v2.csv");
        std::string line;
        bool authenticated = false;
        std::string id, name, pass, roleRead;

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::getline(ss, id, ',');
            std::getline(ss, name, ',');
            std::getline(ss, pass, ',');
            std::getline(ss, roleRead, ',');

            if ((id == userInput || name == userInput) && pass == password) {
                if ((role == "1" && roleRead == "Student") || (role == "2" && roleRead == "Admin")) {
                    authenticated = true;
                    break;
                }
            }
        }

        if (!authenticated) {
            std::cout << "\033[31m[ERROR] Invalid login credentials. Try again.\033[0m\n";
            continue;
        }

        std::cout << "\033[32m[INFO] Login successful. Welcome!\033[0m\n";

        if (role == "1")
            studentMenu(id);
        else
            adminMenu();

        break; // 返回主菜单
    }
}
