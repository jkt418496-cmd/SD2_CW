
==================================================
           LibrarySystemV2 - Version 5.0
==================================================

📌 Author: <Your Name>
📅 Version: 5.0
🖥️ Environment: Windows + g++ (MinGW) + Visual Studio Code

--------------------------------------------------
📁 Project Structure
--------------------------------------------------
Library 5.0/
├── core_v2/
│   └── main_v2.cpp              Entry point
├── logic_v2/
│   ├── VolumeManager.cpp/.h     Book management
│   ├── ReturnManager.cpp/.h     Return handling
│   ├── FineManager.cpp/.h       Fine calculation
│   └── RatingManager.cpp/.h     Rating management
├── ui_v2/
│   ├── student_menu_v2.cpp/.h   Student menu interface
│   └── admin_menu_v2.cpp/.h     Admin menu interface
├── data_v2/
│   ├── volumes.csv              Book data with stock
│   ├── users_v2.csv             User data (students/admins)
│   ├── borrow_v2.csv            Borrowing records
│   ├── return_requests.csv      Return records
│   ├── fines_v2.csv             Fine records
│   ├── ratings_v2.csv           Book ratings
│   ├── appicon.rc / .res        Icon resources (Windows)
│   └── appicon.ico              Program icon
├── LibrarySystemV2.exe          Compiled executable
├── README.txt                   This instruction file

--------------------------------------------------
🚀 Features
--------------------------------------------------
✅ User login (Admin & Student roles)
✅ Book browsing and borrowing
✅ Return and renewal features
✅ Automatic fine calculation for overdue books
✅ Book rating system
✅ All data stored in CSV files
✅ Clear modular structure and CLI interface

--------------------------------------------------
🛠️ Compilation Instructions (Windows + MinGW)
--------------------------------------------------
[Standard Version - without icon]
    g++ core_v2/main_v2.cpp logic_v2/*.cpp ui_v2/*.cpp -o LibrarySystemV2.exe

[Full Version - with icon]
    windres data_v2/appicon.rc -O coff -o data_v2/appicon.res
    g++ core_v2/main_v2.cpp logic_v2/*.cpp ui_v2/*.cpp data_v2/appicon.res -o LibrarySystemV2.exe

⚠️ Make sure the `data_v2/` folder and CSV files are present.

--------------------------------------------------
▶️ How to Run
--------------------------------------------------
Method 1 (Recommended):
    ./LibrarySystemV2.exe   (from terminal)

Method 2:
    Double-click LibrarySystemV2.exe in Explorer

--------------------------------------------------
📌 Notes
--------------------------------------------------
- All user and book states are stored in CSV files.
- Students can borrow, return, renew, rate books, and view fines.
- Admins can register books, manage records, and view transactions.
- Overdue books (more than 14 days) incur £0.20/day fines.
- Console-based UI with clear prompts and structure.

--------------------------------------------------
🧑‍💼 Sample Admin Account
--------------------------------------------------
UserID: A1001
Password: admin123

--------------------------------------------------
🎓 Sample Student Account
--------------------------------------------------
UserID: S1001
Password: student123

--------------------------------------------------
📬 Contact: <your_email@example.com>
--------------------------------------------------
