# Архитектура

## Тип приложения
Консольное (CLI)

## Основные сущности
- Exam - структура с полями: name, date, difficulty, readiness, estimatedHours
- dailyHours - глобальная настройка пользователя

## Модули (логически)
1. Ввод данных (addExam, setDailyHours)
2. Расчёт (calculateHours, recalculateAll)
3. Вывод информации (showExams, buildSchedule, checkEnoughTime, whatToDoToday)
4. Обновление прогресса (updateProgress)

## Поток данных
Пользователь -> Меню -> Функции -> Вектор exams -> Вывод на экран

## Выбор технологий
- Язык: C++
- Хранение: в оперативной памяти (вектор)
- Внешние библиотеки не используются