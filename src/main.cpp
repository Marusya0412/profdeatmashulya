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
void addExam() {
    Exam e;
    cout << "\nНазвание экзамена: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, e.name);

    cout << "Дата (ДД.ММ.ГГГГ): ";
    getline(cin, e.date);

    cout << "Сложность (1-5): ";
    cin >> e.difficulty;
    while (e.difficulty < 1 || e.difficulty > 5) {
        cout << "Введите число от 1 до 5: ";
        cin >> e.difficulty;
    }

    cout << "Текущая готовность (%): ";
    cin >> e.readiness;
    while (e.readiness < 0 || e.readiness > 100) {
        cout << "Введите число от 0 до 100: ";
        cin >> e.readiness;
    }

    e.estimatedHours = calculateHours(e.difficulty, e.readiness);
    exams.push_back(e);
    cout << "Экзамен добавлен. Нужно примерно " << e.estimatedHours << " часов.\n";
}
void setDailyHours() {
    cout << "\nСколько часов в день ты можешь учиться? ";
    cin >> dailyHours;
    if (dailyHours < 1) dailyHours = 1;
    cout << "Установлено: " << dailyHours << " ч/день\n";
}

void showExams() {
    if (exams.empty()) {
        cout << "\nСписок экзаменов пуст.\n";
        return;
    }
    cout << "\n=== Твои экзамены ===\n";
    cout << left << setw(20) << "Название"
         << setw(12) << "Дата"
         << setw(10) << "Сложн."
         << setw(12) << "Готовность"
         << "Нужно часов\n";
    cout << string(66, '-') << "\n";
    for (const auto& e : exams) {
        cout << left << setw(20) << e.name
             << setw(12) << e.date
             << setw(10) << e.difficulty
             << setw(12) << (to_string(e.readiness) + "%")
             << e.estimatedHours << "\n";
    }
}

int main() {
    cout << "Планировщик экзаменов" << endl;
    return 0;
}