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
    // tracks only the top-level tasks so subtasks don't get printed twice 
    unordered_set<string> rootTasks;

    // AI disclosure. We havent coded graphs before so we got some help.
    // Data structure #6: Directed Acyclic Graph (DAG) for task prerequisites
    unordered_map<string, vector<string>> adjList;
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
        scoreGroups[task.score].push_back(task);
    }

public: 
    void addTask(const Task& task, bool isRoot = true){
        if (allTasks.find(task.name) != allTasks.end()) {
            throw invalid_argument("Task with this name already exists: " + task.name);
        }
        allTasks.emplace(task.name, task);
        inDegree[task.name] = 0;

        if (isRoot) {
            rootTasks.insert(task.name);
        }
        
        //Register subtasks into the tree as prereqs for the parent task
        for (const auto& sub: task.subtasks) {
            if (allTasks.find(sub.name) == allTasks.end()) {
                addTask(sub, false); // false = this is a child node, not a root 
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
           throw invalid_argument("A task can't depend on itself dummy.");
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
        unordered_map<string, int> currentInDegree = inDegree;

        // start the heap and hash map only with tasks that have 0 unmet prereqs
        for (const auto& pair : allTasks) {
            const string& taskName = pair.first;
            if (currentInDegree[taskName] == 0) {
                enqueueAvailableTask(pair.second);
            }
        }

        // store the tasks in the order they should be executed
        vector<Task> orderedExecution;

        // recursively pick the highest-scoring unlocked group from the maxHeap
        while (!maxHeap.empty()) {
            int topScore = maxHeap.top();
            maxHeap.pop();

            // guard against stale score entries if a bucket was already emptied
            if (scoreGroups[topScore].empty()) {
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

        // schedule each task in this batch and unlock the graph neighbors
        for (const Task& scheduled : resolvedBatch) {
            orderedExecution.push_back(scheduled);

            // decrement inDegree for every task that was waiting on 'scheduled'
            for (const string& dependentName : adjList[scheduled.name]) {
                currentInDegree[dependentName]--;
                // if all prereqs for dependentName are fulfilled, we can unlock it
                if (currentInDegree[dependentName] == 0) {
                    enqueueAvailableTask(allTasks.at(dependentName));
                }
            }
          }
        }

        // push onto executionStack in reverse order so that the first stack sits on top (LIFO)
        for (auto it = orderedExecution.rbegin(); it != orderedExecution.rend(); it++) {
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

void printAllRegisteredTrees() const{
    if(allTasks.empty()){
        cout<< "you haven't added any tasks yet! \n";
        return;
    }
    cout << "\n current tasks and subtasks :P\n";
    
        for (const string& rootName : rootTasks) {
            allTasks.at(rootName).printTree();
        }
    }
//prints out all the tasks you've done
    void printCompletedHistory() const {
        cout << "\n All your finished tasks :D good job! \n";
        //checks if the completed history queue is empty 
        if (completedHistory.empty()) {
            cout << "You haven't gotten anything done yet.. lock in\n";
            return;//exit early if no tasks are done
        }
//creates temporary copy of the queue so we dont erase the original history while printing
        queue<Task> tempQ = completedHistory;
        int step = 1;
        // Loop until every item in the temporary queue has been processed
        while (!tempQ.empty()) {
            cout << step++ << ". "; // Print the current step number, then increment it for the next loop
            tempQ.front().print();// Print the details of the task at the front of the queue
            cout << "\n";// Move to a new line
            tempQ.pop();// Remove the printed task from the temporary queue to move to the next one
        }
    }
};

//command line input helpers 
// prompts the user for a number until they enter a valid number within [minVal, maxVal].
int readIntInRange(const string& prompt, int minVal, int maxVal){
    int value; //stores user input 

    //loops until a valid input is recieved and returned 
    while(true){
    cout<< prompt; //display prompt message to user

        //read integer and verify if it falls within the allowed interval 
    if(cin>> value && value >= minVal && value <= maxVal){
        //Clear any leftover characters (like extra spaces at the end)
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value; // the input was valid so we exit the loop and return the number
    }
        cin.clear(); // Reset any error flags on cin (this happens if they typed letters instead of numbers)

        //discard invalid input up to the next newline so it doesn't cause an infinite loop
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        //tells user they have an invalid input before loop repeats
        cout << "Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// asks the user for a line of text until they enter something that's not blank
string readLineTrimmed(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        //skips any leading whitepaces like spaces or tabs
        getline(cin >> ws, line);
        //check the user actually typed in visible characters that arent spaces/enters
        if (!line.empty()) {
            return line;
        }
        //if their input was empty show this
        cout << "Input cannot be empty.\n";
    }
}
// Prompts the user to create a task (and optionally attach subtasks to its N-ary tree)
Task promptTaskFromUser(bool allowSubtasks = true) {
    //everything that is prompted and read in
    string name = readLineTrimmed("Task name: ");
    int t = readIntInRange("Estimated time (1-5): ", 1, 5);
    int d = readIntInRange("Difficulty (1-5): ", 1, 5);
    int u = readIntInRange("Urgency (5-10): ", 5, 10);

    //creats new task based off what they inputted 

    Task newTask(name, t, d, u);

    //adds subtasks if they want 
    if (allowSubtasks) {
        char addSub;
        cout << "Does \"" << name << "\" have smaller subtasks? (y/n): ";
        cin >> addSub;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        while (addSub == 'y' || addSub == 'Y') {
            cout << "\n  --- Entering Subtask for \"" << name << "\" ---\n";
            Task sub = promptTaskFromUser(false);
            newTask.addSubtask(sub);

            cout << "Add another subtask for \"" << name << "\"? (y/n): ";
            cin >> addSub;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return newTask;
}

void runInteractiveCLI() {
    PriorityToDoManager userManager;
    bool stackBuilt = false;

    cout << "\n============================================\n";
    cout << "   Welcome to Your Priority Task Manager!   \n";
    cout << "============================================\n";
    //displays all the menu options
    while (true) {
        cout << "\nChoose an option:\n"
             << "  1. Add a new task (with optional subtasks)\n"
             << "  2. Add a task prerequisite (Task A before Task B)\n"
             << "  3. View current task trees\n"
             << "  4. Build / sort execution stack (with interactive tie-breaker)\n"
             << "  5. Peek next highest-priority task\n"
             << "  6. Complete top task\n"
             << "  7. Complete ALL remaining tasks in order\n"
             << "  8. View completed task history\n"
             << "  0. Exit\n";
        //read a menu number between 0 and 8 using helper function
        int choice = readIntInRange("Enter choice (0-8): ", 0, 8);

        //exit condition with goodbye message
        if (choice == 0) {
            cout << "bye, good luck with your tasks <3\n";
            break;
        }

         // we put task operations in a try-catch block to handle errors better
        try {
            switch (choice) {
                case 1: {// add a new task
                    Task t = promptTaskFromUser(true); //ask user for task details
                    userManager.addTask(t);//save new task to the task manager 
                    stackBuilt = false; // Mark stack as outdated since a new task was added
                    cout << "Added \"" << t.name << "\" successfully! "
                         << "(Total tree time: " << t.getTotalTreeTime() << ")\n";
                    break;
                }
                case 2: {//link two tasks with prerequisite rule 
                    //stop early if there aren't enough tasks to link
                    if (userManager.isEmptyRegistry()) {
                        cout << "Add at least two tasks first.\n";
                        break;
                    }
                    //messages to prompt user to add tasks and creates it
                    string prereq = readLineTrimmed("Enter the (prerequisite) task name you need to do first: ");
                    string dependent = readLineTrimmed("Enter the (dependent) task name is unlocked after: ");
                    userManager.addDependency(prereq, dependent); 
                    stackBuilt = false;
                    cout << "Dependency task added: \"" << prereq << "\" -> \"" << dependent << "\"\n";
                    break;
                }
                case 3: {//view current task trees with our print function 
                    userManager.printAllRegisteredTrees();
                    break;
                }
                case 4: {//Build / sort execution stack (with interactive tie-breaker)
                    //checks if there are tasks inputted already 
                    if (userManager.isEmptyRegistry()) {
                        cout << "No tasks to sort yet. Add tasks first!\n";
                        break;
                    }
                    //builds execution stack
                    userManager.buildStack(true);
                    stackBuilt = true;
                    cout << "Execution stack built! Top task is ready.\n";
                    break;
                }
                
                case 5: {//Peek next highest-priority task
                    if (!stackBuilt) {//we need a stack to do peek function
                        cout << "Building stack first...\n"; 
                        userManager.buildStack(true);
                        stackBuilt = true;
                    }
                    cout << "Next up: ";
                    userManager.peekNextTask().print();
                    cout << "\n";
                    break;
                }
                case 6: {//Complete top task
                    if (!stackBuilt) { //need to build stack to to take top priority task off
                        cout << "Building stack first...\n";
                        userManager.buildStack(true);
                        stackBuilt = true;
                    }
                    userManager.completeTopTask();
                    break;
                }
                case 7: {//Complete ALL remaining tasks in order
                    if (!stackBuilt) { //need stack for this function
                        userManager.buildStack(true);
                        stackBuilt = true;
                    }
                    cout << "\n--- Completing All Tasks in Priority Order ---\n";
                    while (userManager.hasTasks()) {//while there are still tasks in the stack
                        userManager.completeTopTask(); //take off top task until there are no more tasks
                    }
                    break;
                }
                case 8: {//View completed task history
                    userManager.printCompletedHistory();//use print function
                    break;
                }
            }
            //error if they input a number that is not any of the above 
        } catch (const exception& e) {
            cout << "[Error]: " << e.what() << "\n";
        }
    }
}

// now begins the unit testing 
void testing() {
    cout << "---Running the edge case tests---\n";
    PriorityToDoManager manager;

    // Test #1: input validation
    bool caughtInvalid = false;
    try {
        Task invalid("Invalid Task", 6, 3, 7);
    } catch (const invalid_argument&) {
        caughtInvalid = true;
    }
    assert(caughtInvalid && "Should be rejecting if time > 5");
    cout << "Test 1 passed! Our input bounds are enforced correctly.\n";

    // Tests #2-4: duplicate scores, LIFO stack, and history queue order(FIFO)
    Task task1("Water plants", 1, 1, 5);   //7
    Task task2("Cook pancit with partner<3", 3, 3, 10); // 16
    Task task3("Build set for tech", 5, 4, 7);  // 16
    Task task4("Clean apartment", 3, 1, 9);  // 13

    manager.addTask(task1);
    manager.addTask(task2);
    manager.addTask(task3);
    manager.addTask(task4);

    manager.buildStack(false);

    assert(manager.peekNextTask().score == 16);
    assert(manager.getCompletedCount() == 0);

    Task first = manager.completeTopTask();
    Task second = manager.completeTopTask();
    Task third = manager.completeTopTask();
    Task fourth = manager.completeTopTask();

    assert(first.score == 16 && second.score == 16);
    assert(third.name == "Clean apartment");
    assert(fourth.name == "Water plants");
    assert(!manager.hasTasks());
    assert(manager.getCompletedCount() == 4);
    cout << "Tests 2, 3, and 4 passed! Stack, max-heap, hash map, and history queue all work!\n";

    // Test #5: Graph overrides raw score
    PriorityToDoManager depManager;
    Task lowScorePrereq("Write essay rough draft", 2, 2, 5); // 9
    Task highScoreDependent("Submit final essay", 5, 5, 10);  // 20

    depManager.addTask(lowScorePrereq);
    depManager.addTask(highScoreDependent);
    depManager.addDependency("Write essay rough draft", "Submit final essay");

    depManager.buildStack(false);
    assert(depManager.peekNextTask().name == "Write essay rough draft");
    depManager.completeTopTask();
    assert(depManager.peekNextTask().name == "Submit final essay");
    cout << "Test #5 passed! Our graph's topological sort handles prereqs correctly.\n";

    // Test #6: Graph 2 way detection
    bool caughtTwoWay = false;
    try {
        depManager.addDependency("Submit final essay", "Write essay rough draft");
    } catch (const invalid_argument&) {
        caughtTwoWay = true;
    }
    assert(caughtTwoWay && "It should reject 2 way relationships");
    cout << "Test #6 passed!! Our graph detection prevents 2-way relationships.\n";

    // Test #7: N-ary Subtask Tree traversal and auto prerews linking
    PriorityToDoManager treeManager;
    Task finalsProject("Study for CS210 final", 1, 5, 10);  // 16
    finalsProject.addSubtask(Task("Review Trees, Graphs, and Algorithms", 4, 5, 8)); // 17
    finalsProject.addSubtask(Task("Make cheat sheets", 3, 5, 7)); // 15
    finalsProject.addSubtask(Task("Take practice test", 4, 4, 8)); // 16

    assert(finalsProject.getTotalTreeTime() == 12);
    treeManager.addTask(finalsProject);
    treeManager.buildStack(false);

    assert(treeManager.completeTopTask().name == "Review Trees, Graphs, and Algorithms");
    assert(treeManager.completeTopTask().name == "Take practice test");
    assert(treeManager.completeTopTask().name == "Make cheat sheets");
    assert(treeManager.completeTopTask().name == "Study for CS210 final");
    cout << "Test #7 passed!! N-ary subtask tree calculates time correctly and schedules the subtasks before the main task.\n";
}

// finally, the main method!
int main() {
    // run the automated assertions first for testing
    testing();

    // launch the command-line interface for user input
    runInteractiveCLI();

    return 0;
}

