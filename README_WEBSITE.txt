SMART HABIT TRACKER — HTML/CSS/JS FRONTEND + C++ BACKEND

This version does NOT use Node.js, Python, React, or browser extensions.
The website is built with HTML, CSS and JavaScript. The HTTP server and all
habit/DSA operations are written in C++.

REQUIREMENTS
- Windows
- MinGW-w64 G++ available in PATH (g++ --version should work)
- A modern browser

RUN
1. Extract this folder.
2. Open the folder in VS Code.
3. Double-click RUN_WEBSITE.bat, or run the following in the VS Code terminal:

g++ -std=c++11 WebServer.cpp Habit.cpp DailyWeekly.cpp HabitList.cpp HabitManager.cpp FileManager.cpp User.cpp -o habit_web_backend.exe -lws2_32

Then:
.\habit_web_backend.exe

4. Keep the terminal/server window open.
5. Visit http://localhost:3000 in your browser.
6. Press Ctrl+C in the server terminal to stop.

IMPORTANT BUILD NOTE
Your original archive contains both DailyWeekly.cpp and DerivedHabits.cpp.
They implement the same DailyHabit and WeeklyHabit functions. To avoid the
"multiple definition" linker error, compile DailyWeekly.cpp only.
Do NOT add DerivedHabits.cpp to the website build command.
Do NOT compile main.cpp or Menu.cpp for the website server; those belong to
the original console application and have their own main() function.

DSA PRESERVED
- HabitList: doubly linked list for storing habits
- ActionStack: undo and redo completion
- DailyTaskQueue: circular queue for daily tasks
- PriorityHabitQueue: priority ordering
- recursiveStreak: recursive streak calculation
- FileManager: habits.txt and user.txt persistence

DATA
The C++ server reads and saves habits.txt and user.txt in this folder.
Make a backup of these files before replacing an existing project folder.

If port 3000 is already in use, close the other program using it before
starting this server.
