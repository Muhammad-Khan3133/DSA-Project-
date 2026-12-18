#include "HabitList.h"
#include <iostream>
using namespace std;

HabitList::HabitList()
{
    header = new HabitNode;
    header->data = NULL;
    header->next = NULL;
    header->prev = NULL;
    tail = header;
    count = 0;
}

void HabitList::InsertAtEnd(Habit* habit)
{
    HabitNode* newNode = new HabitNode;
    newNode->data = habit;
    newNode->next = NULL;
    newNode->prev = tail;

    tail->next = newNode;
    tail = newNode;
    count++;
}

Habit* HabitList::getAt(int position)
{
    if (position < 1 || position > count)
        return NULL;

    HabitNode* temp = header->next;
    for (int i = 1; i < position; i++)
        temp = temp->next;

    return temp->data;
}

bool HabitList::DeleteAt(int position)
{
    if (position < 1 || position > count)
        return false;

    HabitNode* temp = header->next;
    for (int i = 1; i < position; i++)
        temp = temp->next;

    temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    else
        tail = temp->prev;

    delete temp->data;
    delete temp;
    count--;
    return true;
}

bool HabitList::ReplaceAt(int position, Habit* habit)
{
    if (position < 1 || position > count)
        return false;

    HabitNode* temp = header->next;
    for (int i = 1; i < position; i++)
        temp = temp->next;

    delete temp->data;
    temp->data = habit;
    return true;
}

void HabitList::DisplayForward()
{
    HabitNode* temp = header->next;
    int number = 1;

    while (temp != NULL)
    {
        cout << endl << "Habit #" << number << endl;
        temp->data->displayStats();
        temp = temp->next;
        number++;
    }
}

void HabitList::DisplayBackward()
{
    HabitNode* temp = tail;
    while (temp != header)
    {
        cout << temp->data->getName() << " <- ";
        temp = temp->prev;
    }
    cout << "START" << endl;
}

int HabitList::getCount()
{
    return count;
}

HabitNode* HabitList::getHeader()
{
    return header;
}

void HabitList::clear()
{
    HabitNode* temp = header->next;

    while (temp != NULL)
    {
        HabitNode* nextNode = temp->next;
        delete temp->data;
        delete temp;
        temp = nextNode;
    }

    header->next = NULL;
    tail = header;
    count = 0;
}

HabitList::~HabitList()
{
    clear();
    delete header;
}