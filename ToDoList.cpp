#include <cassert> // for assert()
#include <string>
#include <iostream>
#include <queue>  // for queue and priority_queue
#include <stack> // for stack
#include <stdexcept> // for invalid_argument and runtime_error
#include <unordered_map> 
#include <unordered_set>
#include <vector>
#include <algorithm> // for reverse()
#include <limits> // for numeric_limits
using namespace std;

struct Task {
    string name;
    int estTime;
    int difficulty;
    int urgency;
    int score;

// data structure #5: N-ary Tree
// It allows each task to branch into smaller subtasks
vector<Task> subtasks;

    // catching errors with inputs to make sure only valid arguments are submitted to our functions
    Task(const string& n, int t, int d, int u): name(n), estTime(t), difficulty(d), urgency(u) {
         if (t < 1 || t > 5) {
            throw invalid_argument("Time has to be between 1 and 5.");
         }

         if (d < 1 || d > 5) {
            throw invalid_argument("Difficulty has to be between 1 and 5.");
         }

         if (u < 5 || u > 10) {
            throw invalid_argument("Urgency has to be between 5 and 10.");
         }

         score = estTime + difficulty + urgency;
    }

    // add a child node to the tasks in the N-ary tree
    void addSubtask(const Task& subtask) {
        subtasks.push_back(subtask);
    }

    //post-order traversal: calculates the total estimated time including all the subtasks
    int getTotalTreeTime() const {
        int total = estTime;
        for (const auto& child : subtasks) {
            total += child.getTotalTreeTime();
        }
        return total;
    }

    // pre-order traversal: prints the task and subtask heiarchy with indents 
    void printTree(int depth = 0) const {
        for (int i = 0; i < depth; i++) {
            cout << "  ";
        }
        if (depth > 0) {
            cout << "|---";
        }
        print();
        cout << "\n";

        for (const auto& child : subtasks) {
            child.printTree(depth + 1);
        }
    }

    // print function for each task 
    void print() const {
         cout << "\"" << name << "\" (Score: " << score << " | Time: " << estTime 
         << ", Difficulty: " << difficulty << ", Urgency: " << urgency << ")";
    }
};

class PriorityToDoManager{
private: 
    //Data structure #1: stack for all tasks, highest score on top
    stack<Task> executionStack;
    //Data structure #2: max heap to track unique priority scores
    priority_queue<int> maxHeap;
    //Data structure #3: hash map to group tasks by score to detect ties 
    unordered_map<int, vector <Task>>  scoreGroups; 
    //Data structure #4: queue to log the completed tasks from first to last
    queue<Task> completedHistory;

    // an overall lookup table of all the registered tasks by name vs by score 
    unordered_map<string, Task> allTasks;

    // AI disclosure. We havent coded graphs before so we got some help.
    // Data structure #6: Directed Acyclic Graph (DAG) for task prerequisites
    unordered_map(string, vector<string>> adjList;
    unordered_map<string, int> inDegree;

    // helper function: depth-first-search(DFS) to make sure B stays a pre req for A 
    // and not the other way around
    bool createsCycle(const string& current, const string& target, unordered_set<string>& visited) const {
        // if a path exists, then we return true which signals addDependency 
        // to throw an exception and reject the edge
        if (current == target) {
            return true;
        }
        // mark the node as visited 
        visited.insert(current);

        // if current has at least one task that depends on it, then return false
        auto it = adjList.find(current);
        if (it != adjList.end()) {
            // if any branch finds target and returns true, then true will 
            // auomatically go to the top of the recusrion stack
            for (const string& neighbor : it -> second) {
                if (visited.find(neighbor) == visited.end()) {
                    if (createsCycle(neighbor, target, visited)) {
                        return true;
                    }
                }
            }
        }
        // if target is not found, then this branch is safe, and we return false 
        return false;
    }

    // makes sure that is we have duplicate scores, each active score will
    // be in the maxHeap only once while scoreGroups holds the actual list of tied tasks
    void enqueueAvailableTask(const Task& task) {
        // if this score has not been seen yet in the hash map 
        // OR a task needs to be pushed back onto maxHeap because it got popped earlier but 
        // recently unlocked due to a prerequisite being fulfilled
        if (scoreGroups.find(task.score) == scoreGroups.end() ||
            scoreGroups[task.score].empty()) {
            // then we add the score to the heap once
            maxHeap.push(task.score);
        }
        // appends the task to the vector for its score in the hash map
        scoreGroups[task.score].push_back(task):
    }

public: 
    void addTask(const Task& task){
        if (allTasks.find(task.name_ != allTasks.end() {
            throw invalid_argument("Task with this name already exists: " + task.name);
        }
        allTasks.emplace(task.name, task);
        inDegree[task.name] = 0;

        // reguser subtasks into the tree as prereqs for the parent task
        for (const auto& sub: task,subtasks) {
            if (allTasks.find(sub.name) == allTasks.end()) {
                addTask(sub);
            }
            addDependency(sub.name, task.name);
        }
    }

    // add a directed edge: prereqName -> dependentName
    void addDependency(const string& prereqName, const string& dependentName) {
        if (allTasks.find(prereqName) == allTasks.end() ||
            allTasks.find(dependentName) == allTasks.end()) {
            throw invalid_argument("Both tasks must exist before creating a dependency!!");
        }  
        if (prereqName == dependentName) {
           throw incalid_argument("A task can't depend on itself dummy.");
        }

        unordered_set<string> visited;
        if (createsCycle(dependentName, prereqName, visited)) {
            throw invalid_argument("2 way relationship detected between \"" + prereqName +
                                   "\" and \"" + dependentName + "\".");
        }

        adjList[prereqName].push_back(dependentName);
        inDegree[dependentName]++;
    }


    //topological sort, max-heap, and a hash map that breaks ties 
    void buildStack(bool interactiveTies = false) {
        // clears any items from the execution stack 
        while (!executionStack.empty()) {
            executionStack.pop();
        }
        while (!maxHeap.empty()) {
            maxHeap.pop();
        }
        scoreGroups.clear();

        // work on a copy of inDegree so the og graph stays intact for future rebuilds
        unordered_map<string, int> cirrentInDegree = inDegree;

        // start the heap and hash map only with tasks that have 0 unmet prereqs
        for (const auto& pair : allTasks) {
            const string& taskname = pair.first;
            if (currentInDegree[taskName] == 0) {
                enqueueAvailableTask(pair.second);
            }
        }

        // store the tasks in the order they should be executed
        vector<Task> orderedExecution;

        // recursively pick the highest-scoring unlocked group from the maxHeap
        while (!maxHeap.empty()) {
            int topScore = maxHeap.top();
            maxheap.pop();

            // guard against stale score entries if a bucket was already emptied
            if (scoreGroups[topScore].emptu()) {
                continue;
            }

            // pull all unlocked tasks that share the highest score 
            vector<Task> tiedTasks = scoreGroups[topScore];
            scoreGroups[topScore].clear();

            vector<Task> resolvedBatch;

            //check if multiple unlocked tasks tied on this score 
            if (tiedTasks.size() > 1) {
                cout << "\n[TIE: You have unlocked tasks with the same priority - Score " 
                     << topScore << "]:\n";
                for (size_t i = 0; i < tiedTasks.size(); i++) {
                    cout << "  " << (i + 1) << ". ";
                    tiedTasks[i].print();
                    cout << "\n";
                }
            // let the user pick which tied task should go first if interactiveTies is on
            if (interactiveTies) {
                int choice = 0;
                cout << "Enter the number of the task you want to do first (1-" << tiedTasks.size()
                     << "): ";
                while (!(cin >> choice) || choice < 1 ||
                       choice > static_cast<int>(tiedTasks.size())) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice. Enter 1-" << tiedTasks.size() << ": ";
                }
                // put the chosen task first, then append the rest of the tied tasks
                resolvedBatch.push_back(tiedTasks[choice - 1]);
                tiedTasks.erase(tiedTasks.begin() + (choice - 1));
            } else {
                cout << " -> Keeping the default order(equal priority of completion.\n";
            }
        }
        for (const auto& t : tiedTasks) {
            resolvedBatch.push_back(t);
        }

        // schedule each task in this batck and unlock the grpah neighbors
        for (const Task& scheduled : resolvedBatch) {
            orderedExecution.push_back(scheduled);

            // decrement inDegree for every task that was waiting on 'scheduled'
            for (const string& dependentName : adjList[scheduled.name]) {
                currentInDegree[depenentName]--;
                // if all prerews for depenentName are fufilled, we can unlock it
                if (currentInDegree[depenentName] == 0) {
                    enqueueAVailableTask(allTasks.at(dependentName));
                }
            }
        }

        // push onto executionStack in reverse order so that the first stack sits on top (LIFO)
        for (auto it = orderedExecution.rbegin(); it != orderedExecution.rend(); i++) {
            executionStack.push(*it);
        }
    }
            

// check if we have tasks left to score and sort
bool hasTasks() const {
    return !executionStack.empty();
}

// returns true if no tasks have been added to the manager yet
bool isEmptyRegistry() const {
    return allTasks.empty();
}
        
// peek to see if we have another task and if not we throw a runtime error 
Task peekNextTask() const {
    if (executionStack.empty()) {
       throw runtime_error("Empty Stack.");
    }
    return executionStack.top();
}

Task completeTopTask() {
    if (executionStack.empty()) {
       throw runtime_error("All tasks are done! Good job :)");
    }
    // assign topTask to the top most element of the stack and pop to get the next one
    Task topTask = executionStack.top();
    executionStack.pop();

    // record the finished task into our queue 
    completedHistory.push(topTask);

    cout << "Completed from the top of the stack going down: ";
    topTask.print();
    cout << "\n";
    return topTask;
}

// get the count for the completed number of tasks
size_t getCompletedCount() const {
    return completedHistory.size();
}

// ------------------------------START FROM HERE -----------------------------
        
// print out the completed history for the visual learners and such 
void printCompletedHistory() const {
    cout << "\n--- Completed Task History (first to last) ---\n";
    if (completedHistory.empty()) {
       cout << "You haven't gotten anything done yet babe.\n";
       return;
    }

    // make sure to make a temp copy so if we print it won't empty the stored queue 
    queue<Task> tempQ = completedHistory;
    int step = 1;
    while(!tempQ.empty()) {
       cout << step++ << ". ";
       tempQ.front().print();
       cout << "\n";
       tempQ.pop();
    }
  }
};

// Unit testing!!!
void testing() {
    cout << "--- Running the edge case tests ---\n";
    // default constructor 
    PriorityToDoManager manager;

    // testing valid inputs 
    bool caughtInvalid = false;
    try {
        Task invalid("Invalid Task", 8, 3, 6);
    } catch (const invalid_argument&) {
         caughtInvalid = true;
    }
    // assert() will evaluate the bool inside the parentheses 
    assert(caughtInvalid && "Should be rejecting if time > 5");
    cout << "Test 1 has passed!! Our input bounds are enforced correctly :) \n";

    // now tests 2 and 3 that cover duplicate scoring values, scoring in general, and stack ordering(LIFO)
    // the order is name, time, difficulty, then urgency 
    Task task1("Water plants", 1, 1, 5 );
    Task task2("Cook pancit with partner<3", 3, 3, 10);
    Task task3("Build set for tech", 5, 4, 7);
    Task task4("Clean apartment", 3, 1, 9); // 13

    // now add the tasks 
    manager.addTask(task1);
    manager.addTask(task2);
    manager.addTask(task3);
    manager.addTask(task4);

    // add all the tasks to manager and organize them onto the executionStack
    manager.buildStack(false);

    assert(manager.peekNextTask().score == 16);
    // verifies that during our testing, no tasks were marked 
    // completed right after the execution stack was built
    assert(manager.getCompletedCount() == 0);

    // now execute the tasks 
    Task first = manager.completeTopTask(); 
    Task second = manager.completeTopTask(); 
    Task third = manager.completeTopTask(); 
    Task fourth = manager.completeTopTask(); 

     assert(first.score == 16 && second.score == 16);
     assert(third.name == "Clean apartment");
     assert(fourth.name == "Water plants");
     assert(!manager.hasTasks());

     // fourth test, testing the completed history queue for fifo 
     assert(manager.getCompletedCount() == 4);
     cout << "Test 2, 3, and 4 passed!! Stack, max-heap, hash map, and history queue are all good!!\n";
}


int main() {
    //running test method first to make sure everything is working 
    testing(); 

    cout << "\n sample run! \n"; 
    PriorityToDoManager mondaytodo;
    mondaytodo.addTask(Task("Study for math final", 5, 5, 9)); //score is 19: tie 
    mondaytodo.addTask(Task("Wash dishes", 2, 1, 5));          // score is 8 
    mondaytodo.addTask(Task("Study for CS final", 5, 5, 9));  // score is 19: tie 
    
    //can switch to true if you want to pick which task goes on top for the tie
    mondaytodo.buildStack(false);

    //showing all tasks up next
    cout << "\n--- adding to your monday todo list :D ---\n";
    while (mondaytodo.hasTasks()) {
        cout << "tasks up next: ";
        mondaytodo.peekNextTask().print();
        cout << "\n";
        mondaytodo.completeTopTask();
    }

    return 0;

}
    
     





