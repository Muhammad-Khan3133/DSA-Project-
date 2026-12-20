#pragma once
#include "Weekly:Daily.h"
#include "HabitList.h"
#include "HabitCompletion.h"

class HabitManager
{
private:
    HabitList habits;
    ActionStack undoStack;
    ActionStack redoStack;
    DailyTaskQueue dailyQueue;

public:
    void addHabit();
    void viewHabits();
    void completeHabit();
    void deleteHabit();
    void editHabit();
    void showStatistics();
    void undoAction();
    void redoAction();
    void makeDailyQueue();
    void viewDailyQueue();
    void showPriorityHabits();
    void showStreak();
    HabitList& getHabits();
};