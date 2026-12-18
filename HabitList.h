#pragma once
#include "Habit.h"

struct HabitNode
{
    Habit* data;
    HabitNode* next;
    HabitNode* prev;
};

class HabitList
{
private:
    HabitNode* header;
    HabitNode* tail;
    int count;

public:
    HabitList();
    void InsertAtEnd(Habit* habit);
    Habit* getAt(int position);
    bool DeleteAt(int position);
    bool ReplaceAt(int position, Habit* habit);
    void DisplayForward();
    void DisplayBackward();
    int getCount();
    HabitNode* getHeader();
    void clear();
    ~HabitList();
};