#include <iostream>
#include "HabitManager.h"
using namespace std;

void HabitManager::addHabit()
{
    string name, category;
    int type, goal, priority;

    cout << endl << "========== ADD HABIT ==========" << endl;
    cout << "Enter Habit Name: ";
    cin >> name;
    cout << "Enter Category: ";
    cin >> category;

    cout << "1. Daily Habit" << endl;
    cout << "2. Weekly Habit" << endl;
    cout << "Select Type: ";
    cin >> type;

    if (type != 1 && type != 2)
    {
        cout << "Invalid Type." << endl;
        return;
    }

    cout << "Enter Goal: ";
    cin >> goal;

    if (goal <= 0)
    {
        cout << "Invalid Goal." << endl;
        return;
    }

    cout << "Priority:" << endl;
    cout << "1. High" << endl;
    cout << "2. Medium" << endl;
    cout << "3. Low" << endl;
    cout << "Select Priority: ";
    cin >> priority;

    if (priority < 1 || priority > 3)
    {
        cout << "Invalid Priority. Medium priority selected." << endl;
        priority = 2;
    }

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
    cin >> choice;

    Habit* habit = habits.getAt(choice);
    if (habit == NULL)
    {
        cout << "Invalid Habit Number." << endl;
        return;
    }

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
    cin >> choice;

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
    cin >> choice;

    Habit* oldHabit = habits.getAt(choice);
    if (oldHabit == NULL)
    {
        cout << "Invalid Habit Number." << endl;
        return;
    }

    cout << "Enter New Habit Name: ";
    cin >> newName;
    cout << "Enter New Category: ";
    cin >> newCategory;
    cout << "Enter New Goal: ";
    cin >> goal;

    if (goal <= 0)
    {
        cout << "Invalid Goal." << endl;
        return;
    }

    cout << "Enter Priority (1 High, 2 Medium, 3 Low): ";
    cin >> priority;
    if (priority < 1 || priority > 3)
        priority = 2;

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
    cin >> choice;

    Habit* habit = habits.getAt(choice);
    if (habit == NULL)
    {
        cout << "Invalid Habit Number." << endl;
        return;
    }

    cout << "Current streak: " << recursiveStreak(habit->getStreak()) << endl;
}

HabitList& HabitManager::getHabits()
{
    return habits;
}