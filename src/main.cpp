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
    for (size_t i = 0; i < exams.size(); i++) {
        const Exam& e = exams[i];
        cout << (i + 1) << ". " << e.name
             << " | дата: " << e.date
             << " | сложность: " << e.difficulty << "/5"
             << " | готовность: " << e.readiness << "%"
             << " | нужно часов: " << e.estimatedHours << "\n";
    }

}
void showMenu() {
    cout << "\n========== Планировщик экзаменов ==========\n";
    cout << "1. Добавить экзамен\n";
    cout << "2. Указать часы учёбы в день\n";
    cout << "3. Показать все экзамены\n";
    cout << "0. Выход\n";
    cout << "Выбор: ";
}
int main() {
    cout << "Добро пожаловать в планировщик подготовки к экзаменам!\n";

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: addExam(); break;
            case 2: setDailyHours(); break;
            case 3: showExams(); break;
            case 0: cout << "До свидания!\n"; break;
            default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);

    return 0;
}