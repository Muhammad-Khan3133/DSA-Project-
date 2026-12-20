#include "FileManager.h"
#include <fstream>
using namespace std;

void FileManager::saveData(HabitManager& manager)
{
    ofstream file("habits.txt");

    if (!file)
    {
        cout << "Error opening file for saving!" << endl;
        return;
    }

    HabitList& list = manager.getHabits();
    file << list.getCount() << endl;

    for (int i = 1; i <= list.getCount(); i++)
    {
        Habit* habit = list.getAt(i);
        file << habit->getName() << endl;
        file << habit->getCategory() << endl;
        file << habit->getType() << endl;
        file << habit->getGoal() << endl;
        file << habit->getStreak() << endl;
        file << habit->getLongestStreak() << endl;
        file << habit->getPriority() << endl;
        file << habit->getLastCompleted() << endl;
    }

    file.close();
    cout << "Habits Saved Successfully!" << endl;
}

void FileManager::loadData(HabitManager& manager)
{
    ifstream file("habits.txt");

    if (!file)
    {
        cout << "No saved habits found." << endl;
        return;
    }

    int count;
    file >> count;
    file.ignore();

    string name, category, type;
    int goal, streak, longest, priority;
    time_t lastCompleted;

    for (int i = 0; i < count; i++)
    {
        getline(file, name);
        getline(file, category);
        getline(file, type);
        file >> goal >> streak >> longest >> priority >> lastCompleted;
        file.ignore();

        Habit* habit = NULL;

        if (type == "Daily")
            habit = new DailyHabit(name, category, goal);
        else if (type == "Weekly")
            habit = new WeeklyHabit(name, category, goal);

        if (habit != NULL)
        {
            habit->setStreak(streak);
            habit->setLongestStreak(longest);
            habit->setPriority(priority);
            habit->setLastCompleted(lastCompleted);
            manager.getHabits().InsertAtEnd(habit);
        }
    }

    file.close();
}

void FileManager::saveUser(User& user)
{
    ofstream file("user.txt");

    if (!file)
    {
        cout << "Error saving user!" << endl;
        return;
    }

    file << user.getUsername();
    file.close();
}

string FileManager::loadUser()
{
    ifstream file("user.txt");

    if (!file)
        return "";

    string username;
    getline(file, username);
    file.close();
    return username;
}