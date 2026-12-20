@echo off
cd /d "%~dp0"
echo Building Smart Habit Tracker C++ web server...
g++ -std=c++11 WebServer.cpp Habit.cpp DailyWeekly.cpp HabitList.cpp HabitManager.cpp FileManager.cpp User.cpp -o habit_web_backend.exe -lws2_32
if errorlevel 1 (
    echo.
    echo Build failed. Check the error messages above.
    pause
    exit /b 1
)
echo.
echo Starting website at http://localhost:3000
echo Keep this window open while using the website.
echo Press Ctrl+C to stop the server.
habit_web_backend.exe
pause
