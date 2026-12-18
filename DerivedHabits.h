#pragma once
#include "Habit.h"

class DailyHabit : public Habit
{
public:
    DailyHabit(string n, string c, int g);
    void complete();
    string getType();
};

class WeeklyHabit : public Habit
{
public:
    WeeklyHabit(string n, string c, int g);
    void complete();
    string getType();
};