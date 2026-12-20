#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Action
{
    string name;
    int oldStreak;
    int oldLongest;
    time_t oldTime;
    int newStreak;
    int newLongest;
    time_t newTime;
};

class ActionStack
{
private:
    Action item[100];
    int top;

public:
    ActionStack()
    {
        top = -1;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    bool isFull()
    {
        return top == 99;
    }

    void push(Action x)
    {
        if (!isFull())
        {
            top++;
            item[top] = x;
        }
    }

    bool pop(Action& x)
    {
        if (isEmpty())
            return false;

        x = item[top];
        top--;
        return true;
    }

    void clear()
    {
        top = -1;
    }
};

class DailyTaskQueue
{
private:
    string item[100];
    int front;
    int rear;
    int count;

public:
    DailyTaskQueue()
    {
        front = -1;
        rear = -1;
        count = 0;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == 100;
    }

    void InsertQueue(string value)
    {
        if (isFull())
        {
            cout << "Daily queue is full." << endl;
            return;
        }

        if (front == -1)
        {
            front = 0;
            rear = 0;
        }
        else
        {
            rear = (rear + 1) % 100;
        }

        item[rear] = value;
        count++;
    }

    bool removeQueue(string& value)
    {
        if (isEmpty())
            return false;

        value = item[front];

        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else
        {
            front = (front + 1) % 100;
        }

        count--;
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Daily queue is empty." << endl;
            return;
        }

        int i = front;
        while (true)
        {
            cout << item[i] << endl;
            if (i == rear)
                break;
            i = (i + 1) % 100;
        }
    }

    void clear()
    {
        front = -1;
        rear = -1;
        count = 0;
    }
};

class PriorityHabitQueue
{
private:
    DailyTaskQueue high;
    DailyTaskQueue medium;
    DailyTaskQueue low;

public:
    void insertQueue(string name, int priority)
    {
        if (priority == 1)
            high.InsertQueue(name);
        else if (priority == 2)
            medium.InsertQueue(name);
        else if (priority == 3)
            low.InsertQueue(name);
    }

    bool removeNext(string& name)
    {
        if (high.removeQueue(name)) return true;
        if (medium.removeQueue(name)) return true;
        if (low.removeQueue(name)) return true;
        return false;
    }

    void display()
    {
        cout << endl << "HIGH PRIORITY:" << endl;
        high.display();
        cout << endl << "MEDIUM PRIORITY:" << endl;
        medium.display();
        cout << endl << "LOW PRIORITY:" << endl;
        low.display();
    }

    void clear()
    {
        high.clear();
        medium.clear();
        low.clear();
    }
};

inline int recursiveStreak(int n)
{
    if (n <= 0)
        return 0;

    return 1 + recursiveStreak(n - 1);
}