#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

struct Exam {
    string name;
    string date;          // формат ДД.ММ.ГГГГ
    int difficulty;       // 1-5
    int readiness;        // 0-100 %
    int estimatedHours;   // сколько часов ещё нужно
};

vector<Exam> exams;
int dailyHours = 0;

// часов = (100 - готовность) * сложность / 10
int calculateHours(int difficulty, int readiness) {
    int remaining = 100 - readiness;
    return max(1, (remaining * difficulty) / 10);
}

void recalculateAll() {
    for (auto& e : exams) {
        e.estimatedHours = calculateHours(e.difficulty, e.readiness);
    }
}

int main() {
    cout << "Планировщик экзаменов" << endl;
    return 0;
}