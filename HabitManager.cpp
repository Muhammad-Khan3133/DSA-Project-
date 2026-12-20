
#include <iostream>
#include <sstream>
#include <string>
#include "HabitManager.h"

using namespace std;

// Simple function to check integer input
int getInput(int min, int max)
{
    string input;
    int number;
    char extra;

    while (true)
    {
        getline(cin, input);

        stringstream ss(input);

        if (ss >> number && !(ss >> extra))
        {
            if (number >= min && number <= max)
            {
                return number;
            }
        }

        cout << "Invalid Input. Please enter again: ";
    }
}

void HabitManager::addHabit()
{
    string name, category;
    int type, goal, priority;

    cout << endl << "========== ADD HABIT ==========" << endl;

    cout << "Enter Habit Name: ";
    getline(cin, name);

    cout << "Enter Category: ";
    getline(cin, category);

    cout << "1. Daily Habit" << endl;
    cout << "2. Weekly Habit" << endl;

    cout << "Select Type: ";
    type = getInput(1, 2);

    cout << "Enter Goal: ";
    goal = getInput(1, 100000);

    cout << "Priority:" << endl;
    cout << "1. High" << endl;
    cout << "2. Medium" << endl;
    cout << "3. Low" << endl;

    cout << "Select Priority: ";
    priority = getInput(1, 3);

    Habit* habit;

    if (type == 1)
        habit = new DailyHabit(name, category, goal);
    else
        habit = new WeeklyHabit(name, category, goal);

    habit->setPriority(priority);
    habits.InsertAtEnd(habit);
    redoStack.clear();

    cout << "Habit Added Successfully!" << endl;
}

void HabitManager::viewHabits()
{
    cout << endl << "========== YOUR HABITS ==========" << endl;

    if (habits.getCount() == 0)
    {
        cout << "No Habits Found." << endl;
        return;
    }

    habits.DisplayForward();
}

void HabitManager::completeHabit()
{
    int choice;

    viewHabits();

    if (habits.getCount() == 0)
        return;

    cout << "Select Habit Number: ";
    choice = getInput(1, habits.getCount());

    Habit* habit = habits.getAt(choice);

    Action oldAction;
    oldAction.name = habit->getName();
    oldAction.oldStreak = habit->getStreak();
    oldAction.oldLongest = habit->getLongestStreak();
    oldAction.oldTime = habit->getLastCompleted();

    habit->complete();

    if (habit->getLastCompleted() != oldAction.oldTime)
    {
        oldAction.newStreak = habit->getStreak();
        oldAction.newLongest = habit->getLongestStreak();
        oldAction.newTime = habit->getLastCompleted();

        undoStack.push(oldAction);
        redoStack.clear();
    }
}

void HabitManager::deleteHabit()
{
    int choice;

    viewHabits();

    if (habits.getCount() == 0)
        return;

    cout << "Enter Habit Number To Delete: ";
    choice = getInput(1, habits.getCount());

    if (habits.DeleteAt(choice))
    {
        undoStack.clear();
        redoStack.clear();

        cout << "Habit Deleted Successfully." << endl;
    }
    else
    {
        cout << "Invalid Habit Number." << endl;
    }
}

void HabitManager::editHabit()
{
    int choice, goal, priority;
    string newName, newCategory;

    viewHabits();

    if (habits.getCount() == 0)
        return;

    cout << "Enter Habit Number To Edit: ";
    choice = getInput(1, habits.getCount());

    Habit* oldHabit = habits.getAt(choice);

    cout << "Enter New Habit Name: ";
    getline(cin, newName);

    cout << "Enter New Category: ";
    getline(cin, newCategory);

    cout << "Enter New Goal: ";
    goal = getInput(1, 100000);

    cout << "Enter Priority (1 High, 2 Medium, 3 Low): ";
    priority = getInput(1, 3);

    Habit* newHabit;

    if (oldHabit->getType() == "Daily")
        newHabit = new DailyHabit(newName, newCategory, goal);
    else
        newHabit = new WeeklyHabit(newName, newCategory, goal);

    newHabit->setPriority(priority);
    newHabit->setStreak(oldHabit->getStreak());
    newHabit->setLongestStreak(oldHabit->getLongestStreak());
    newHabit->setLastCompleted(oldHabit->getLastCompleted());

    habits.ReplaceAt(choice, newHabit);

    undoStack.clear();
    redoStack.clear();

    cout << "Habit Updated Successfully!" << endl;
}

void HabitManager::showStatistics()
{
    int dailyCount = 0;
    int weeklyCount = 0;

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);

        if (habit->getType() == "Daily")
            dailyCount++;
        else
            weeklyCount++;
    }

    cout << endl << "========== STATISTICS ==========" << endl;
    cout << "Total Habits: " << habits.getCount() << endl;
    cout << "Daily Habits: " << dailyCount << endl;
    cout << "Weekly Habits: " << weeklyCount << endl;
    cout << "================================" << endl;
}

void HabitManager::undoAction()
{
    Action action;

    if (!undoStack.pop(action))
    {
        cout << "Nothing to undo." << endl;
        return;
    }

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);

        if (habit->getName() == action.name)
        {
            habit->setStreak(action.oldStreak);
            habit->setLongestStreak(action.oldLongest);
            habit->setLastCompleted(action.oldTime);

            redoStack.push(action);

            cout << "Last completion undone." << endl;
            return;
        }
    }

    cout << "Habit not found. Cannot undo." << endl;
}

void HabitManager::redoAction()
{
    Action action;

    if (!redoStack.pop(action))
    {
        cout << "Nothing to redo." << endl;
        return;
    }

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);

        if (habit->getName() == action.name)
        {
            habit->setStreak(action.newStreak);
            habit->setLongestStreak(action.newLongest);
            habit->setLastCompleted(action.newTime);

            undoStack.push(action);

            cout << "Last completion redone." << endl;
            return;
        }
    }

    cout << "Habit not found. Cannot redo." << endl;
}

void HabitManager::makeDailyQueue()
{
    dailyQueue.clear();

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);
        dailyQueue.InsertQueue(habit->getName());
    }

    cout << "Daily task queue created." << endl;
}

void HabitManager::viewDailyQueue()
{
    cout << endl << "========== DAILY TASK QUEUE ==========" << endl;

    dailyQueue.display();

    string nextTask;

    if (dailyQueue.removeQueue(nextTask))
        cout << "Next task removed from queue: " << nextTask << endl;
}

void HabitManager::showPriorityHabits()
{
    PriorityHabitQueue priorityQueue;

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);

        priorityQueue.insertQueue(habit->getName(), habit->getPriority());
    }

    priorityQueue.display();
}

void HabitManager::showStreak()
{
    int choice;

    viewHabits();

    if (habits.getCount() == 0)
        return;

    cout << "Select Habit Number: ";
    choice = getInput(1, habits.getCount());

    Habit* habit = habits.getAt(choice);

    cout << "Current streak: "
         << recursiveStreak(habit->getStreak()) << endl;
}

HabitList& HabitManager::getHabits()
{
    return habits;
}


bool HabitManager::webAddHabit(string name, string category, int type, int goal, int priority)
{
    if (name.empty() || category.empty() || (type != 1 && type != 2) || goal < 1 || priority < 1 || priority > 3)
        return false;

    Habit* habit;
    if (type == 1)
        habit = new DailyHabit(name, category, goal);
    else
        habit = new WeeklyHabit(name, category, goal);

    habit->setPriority(priority);
    habits.InsertAtEnd(habit);
    redoStack.clear();
    return true;
}

bool HabitManager::webEditHabit(int id, string name, string category, int type, int goal, int priority)
{
    Habit* oldHabit = habits.getAt(id);
    if (!oldHabit || name.empty() || category.empty() || (type != 1 && type != 2) || goal < 1 || priority < 1 || priority > 3)
        return false;

    Habit* newHabit;
    if (type == 1)
        newHabit = new DailyHabit(name, category, goal);
    else
        newHabit = new WeeklyHabit(name, category, goal);

    newHabit->setPriority(priority);
    newHabit->setStreak(oldHabit->getStreak());
    newHabit->setLongestStreak(oldHabit->getLongestStreak());
    newHabit->setLastCompleted(oldHabit->getLastCompleted());
    habits.ReplaceAt(id, newHabit);
    undoStack.clear();
    redoStack.clear();
    return true;
}

bool HabitManager::webDeleteHabit(int id)
{
    if (!habits.DeleteAt(id))
        return false;
    undoStack.clear();
    redoStack.clear();
    return true;
}

string HabitManager::webCompleteHabit(int id)
{
    Habit* habit = habits.getAt(id);
    if (!habit)
        return "Habit not found.";

    Action action;
    action.name = habit->getName();
    action.oldStreak = habit->getStreak();
    action.oldLongest = habit->getLongestStreak();
    action.oldTime = habit->getLastCompleted();

    habit->complete();

    if (habit->getLastCompleted() != action.oldTime)
    {
        action.newStreak = habit->getStreak();
        action.newLongest = habit->getLongestStreak();
        action.newTime = habit->getLastCompleted();
        undoStack.push(action);
        redoStack.clear();
    }
    else
        return "This habit cannot be completed again yet.";

    return "Habit completed successfully.";
}

string HabitManager::webUndo()
{
    Action action;
    if (!undoStack.pop(action))
        return "Nothing to undo.";

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);
        if (habit->getName() == action.name)
        {
            habit->setStreak(action.oldStreak);
            habit->setLongestStreak(action.oldLongest);
            habit->setLastCompleted(action.oldTime);
            redoStack.push(action);
            return "Last completion undone.";
        }
    }
    return "Habit not found. Cannot undo.";
}

string HabitManager::webRedo()
{
    Action action;
    if (!redoStack.pop(action))
        return "Nothing to redo.";

    for (int i = 1; i <= habits.getCount(); i++)
    {
        Habit* habit = habits.getAt(i);
        if (habit->getName() == action.name)
        {
            habit->setStreak(action.newStreak);
            habit->setLongestStreak(action.newLongest);
            habit->setLastCompleted(action.newTime);
            undoStack.push(action);
            return "Last completion redone.";
        }
    }
    return "Habit not found. Cannot redo.";
}

void HabitManager::webMakeQueue()
{
    dailyQueue.clear();
    for (int i = 1; i <= habits.getCount(); i++)
        dailyQueue.InsertQueue(habits.getAt(i)->getName());
}

string HabitManager::webNextQueue()
{
    string name;
    if (!dailyQueue.removeQueue(name))
        return "";
    return name;
}
