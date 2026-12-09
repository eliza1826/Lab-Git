#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <algorithm> // Підключено для використання min та max при пошуку крайніх значень

using namespace std;

void checkValidInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw "Incorrect input!";
    }
}

void checkValidParams(int n) {
    if (n < 4) {
        throw "Input correct data";
    }
}

double calculate(int n, double x) {
    if (x < 0.0) {
        double prod = 1.0;
        for (int j = 2; j <= n - 2; ++j) {
            prod *= (j + 1);
        }
        return prod;
    }

    double sum = 0.0;
    for (int i = 0; i <= n - 1; ++i) {
        double prod = 1.0;
        for (int j = 0; j <= n - 1; ++j) {
            prod *= (x + i + static_cast<double>(j) * j);
        }
        sum += prod;
    }
    return sum;
}

#ifndef RUN_UNIT_TESTS
int main() {
    setlocale(LC_ALL, "");

    try {
        int n;
        double a, b, h;
        char saveChoice;

        cout << "Введіть n (>= 4): ";
        cin >> n;
        checkValidInput();
        checkValidParams(n);

        cout << "Введіть a та b (a <= b): ";
        cin >> a >> b;
        checkValidInput();
        if (a > b) {
            throw "Input correct data";
        }

        cout << "Введіть крок h (> 0): ";
        cin >> h;
        checkValidInput();
        if (h <= 0.0) {
            throw "Input correct data";
        }

        // Змінено формат збереження на CSV замість звичайного текстового файлу
        cout << "Зберегти результати у results.csv? (y/n): ";
        cin >> saveChoice;

        ofstream fout;
        bool toFile = (saveChoice == 'y' || saveChoice == 'Y');
        if (toFile) {
            // Запис ведеться у файл results.csv з оформленням заголовка стовпців
            fout.open("results.csv");
            if (!fout.is_open()) {
                cout << "Не вдалося відкрити results.csv\n";
                toFile = false;
            } else {
                fout << "x;y\n";
            }
        }

        cout << fixed << setprecision(4);
        if (toFile) fout << fixed << setprecision(4);

        // Додано змінні для збору статистики по інтервалу: кількість точок, мінімум і максимум y
        int count = 0;
        double minY = 0.0;
        double maxY = 0.0;

        const double eps = 1e-9;
        for (double x = a; x <= b + eps; x += h) {
            double curX = (x > b) ? b : x;
            double y = calculate(n, curX);

            // Оновлення статистики під час проходження кожної точки інтервалу
            if (count == 0) {
                minY = y;
                maxY = y;
            } else {
                minY = min(minY, y);
                maxY = max(maxY, y);
            }
            ++count;

            cout << "x = " << setw(8) << curX << " | y = " << y << "\n";
            if (toFile) {
                // Рядок записується у табличному форматі з роздільником крапка з комою
                fout << curX << ";" << y << "\n";
            }
        }

        // Вивід підсумкової статистики в консоль після завершення обчислень на інтервалі
        cout << "\n--- Статистика ---\n";
        cout << "Кількість точок: " << count << "\n";
        cout << "Мінімальне y: " << minY << "\n";
        cout << "Максимальне y: " << maxY << "\n";

        if (toFile) {
            // Додавання підсумкової статистики в кінець CSV-файлу
            fout << "\nКількість точок;" << count << "\n";
            fout << "Мінімальне y;" << minY << "\n";
            fout << "Максимальне y;" << maxY << "\n";
            fout.close();
        }
    }
    catch (const char* ex) {
        cout << "Помилка: " << ex << endl;
        return -1;
    }
    catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
}
#endif