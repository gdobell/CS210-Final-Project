# include <string>
# include <iostream>
using namespace std;

struct Task {
    string name;
    int estTime;
    int difficulty;
    int urgency;
    int score;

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

    // print function for each task 
    void print() const {
         cout << """ << name << "" (Score: " << score << " | Time: " << estTime 
         << ", Difficulty: " << difficulty << ", Urgency: " << urgency << ")";
    }
};

class PriorityToDoManager{
private: 
    //stack for all tasks, highest score on top
    stack<Task> executionStack;
    // max heap to track unique priority scores
    priority_queue<int> maxHeap;
    //hash map to group tasks by score to detect ties 
    unordered_map<int, vector <Task>>  scoreGroups; 
    // queue to log the completed tasks from first to last
    queue<Task> completedHistory;

public: 
    void addTask(const Task& task){
        //if the score hasn't been seen yet push it to max heap
        if(scoreGroups.find(task.score) == scoreGroups.end()) {
            maxHeap.push(task.score); 
        }
        scoreGroups[task.score].push_back(task); 
    }
    // drains max heap from lowest to highest score to onto the stack, placing highest priority on top 
    void buildStack(bool interactiveTies = false) {
        // clears any items from the execution stack 
        while (!executionStack.empty()) {
            executionStack.pop();
        }

        //drain max heap into temporary vector 
        // get the unique scores from highest to lowest 
        vector<int> sortedScoresDesc;
        priority_queue<int> tempHeap = maxHeap;
        while (!tempHeap.empty()) {
            sortedScoresDesc.push_back(tempHeap.top());
            tempHeap.pop();
        }

        // push onto stack in reverse order (lowest to highest) to place highest score task on top
        //iterate backward through sortedScoresDesc from lowest to highest
        for (auto it = sortedScoresDesc.rbegin(); it != sortedScoresDesc.rend(); ++it) {
            int score = *it;

            //get all tasks that have this specific score
            vector<Task> tiedTasks = scoreGroups[score];

            //check if there are multiple tasks that have a tie in score
            if (tiedTasks.size() > 1) {
                cout << "\n[TIE: You have tasks with same priority  - Score " << score << "]:\n";

                //display numbered list of all tied tasks to user
                for (size_t i = 0; i < tiedTasks.size(); ++i) {
                    cout << "  " << (i + 1) << ". ";
                    tiedTasks[i].print();
                    cout << "\n";
                }

                //if interactiveTies is enabled, the user picks which tied task goes first 
                if (interactiveTies) {
                    int choice = 0;
                    cout << "Enter the number of the task you want to do first(1-"
                              << tiedTasks.size() << "): ";
                    cin >> choice;

                    if (choice >= 1 && choice <= static_cast<int>(tiedTasks.size())) {
                        Task chosen = tiedTasks[choice - 1];
                        tiedTasks.erase(tiedTasks.begin() + (choice - 1));

                        // push remaining tied tasks first, then chosen task on top
                        for (const auto& t : tiedTasks) {
                            executionStack.push(t);
                        }
                        executionStack.push(chosen);
                        continue;
                    }
                } else {
                    cout << "  -> Keeping default order (equal priority of completion).\n";
                }
            }

            // push onto execution stack 
            for (const auto& t : tiedTasks) {
                executionStack.push(t);
            }
        }
    }

// check if we have tasks left to score and sort
bool hasTasks() const {
    return !executionStack.empty();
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
       cout << step++ < ". ";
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
    PriorityTodoManager manager;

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
    Task 


int main() {
    //running test method first to make sure everything is working 
    runTests(); 


    ccout << "\n sample run! \n"; 
    PriorityTodoManager mondaytodo;
    mondaytodo.addTask(Task("Study for math final", 5, 5, 9)) //score is 19
    mondaytodo.addTask(Task("wash dishes", 2, 1, 5));          // score is 8 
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
    
     





