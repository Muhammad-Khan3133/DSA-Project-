
#include "Menu.h"
#include <sstream>
using namespace std;

void Menu::run()
{
    string username;

    file.loadData(manager);
    username = file.loadUser();

    cout << endl;
    cout << "======================================" << endl;
    cout << "        WELCOME TO HABIT TRACKER      " << endl;
    cout << "======================================" << endl;

    if (username != "")
    {
        cout << "Welcome Back, " << username << "!" << endl;
        currentUser.setUsername(username);
    }
    else
    {
        cout << "Enter Username: ";
        getline(cin, username);
        currentUser.setUsername(username);
        file.saveUser(currentUser);
    }

    int choice = -1;
    string input;

    while (choice != 0)
    {
        cout << endl;
        cout << "======================================" << endl;
        cout << "         HABIT TRACKER SYSTEM         " << endl;
        cout << "======================================" << endl;
        cout << "Logged In As: " << currentUser.getUsername() << endl;
        cout << endl;
        cout << "1. Add Habit" << endl;
        cout << "2. View Habits" << endl;
        cout << "3. Complete Habit" << endl;
        cout << "4. Delete Habit" << endl;
        cout << "5. Edit Habit" << endl;
        cout << "6. Show Statistics" << endl;
        cout << "7. Make Daily Task Queue" << endl;
        cout << "8. View / Process Daily Queue" << endl;
        cout << "9. Show Priority Habits" << endl;
        cout << "10. Undo Last Completion" << endl;
        cout << "11. Redo Last Completion" << endl;
        cout << "12. Calculate Streak (Recursion)" << endl;
        cout << "13. Display Habits Backward" << endl;
        cout << "14. Save Data" << endl;
        cout << "0. Exit Program" << endl;
        cout << endl;

        cout << "Enter Your Choice: ";

        getline(cin, input);

        stringstream ss(input);
        char extra;

        if (!(ss >> choice) || (ss >> extra) || choice < 0 || choice > 14)
        {
            cout << "Invalid Choice. Please enter again." << endl;
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            manager.addHabit();
            break;

        case 2:
            manager.viewHabits();
            break;

        case 3:
            manager.completeHabit();
            break;

        case 4:
            manager.deleteHabit();
            break;

        case 5:
            manager.editHabit();
            break;

        case 6:
            manager.showStatistics();
            break;

        case 7:
            manager.makeDailyQueue();
            break;

        case 8:
            manager.viewDailyQueue();
            break;

        case 9:
            manager.showPriorityHabits();
            break;

        case 10:
            manager.undoAction();
            break;

        case 11:
            manager.redoAction();
            break;

        case 12:
            manager.showStreak();
            break;

        case 13:
            manager.getHabits().DisplayBackward();
            break;

        case 14:
            file.saveData(manager);
            file.saveUser(currentUser);
            cout << "Data Saved Successfully!" << endl;
            break;

        case 0:
            file.saveData(manager);
            file.saveUser(currentUser);
            cout << "Saving Data and Exiting Program..." << endl;
            break;
        }
    }
}
