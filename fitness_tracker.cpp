#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Exercise {
    string name;
    int duration; // in minutes
    double calories;

public:
    Exercise(string n, int d) {
        name = n;
        duration = d;
        calories = duration * 5; // simple calories calculation
    }

    void display() {
        cout << "Exercise: " << name
             << " | Duration: " << duration
             << " mins | Calories: " << calories << " kcal" << endl;
    }

    double getCalories() { return calories; }
    string getName() { return name; }
    int getDuration() { return duration; }
};

class User {
    string name;
    int age;
    double weight;

public:
    User(string n, int a, double w) {
        name = n;
        age = a;
        weight = w;
    }

    void display() {
        cout << "User: " << name
             << " | Age: " << age
             << " | Weight: " << weight << " kg" << endl;
    }

    string getName() { return name; }
};

class WorkoutPlan {
    User user;
    vector<Exercise> exercises;

public:
    WorkoutPlan(User u) : user(u) {}

    void addExercise(Exercise e) {
        exercises.push_back(e);
    }

    void displaySummary() {
        cout << "\n--- Workout Summary ---" << endl;
        user.display();
        double totalCalories = 0;
        for (auto &ex : exercises) {
            ex.display();
            totalCalories += ex.getCalories();
        }
        cout << "Total Calories Burned: " << totalCalories << " kcal" << endl;
    }

    void saveToFile() {
        ofstream file("workout_data.txt", ios::app);
        file << "User: " << user.getName() << endl;
        for (auto &ex : exercises) {
            file << ex.getName() << " - " << ex.getDuration()
                 << " min (" << ex.getCalories() << " kcal)" << endl;
        }
        file << "--------------------------" << endl;
        file.close();
    }
};

int main() {
    string name;
    int age;
    double weight;

    cout << "===== Fitness Tracker =====\n";
    cout << "Enter your name: ";
    getline(cin, name);
    cout << "Enter your age: ";
    cin >> age;
    cout << "Enter your weight (kg): ";
    cin >> weight;

    User u(name, age, weight);
    WorkoutPlan plan(u);

    int n;
    cout << "\nHow many exercises today? ";
    cin >> n;
    cin.ignore(); // clear newline

    for (int i = 0; i < n; i++) {
        string exName;
        int duration;
        cout << "\nEnter exercise name: ";
        getline(cin, exName);
        cout << "Enter duration (min): ";
        cin >> duration;
        cin.ignore();

        Exercise ex(exName, duration);
        plan.addExercise(ex);
    }

    plan.displaySummary();
    plan.saveToFile();

    cout << "\nWorkout data saved successfully to 'workout_data.txt'!\n";
    cout << "===========================\n";

    return 0;
}
