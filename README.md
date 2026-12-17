# CS210 Final Project: Priority To-Do List Manager 
---------------------------------------------------------------------------------------------------
## Problem
---------------------------------------------------------------------------------------------------
Students have so much schoolwork, chores, errands, networking, and general life tasks to get done that it gets difficult to know where to start. This C++17 program solves that by ranking these different tasks in order of most to least priority, taking into account urgency, difficulty, and the time it takes to complete. Our program's use is not limited to just students; anyone with a to-do list qualifies to use our program. 

## Build and Run
### Prerequisites
- Any compiler that supports C++11 or later

### Compile 
#### If going from the command line, which is recommended, it can be run with 
.\task_manager.exe

#### Direct compilation is also supported using 
g++ -std=c++17 main.cpp -o task_manager
---------------------------------------------------------------------------------------------------
# Data Structure Roles
- Stack: Holds all of our tasks! Highest-priority and unlocked tasks at the top
- Max Heap: Tracks the unique priority scores of available tasks.
- HashMap: Groups available tasks by score to detect ties.
- Queue: Logs completed tasks from first to last.
- Directed Acyclic Graph(DAG): Holds the task structure of prerequisites. If the prerequisite for writing the essay is writing the rough draft, the rough draft will need to get done first, and the graph handles that.
- N-ary Tree: Models what each task is made of, meaning the subtasks. Mainly used for printing the hierarchy of tasks with indentation.
------------------------------------------------------------------------------------------------
# Files 
cpp/ToDoList.cpp: Holds everything: application, interactive menu, user flow, data structures, and application implementations. 
------------------------------------------------------------------------------------------------
# Complexity
Stack and queue operations are all O(1) in time complexity. The hash table lookup is O (1) on average and O(n) in the worst case.  Post-order traversal is O(n), while a pre-order traversal is O(N*d), where d is the depth of our tree. Topological sort is O(V log V + E), while a Depth-First Search(DFS) is O(V + E).
