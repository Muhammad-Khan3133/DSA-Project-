SMART HABIT TRACKER - DSA VERSION

This version is based on the original OOP Habit Tracker and the techniques
used in the supplied DSA labs. It does not use CALD lab material.

DSA CONCEPTS USED
1. Doubly Linked List (DSA Lab 7)
   Habits are stored in nodes with next and prev pointers. A header node is
   used at the beginning of the list.

2. Stack (DSA Lab 2)
   Two simple array-based stacks store the previous and next completion
   states for Undo and Redo. Undo/Redo is for habit completion actions.

3. Circular Queue (DSA Lab 5)
   Daily tasks are stored in a circular queue.

4. Priority Queue (DSA Lab 5)
   Three queues are used for High, Medium and Low priority habits.

5. Recursion (DSA Lab 3)
   A recursive function counts the current streak.

6. File Handling
   Habit information and user name are saved in text files.

IMPORTANT
- Undo/Redo applies to completion actions only.
- The daily queue is temporary and must be created again after restarting.
- Habit names and categories are entered as one word, matching the original
  project input style.
- The expression evaluator from the proposal has been left out to keep the
  project at the level of the supplied DSA labs.

COMPILE ON MAC
g++ -std=c++11 main.cpp Habit.cpp DailyWeekly.cpp HabitList.cpp HabitManager.cpp FileManager.cpp User.cpp Menu.cpp -o habit_tracker

RUN
./habit_tracker
