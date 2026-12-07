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
                    std::cout << "  -> Keeping default order (equal priority of completion).\n";
                }
            }

            // push onto execution stack 
            for (const auto& t : tiedTasks) {
                executionStack.push(t);
            }
        }
    }


