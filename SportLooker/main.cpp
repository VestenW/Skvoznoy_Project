#include <iostream>
#include <string>
#include <limits>
#include <Windows.h> // для кирилицы

using namespace std;

const int MAX_SPORTSMEN = 100;
const int RESULT_COUNT = 3;

struct Sportsman
{
    string fullName;
    string sport;
    int age;
    double weight;
    double height;
};

// Читает целое число и повторяет ввод при ошибке.
int readInt(const string &hint)
{
    int value;

    while (true)
    {
        cout << hint;
        cin >> value;

        if (!cin.fail())
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Ошибка: введите целое число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Читает число с дробной частью и проверяет его.
double readDouble(const string &hint)
{
    double value;

    while (true)
    {
        cout << hint;
        cin >> value;

        if (!cin.fail())
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Ошибка: введите число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Читает непустую строку.
string readText(const string &hint)
{
    string text;

    while (true)
    {
        cout << hint;
        getline(cin, text);

        if (!text.empty())
        {
            return text;
        }

        cout << "Поле не должно быть пустым.\n";
    }
}

void addSportsman(
    Sportsman sportsmen[],
    int &count,
    double results[][RESULT_COUNT])
{
    if (count >= MAX_SPORTSMEN)
    {
        cout << "Достигнут лимит спортсменов.\n";
        return;
    }

    Sportsman newSportsman;

    newSportsman.fullName = readText("ФИО: ");
    newSportsman.sport = readText("Вид спорта: ");

    do
    {
        newSportsman.age = readInt("Возраст: ");
        if (newSportsman.age <= 0)
        {
            cout << "Возраст должен быть положительным.\n";
        }
    } while (newSportsman.age <= 0);

    do
    {
        newSportsman.weight = readDouble("Вес (кг): ");
        if (newSportsman.weight <= 0)
        {
            cout << "Вес должен быть положительным.\n";
        }
    } while (newSportsman.weight <= 0);

    do
    {
        newSportsman.height = readDouble("Рост (м): ");
        if (newSportsman.height <= 0)
        {
            cout << "Рост должен быть положительным.\n";
        }
    } while (newSportsman.height <= 0);

    sportsmen[count] = newSportsman;

    // 0 означает, что результат пока не внесён.
    for (int i = 0; i < RESULT_COUNT; i++)
    {
        results[count][i] = 0;
    }

    count++;
    cout << "Спортсмен добавлен.\n";
}

void showSportsmen(const Sportsman sportsmen[], int count)
{
    if (count == 0)
    {
        cout << "Список спортсменов пуст.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\nСпортсмен №" << i + 1 << '\n'
             << "ФИО: " << sportsmen[i].fullName << '\n'
             << "Вид спорта: " << sportsmen[i].sport << '\n'
             << "Возраст: " << sportsmen[i].age << '\n'
             << "Вес: " << sportsmen[i].weight << " кг\n"
             << "Рост: " << sportsmen[i].height << " м\n";
    }
}

// Возвращает указатель на первого спортсмена,
// в чьём ФИО или виде спорта есть введённая строка.
Sportsman *findSportsman(
    Sportsman sportsmen[],
    int count,
    const string &query)
{
    for (int i = 0; i < count; i++)
    {
        if (sportsmen[i].fullName.find(query) != string::npos ||
            sportsmen[i].sport.find(query) != string::npos)
        {
            return &sportsmen[i];
        }
    }

    return nullptr;
}

void searchSportsman(Sportsman sportsmen[], int count)
{
    if (count == 0)
    {
        cout << "Список спортсменов пуст.\n";
        return;
    }

    string query = readText("Введите часть ФИО или название вида спорта: ");
    Sportsman *found = findSportsman(sportsmen, count, query);

    if (found == nullptr)
    {
        cout << "Спортсмен не найден.\n";
        return;
    }

    cout << "\nНайден спортсмен:\n"
         << "ФИО: " << found->fullName << '\n'
         << "Вид спорта: " << found->sport << '\n'
         << "Возраст: " << found->age << '\n'
         << "Вес: " << found->weight << " кг\n"
         << "Рост: " << found->height << " м\n";
}

void enterResults(
    Sportsman sportsmen[],
    int count,
    double results[][RESULT_COUNT])
{
    if (count == 0)
    {
        cout << "Сначала добавьте спортсмена.\n";
        return;
    }

    showSportsmen(sportsmen, count);

    int number = readInt("\nВведите номер спортсмена из списка: ");
    if (number < 1 || number > count)
    {
        cout << "Такого номера нет.\n";
        return;
    }

    int index = number - 1;

    cout << "Введите результаты для " << sportsmen[index].fullName << ":\n";

    for (int i = 0; i < RESULT_COUNT; i++)
    {
        do
        {
            if (i == 0)
            {
                results[index][i] = readDouble("Скорость (км/ч): ");
            }
            else if (i == 1)
            {
                results[index][i] = readDouble("Сила (баллы): ");
            }
            else
            {
                results[index][i] = readDouble("Выносливость (баллы): ");
            }

            if (results[index][i] < 0)
            {
                cout << "Результат не может быть отрицательным.\n";
            }
        } while (results[index][i] < 0);
    }

    cout << "Результаты сохранены до завершения программы.\n";
}

void showStatistics(
    const Sportsman sportsmen[],
    int count,
    const double results[][RESULT_COUNT])
{
    if (count == 0)
    {
        cout << "Список спортсменов пуст.\n";
        return;
    }

    showSportsmen(sportsmen, count);

    int number = readInt("\nВведите номер спортсмена для статистики: ");
    if (number < 1 || number > count)
    {
        cout << "Такого номера нет.\n";
        return;
    }

    int index = number - 1;

    if (results[index][0] == 0 &&
        results[index][1] == 0 &&
        results[index][2] == 0)
    {
        cout << "Для этого спортсмена результаты ещё не внесены.\n";
        return;
    }

    double rating =
        (results[index][0] + results[index][1] + results[index][2]) / 3.0;

    cout << "\nСтатистика спортсмена: " << sportsmen[index].fullName << '\n'
         << "Скорость: " << results[index][0] << '\n'
         << "Сила: " << results[index][1] << '\n'
         << "Выносливость: " << results[index][2] << '\n'
         << "Средний рейтинг: " << rating << '\n';
}

int main()
{

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Sportsman sportsmen[MAX_SPORTSMEN];
    double results[MAX_SPORTSMEN][RESULT_COUNT] = {};
    int count = 0;
    int choice;

    cout << "Система управления спортивным клубом\n";

    do
    {
        cout << "\n--- Меню ---\n"
             << "1. Добавить спортсмена\n"
             << "2. Показать всех спортсменов\n"
             << "3. Найти спортсмена\n"
             << "4. Ввести результаты тренировки\n"
             << "5. Показать статистику и рейтинг\n"
             << "0. Выход\n";

        choice = readInt("Выберите пункт: ");

        switch (choice)
        {
        case 1:
            addSportsman(sportsmen, count, results);
            break;
        case 2:
            showSportsmen(sportsmen, count);
            break;
        case 3:
            searchSportsman(sportsmen, count);
            break;
        case 4:
            enterResults(sportsmen, count, results);
            break;
        case 5:
            showStatistics(sportsmen, count, results);
            break;
        case 0:
            cout << "Программа завершена.\n";
            break;
        default:
            cout << "Такого пункта меню нет.\n";
        }
    } while (choice != 0);

    return 0;
}