#pragma once
#include "DailyWeekly.h"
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

    // Functions used by the HTML frontend
    bool webAddHabit(string name, string category, int type, int goal, int priority);
    bool webEditHabit(int id, string name, string category, int type, int goal, int priority);
    bool webDeleteHabit(int id);
    string webCompleteHabit(int id);
    string webUndo();
    string webRedo();
    void webMakeQueue();
    string webNextQueue();
};