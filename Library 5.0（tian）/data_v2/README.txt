LibrarySystemV2 - Enhanced Library Management System
====================================================

📌 Project Structure:
---------------------
- core_v2/:       Entry point of the system (main_v2.cpp)
- ui_v2/:         User interfaces (student/admin menus)
- logic_v2/:      Business logic (volume management, return approval, etc.)
- data_v2/:       All CSV data files (books, users, borrow records, etc.)

👤 Default Users:
------------------
- Student: Alice Tan (ID: S001, Password: 1234)
- Admin:   Admin One (ID: A001, Password: admin123)

🧰 Features:
------------
- Borrow and return books
- Submit book return request (requires admin approval)
- View books filtered by rating (e.g. ≥ 4.0)
- Admin can delete books by BookID
- Colorful, clean command-line interface
- All actions synced with CSV files

🛠 How to Compile:
-------------------
Use g++:
    g++ core_v2/main_v2.cpp ui_v2/*.cpp logic_v2/*.cpp -o LibrarySystemV2.exe

All headers should be in correct relative paths. Make sure to compile in a C++17-compliant environment.

📂 CSV Files:
--------------
- data_v2/volumes.csv:         List of books
- data_v2/users_v2.csv:        Student/Admin accounts
- data_v2/ratings_v2.csv:      Ratings per book by student
- data_v2/borrow_v2.csv:       Current borrow records
- data_v2/fines_v2.csv:        Student fines
- data_v2/return_requests.csv: Pending return approvals

Author: ChatGPT Dev for User
Version: V2.0
