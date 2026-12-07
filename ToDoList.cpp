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
