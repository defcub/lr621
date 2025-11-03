#include <iostream> // Додає підтримку стандартного вводу/виводу
#include <string> // Додає підтримку стандартного класу рядків std::string
#include <iomanip> // Додає підтримку маніпуляторів форматування
#include <limits> // Додає підтримку числових меж
#define NOMINMAX // Запобігає конфлікту з макросами min і max
#include <windows.h> // Додає підтримку функцій Windows API
using namespace std; // Дозволяє використовувати стандартні функції без префіксу std::

// Клас Spivrobitnyk для зберігання інформації про співробітника
class Spivrobitnyk {
public:
    // Поля класу
    string FullName;        // ПІБ 
    string Position;        // Посада
    int EmployeeID;         // Табельний номер
    double Salary;          // Базовий оклад
    float BonusRate;        // Коефіцієнт премії
    int ExperienceYears;    // Стаж роботи (в роках)
    char DepartmentCode;    // Код відділу
    bool IsOnVacation;      // Чи у відпустці

    // Конструктор за замовчуванням
    Spivrobitnyk()
        : FullName(""), Position(""), EmployeeID(0), Salary(0.0),
        BonusRate(0.0f), ExperienceYears(0), DepartmentCode('N'),
        IsOnVacation(false) {
        // Ініціалізує всі поля значеннями за замовчуванням
    }

    // Метод для обчислення загальної місячної виплати (оклад + премія)
    double CalculateMonthlyPayout() const {
        if (Salary <= 0) {
            // Генеруємо виняток, якщо розрахунок неможливий
            throw runtime_error("Оклад повинен бути додатним для розрахунку виплати.");
        }
        return Salary + (Salary * BonusRate);
    }
};

// Функція для відображення повідомлення про помилку
void ShowErrorMessage(const string& message) {
    MessageBoxA(NULL, message.c_str(), "Помилка вводу", MB_OK | MB_ICONERROR);
}

// Функція для безпечного вводу цілого числа
int SafeInputInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0) { // Перевіряємо, чи сталася помилка вводу
            cin.clear(); // Очищаємо статус помилки
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
            ShowErrorMessage("Невірний ввід! Введіть коректне додатне ціле число.");
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
            return value; // Повертаємо введене значення
        }
    }
}

// Функція для безпечного вводу числа з плаваючою комою (double)
double SafeInputDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0) { // Перевіряємо, чи сталася помилка вводу
            cin.clear(); // Очищаємо статус помилки
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
            ShowErrorMessage("Невірний ввід! Введіть коректне додатне число.");
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
            return value; // Повертаємо введене значення
        }
    }
}

// Функція для безпечного вводу числа з плаваючою комою (float)
float SafeInputFloat(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ShowErrorMessage("Невірний ввід! Введіть коректне додатне число (напр. 0.2).");
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Функція для безпечного вводу одного символу (char)
char SafeInputChar(const string& prompt) {
    char value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ShowErrorMessage("Невірний ввід! Введіть один символ.");
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return toupper(value);
        }
    }
}

// Функція для безпечного вводу булевого значення (1 або 0)
bool SafeInputBool(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ShowErrorMessage("Невірний ввід! Введіть 1 або 0.");
        }
        else if (value == 1 || value == 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return static_cast<bool>(value); // Повертаємо булеве значення
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ShowErrorMessage("Невірний ввід! Введіть 1 (Так) або 0 (Ні).");
        }
    }
}


int main() {
    // Налаштування консолі для підтримки кирилиці
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Spivrobitnyk employee; // Створюємо об'єкт класу Spivrobitnyk

    cout << "--- ВВЕДІТЬ ДАНІ СПІВРОБІТНИКА ---\n";

    // Введення даних
    cout << " Введіть ПІБ: ";
    getline(cin, employee.FullName);

    cout << " Введіть посаду: ";
    getline(cin, employee.Position);

    employee.EmployeeID = SafeInputInt(" Введіть табельний номер: ");
    employee.Salary = SafeInputDouble(" Введіть базовий оклад (грн): ");
    employee.BonusRate = SafeInputFloat(" Введіть коефіцієнт премії (напр. 0.2): ");
    employee.ExperienceYears = SafeInputInt(" Введіть стаж роботи (повних років): ");
    employee.DepartmentCode = SafeInputChar(" Введіть код відділу (одна літера): ");
    employee.IsOnVacation = SafeInputBool(" Співробітник у відпустці? (1 - Так, 0 - Ні): ");

    // Виведення результатів
    cout << "\n------------------------------------------------\n";
    cout << " ДАНІ ПРО СПІВРОБІТНИКА:\n";
    cout << "------------------------------------------------\n";
    cout << " ПІБ: " << employee.FullName << '\n';
    cout << " Посада: " << employee.Position << '\n';
    cout << " Табельний номер: " << employee.EmployeeID << '\n';
    cout << " Стаж роботи: " << employee.ExperienceYears << " р." << '\n';
    cout << " Відділ: " << employee.DepartmentCode << '\n';
    cout << " У відпустці: " << (employee.IsOnVacation ? "Так" : "Ні") << '\n';

    // Використовуємо fixed та setprecision для грошових значень
    cout << " Оклад: " << fixed << setprecision(2) << employee.Salary << " грн." << '\n';
    cout << " Коеф. премії: " << fixed << setprecision(2) << employee.BonusRate << '\n';

    try {
        // Виведення розрахунку методу з обробкою винятків
        cout << "------------------------------------------------\n";
        cout << " Загальна місячна ви