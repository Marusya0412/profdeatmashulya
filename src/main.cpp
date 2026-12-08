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
    cout << "4. Построить расписание\n"; cout << "7. Обновить готовность\n"; cout  <<  "0. Выход\n"; cout << "6. Что делать сегодня\n";
    cout << "Выбор: ";
}
void buildSchedule() {
    if (exams.empty() || dailyHours == 0) {
        cout << "\nСначала добавь экзамены и укажи часы в день.\n";
        return;
    }

    recalculateAll();
    cout << "\n=== Расписание (ближайшие дни) ===\n";

    vector<Exam> sorted = exams;
    sort(sorted.begin(), sorted.end(), [](const Exam& a, const Exam& b) {
        return a.estimatedHours > b.estimatedHours;
    });

    int day = 1;
    int remainingHours = 0;
    for (auto& e : sorted) remainingHours += e.estimatedHours;

    while (remainingHours > 0 && day <= 14) {
        cout << "День " << day << ": ";
        int hoursLeftToday = dailyHours;
        bool somethingPlanned = false;

        for (auto& e : sorted) {
            if (e.estimatedHours <= 0) continue;
            int take = min(e.estimatedHours, hoursLeftToday);
            if (take > 0) {
                cout << e.name << " " << take << " ч";
                if (hoursLeftToday - take > 0) cout << ", ";
                e.estimatedHours -= take;
                hoursLeftToday -= take;
                remainingHours -= take;
                somethingPlanned = true;
            }
            if (hoursLeftToday <= 0) break;
        }
        if (!somethingPlanned) break;
        cout << "\n";
        day++;
    }
    cout << "\n";
}
void checkEnoughTime() {
    if (exams.empty() || dailyHours == 0) {
        cout << "\nСначала добавь экзамены и укажи часы.\n";
        return;
    }

    recalculateAll();
    cout << "\n=== Хватит ли времени? ===\n";

    int totalNeeded = 0;
    for (const auto& e : exams) totalNeeded += e.estimatedHours;

    int available = dailyHours * 30; // упрощённо: 30 дней до сессии
    cout << "Всего нужно примерно: " << totalNeeded << " часов\n";
    cout << "При " << dailyHours << " ч/день за 30 дней можно выделить: " << available << " часов\n\n";

    if (totalNeeded <= available) {
        cout << "В целом времени хватает.\n";
    } else {
        cout << "Времени не хватает на " << (totalNeeded - available) << " часов.\n";
    }

    cout << "\nПо экзаменам:\n";
    for (const auto& e : exams) {
        cout << "- " << e.name << ": нужно " << e.estimatedHours << " ч";
        if (e.estimatedHours > dailyHours * 10) {
            cout << "  <- может не хватить";
        }
        cout << "\n";
    }
}
void whatToDoToday() {
    if (exams.empty() || dailyHours == 0) {
        cout << "\nСначала добавь экзамены и укажи часы.\n";
        return;
    }

    recalculateAll();
    auto it = max_element(exams.begin(), exams.end(),
        [](const Exam& a, const Exam& b) {
            return a.estimatedHours < b.estimatedHours;
        });

    if (it->estimatedHours <= 0) {
        cout << "\nВсе экзамены уже хорошо подготовлены!\n";
        return;
    }

    int hours = min(dailyHours, it->estimatedHours);
    cout << "\n=== Что делать сегодня ===\n";
    cout << "Рекомендация: " << it->name << " - " << hours << " часов\n";
    cout << "Текущая готовность: " << it->readiness << "%\n";
    cout << "Сложность: " << it->difficulty << "/5\n";
}
void updateProgress() {
    if (exams.empty()) {
        cout << "\nСписок экзаменов пуст.\n";
        return;
    }

    showExams();
    cout << "\nВведите номер экзамена (начиная с 1): ";
    int idx;
    cin >> idx;
    if (idx < 1 || idx > (int)exams.size()) {
        cout << "Неверный номер.\n";
        return;
    }

    Exam& e = exams[idx - 1];
    cout << "Текущая готовность " << e.name << ": " << e.readiness << "%\n";
    cout << "Новая готовность (%): ";
    int newReady;
    cin >> newReady;
    if (newReady < 0) newReady = 0;
    if (newReady > 100) newReady = 100;

    e.readiness = newReady;
    e.estimatedHours = calculateHours(e.difficulty, e.readiness);
    cout << "Обновлено. Теперь нужно примерно " << e.estimatedHours << " часов.\n";
}
int main() {
    cout << "Добро пожаловать в планировщик подготовки к экзаменам!\n";

    int choice;
    do {
        showMenu();
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: addExam(); break;
            case 2: setDailyHours(); break;
            case 3: showExams(); break;
            case 4: buildSchedule(); break; case 5: checkEnoughTime(); break; case 6: whatToDoToday(); break;case 7: updateProgress(); break; case 0: cout << "5. Хватит ли времени?\n"; cout << "До свидания!\n"; break;
            default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);

    return 0;
}