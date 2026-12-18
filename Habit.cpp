#include "Habit.h"

Habit::Habit()
{
    name = "Unknown";
    category = "General";
    streak = 0;
    longestStreak = 0;
    goal = 1;
    priority = 2;
    lastCompleted = 0;
}

Habit::Habit(string n, string c, int g)
{
    name = n;
    category = c;
    streak = 0;
    longestStreak = 0;
    goal = g;
    priority = 2;
    lastCompleted = 0;
}

void Habit::displayStats()
{
    cout << "----------------------------------" << endl;
    cout << "Name: " << name << endl;
    cout << "Category: " << category << endl;
    cout << "Type: " << getType() << endl;
    cout << "Current Streak: " << streak << endl;
    cout << "Longest Streak: " << longestStreak << endl;
    cout << "Goal: " << goal << endl;
    cout << "Priority: ";
    if (priority == 1)
        cout << "High" << endl;
    else if (priority == 2)
        cout << "Medium" << endl;
    else
        cout << "Low" << endl;

    int progress = (streak * 100) / goal;
    if (progress > 100)
        progress = 100;

    cout << "Progress: " << progress << "%" << endl;
    cout << "----------------------------------" << endl;
}

string Habit::getName()
{
    return name;
}

string Habit::getCategory()
{
    return category;
}

int Habit::getGoal()
{
    return goal;
}

int Habit::getStreak()
{
    return streak;
}

int Habit::getLongestStreak()
{
    return longestStreak;
}

int Habit::getPriority()
{
    return priority;
}

time_t Habit::getLastCompleted()
{
    return lastCompleted;
}

void Habit::setStreak(int s)
{
    streak = s;
}

void Habit::setLongestStreak(int s)
{
    longestStreak = s;
}

void Habit::setPriority(int p)
{
    priority = p;
}

void Habit::setLastCompleted(time_t t)
{
    lastCompleted = t;
}

Habit::~Habit()
{
}