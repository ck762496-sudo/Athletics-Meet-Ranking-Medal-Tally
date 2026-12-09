
#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <limits>
#include <sstream>
using namespace std;

const int MAX = 20;

// Safe integer input
int readInteger(string message, int minimum, int maximum) {
    string line;
    int value;
    char extra;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);

        if (ss >> value && !(ss >> extra) &&
            value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Invalid input! Please enter a valid number.\n";
    }
}

// Safe text input
string readText(string message) {
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (value.find_first_not_of(" \t") != string::npos)
            return value;

        cout << "This field cannot be empty!\n";
    }
}

// Class 1: Athlete
class Athlete {
public:
    int id;
    string name, college;

    Athlete() {
        id = 0;
    }

    void input() {
        id = readInteger("Enter Athlete ID: ", 1, 999999999);

        name = readText("Enter Athlete Name: ");

        college = readText("Enter College Name: ");
    }
};

// Class 2: EventResult
class EventResult {
public:
    string eventName;
    string eventType;

    EventResult(string name, string type) {
        eventName = name;
        eventType = type;
    }
};

// Class 3: MedalTally
class MedalTally {
public:
    string college;
    int gold, silver, bronze;

    MedalTally() {
        gold = silver = bronze = 0;
    }

    void addMedal(int rank) {
        if (rank == 1) gold++;
        else if (rank == 2) silver++;
        else if (rank == 3) bronze++;
    }

    void display() {
        cout << left << setw(20) << college
             << setw(10) << gold
             << setw(10) << silver
             << setw(10) << bronze
             << gold + silver + bronze << endl;
    }
};

// Function Template: Safe Result Input
template <typename T>
void enterResults(T results[], Athlete athletes[], int n) {
    string line;
    T value;
    char extra;

    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "Enter result for "
                 << athletes[i].name << ": ";

            getline(cin, line);
            stringstream ss(line);

            if (ss >> value && !(ss >> extra) &&
                isfinite((double)value) && value > 0) {
                results[i] = value;
                break;
            }

            cout << "Invalid result! Enter a positive number.\n";
        }
    }
}

// Function Template: Sorting
template <typename T>
void sortResults(T values[], int indices[],
                 int n, bool ascending) {

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            bool swapNeeded;

            if (ascending)
                swapNeeded = values[j] > values[j + 1];
            else
                swapNeeded = values[j] < values[j + 1];

            if (swapNeeded) {
                T temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;

                int t = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = t;
            }
        }
    }
}

// Function Template: Tie Checking
template <typename T>
bool isTie(T a, T b) {
    return fabs((double)a - (double)b) < 0.000001;
}

// Function Template: Process Event
template <typename T>
void processEvent(EventResult event, T results[],
                  Athlete athletes[], int n,
                  MedalTally tally[], int tallyCount,
                  bool ascending) {

    T values[MAX];
    int indices[MAX];

    for (int i = 0; i < n; i++) {
        values[i] = results[i];
        indices[i] = i;
    }

    sortResults(values, indices, n, ascending);

    cout << "\n========================================\n";
    cout << event.eventName << " RESULTS\n";
    cout << "========================================\n";

    cout << left << setw(8) << "Rank"
         << setw(18) << "Name"
         << setw(20) << "College"
         << setw(12) << "Result"
         << "Medal\n";

    int previousRank = 0;

    for (int i = 0; i < n; i++) {

        int rank;

        if (i > 0 && isTie(values[i], values[i - 1]))
            rank = previousRank;
        else
            rank = i + 1;

        previousRank = rank;

        string medal = "No Medal";

        if (rank <= 3) {

            if (rank == 1)
                medal = "Gold";
            else if (rank == 2)
                medal = "Silver";
            else
                medal = "Bronze";

            for (int j = 0; j < tallyCount; j++) {
                if (tally[j].college ==
                    athletes[indices[i]].college) {

                    tally[j].addMedal(rank);
                    break;
                }
            }
        }

        cout << left << setw(8) << rank
             << setw(18) << athletes[indices[i]].name
             << setw(20) << athletes[indices[i]].college
             << setw(12) << values[i]
             << medal << endl;
    }
}

// Main Function
int main() {

    Athlete athletes[MAX];
    MedalTally tally[MAX];

    cout << "\n====================================\n";
    cout << " ATHLETICS MEET RANKING SYSTEM\n";
    cout << "====================================\n";

    int n = readInteger(
        "\nEnter number of athletes (1-20): ", 1, MAX
    );

    // Athlete Details
    cout << "\n--- ENTER ATHLETE DETAILS ---\n";

    for (int i = 0; i < n; i++) {
        cout << "\nAthlete " << i + 1 << endl;

        athletes[i].input();

        // Check duplicate ID
        for (int j = 0; j < i; j++) {
            if (athletes[i].id == athletes[j].id) {
                cout << "This ID already exists. Enter again.\n";
                i--;
                break;
            }
        }
    }

    // Unique College List
    int tallyCount = 0;

    for (int i = 0; i < n; i++) {
        bool found = false;

        for (int j = 0; j < tallyCount; j++) {
            if (tally[j].college == athletes[i].college) {
                found = true;
                break;
            }
        }

        if (!found) {
            tally[tallyCount].college = athletes[i].college;
            tallyCount++;
        }
    }

    // Event 1: 100 Meter Race
    EventResult race("100 Meter Race", "Timed");
    float raceResults[MAX];

    cout << "\n--- 100 METER RACE ---\n";
    cout << "Time in seconds (Lower is better)\n";

    enterResults(raceResults, athletes, n);

    processEvent(race, raceResults, athletes, n,
                 tally, tallyCount, true);

    // Event 2: Long Jump
    EventResult jump("Long Jump", "Distance");
    float jumpResults[MAX];

    cout << "\n--- LONG JUMP ---\n";
    cout << "Distance in meters (Higher is better)\n";

    enterResults(jumpResults, athletes, n);

    processEvent(jump, jumpResults, athletes, n,
                 tally, tallyCount, false);

    // Event 3: Shot Put
    EventResult shot("Shot Put", "Distance");
    int shotResults[MAX];

    cout << "\n--- SHOT PUT ---\n";
    cout << "Distance in centimeters (Higher is better)\n";

    enterResults(shotResults, athletes, n);

    processEvent(shot, shotResults, athletes, n,
                 tally, tallyCount, false);

    // Final Medal Tally
    cout << "\n====================================\n";
    cout << "       COLLEGE MEDAL TALLY\n";
    cout << "====================================\n";

    cout << left << setw(20) << "College"
         << setw(10) << "Gold"
         << setw(10) << "Silver"
         << setw(10) << "Bronze"
         << "Total\n";

    for (int i = 0; i < tallyCount; i++) {
        tally[i].display();
    }

    cout << "\nATHLETICS MEET COMPLETED SUCCESSFULLY!\n";

    return 0;
}
