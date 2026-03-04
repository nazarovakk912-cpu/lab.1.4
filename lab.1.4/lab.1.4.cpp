#include <iostream>
#include <string>
#include "IndexEntry.h"

using namespace std;

void showMenu() {
    cout << "\n--- МЕНЮ ПРЕДМЕТНОГО ПОКАЖЧИКА ---\n";
    cout << "1. Додати нове слово в масив (Read)\n";
    cout << "2. Вивести весь покажчик (Display / toString)\n";
    cout << "3. Знайти слово та вивести його сторінки\n";
    cout << "4. Видалити сторінку із заданого слова\n";
    cout << "5. Видалити слово з покажчика повністю\n";
    cout << "6. Демонстрація різних способів створення об'єктів та Init()\n";
    cout << "0. Вихід\n";
    cout << "Ваш вибір: ";
}

int main() {
    // Створюємо МАСИВ ОБ'ЄКТІВ. 
    const int MAX_ENTRIES = 50;
    IndexEntry indexArray[MAX_ENTRIES];
    int entryCount = 0; // Лічильник фактично заповнених слів у покажчику

    int choice = -1;
    // Головний цикл програми, який працює, поки не введуть 0
    while (choice != 0) {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1: {
            // ПЕРЕВІРКА МЕТОДУ Read()
            if (entryCount < MAX_ENTRIES) {
                // Викликаємо метод Read для першого вільного об'єкта в масиві
                indexArray[entryCount].Read();
                entryCount++; // Збільшуємо лічильник слів
                cout << "Додано успішно!\n";
            }
            else {
                cout << "Покажчик заповнений!\n";
            }
            break;
        }
        case 2: {
            // ПЕРЕВІРКА МЕТОДІВ Display() та toString()
            if (entryCount == 0) {
                cout << "Покажчик порожній.\n";
            }
            else {
                // Проходимо циклом по всіх записаних словах
                for (int i = 0; i < entryCount; ++i) {
                    cout << i + 1 << ". ";
                    indexArray[i].Display(); // Об'єкт сам себе виводить
                }
            }
            break;
        }
        case 3: {
            // ПОШУК І ПЕРЕВІРКА МЕТОДІВ ДОСТУПУ
            string searchWord;
            cout << "Введіть слово для пошуку: ";
            cin >> searchWord;
            bool found = false;

            // Лінійний пошук по масиву об'єктів
            for (int i = 0; i < entryCount; ++i) {
                // Використовуємо getWord() для порівняння
                if (indexArray[i].getWord() == searchWord) {
                    cout << "Знайдено: " << indexArray[i].toString() << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Слово не знайдено.\n";
            break;
        }
        case 4: {
            // ПЕРЕВІРКА МЕТОДУ removePage()
            string searchWord;
            cout << "Введіть слово, у якого треба видалити сторінку: ";
            cin >> searchWord;

            for (int i = 0; i < entryCount; ++i) {
                if (indexArray[i].getWord() == searchWord) {
                    int pageToRemove;
                    cout << "Введіть номер сторінки для видалення: ";
                    cin >> pageToRemove;

                    // Намагаємось видалити сторінку. Метод сам перевірить, чи вона там є.
                    if (indexArray[i].removePage(pageToRemove)) {
                        cout << "Сторінку успішно видалено!\n";
                    }
                    else {
                        cout << "Помилка: сторінку не знайдено або невірний номер.\n";
                    }
                    break;
                }
            }
            break;
        }
        case 5: {
            // ВИДАЛЕННЯ ЦІЛОГО ОБ'ЄКТА З МАСИВУ
            string searchWord;
            cout << "Введіть слово для видалення з покажчика: ";
            cin >> searchWord;
            bool deleted = false;

            for (int i = 0; i < entryCount; ++i) {
                if (indexArray[i].getWord() == searchWord) {
                    // Алгоритм видалення елемента з масиву: 
                    // зсуваємо всі наступні елементи на одну позицію вліво, "затираючи" потрібний.
                    for (int j = i; j < entryCount - 1; ++j) {
                        indexArray[j] = indexArray[j + 1];
                    }
                    entryCount--; // Зменшуємо загальну кількість слів
                    deleted = true;
                    cout << "Елемент видалено.\n";
                    break;
                }
            }
            if (!deleted) cout << "Слово не знайдено.\n";
            break;
        }
        case 6: {
            // ПЕРЕВІРКА РІЗНИХ СПОСОБІВ СТВОРЕННЯ ОБ'ЄКТІВ ТА МЕТОДУ Init()
            cout << "\n--- Демонстрація створення об'єктів ---\n";

            // СПОСІБ 1: Статичне створення. 
            // Пам'ять виділяється автоматично в стеку. Знищується автоматично.
            IndexEntry staticObj;
            int pages1[] = { 15, 22, 105 };
            staticObj.Init("Університет", pages1, 3);
            cout << "Статичний об'єкт: " << staticObj.toString() << endl;

            // СПОСІБ 2: Динамічне створення (через вказівник та оператор new).
            // Пам'ять виділяється в купі (heap). Її треба контролювати вручну.
            IndexEntry* dynamicObj = new IndexEntry();
            int pages2[] = { 42, 50 };
            dynamicObj->Init("Алгоритм", pages2, 2);
            cout << "Динамічний об'єкт: " << dynamicObj->toString() << endl;

            delete dynamicObj;
            cout << "Пам'ять від динамічного об'єкта звільнено.\n";
            break;
        }
        case 0:
            cout << "Завершення роботи.\n";
            break;
        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
    return 0;
}