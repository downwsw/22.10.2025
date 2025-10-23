#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <Windows.h>

using namespace std;

// Клас для роботи з файловими потоками та статистикою
class GameStatistics {
private:
    string filename;

public:
    GameStatistics(string fname) : filename(fname) {}

    // Метод для збереження результату гри у файл
    void saveGame(int attempts, int number) {
        ofstream outFile;
        outFile.open(filename.c_str(), ios::app);
        if (outFile.is_open()) {
            time_t now = time(0);
            char dt[26];
            ctime_s(dt, sizeof(dt), &now);
            outFile << "Дата: " << dt;
            outFile << "Загадане число: " << number << endl;
            outFile << "Кiлькiсть спроб: " << attempts << endl;
            outFile << "------------------------" << endl;
            outFile.close();
        }
        else {
            cout << "Помилка вiдкриття файлу для запису!" << endl;
        }
    }

    // Метод для відображення статистики
    void showStatistics() {
        ifstream inFile;
        inFile.open(filename.c_str());
        if (inFile.is_open()) {
            string line;
            cout << "\n===== СТАТИСТИКА ПОПЕРЕДНIХ IГОР =====" << endl;
            while (getline(inFile, line)) {
                cout << line << endl;
            }
            inFile.close();
        }
        else {
            cout << "Файл статистики порожнiй або не iснує." << endl;
        }
    }
};

// Клас для самої гри
class GuessNumberGame {
private:
    int secretNumber;
    int attempts;
    GameStatistics stats;

public:
    GuessNumberGame() : stats("game_statistics.txt") {
        srand(static_cast<unsigned int>(time(0)));
        attempts = 0;
        secretNumber = 0;
    }

    // Генерація випадкового числа
    void generateNumber() {
        secretNumber = rand() % 500 + 1;
        attempts = 0;
    }

    // Основна логіка гри
    void play() {
        generateNumber();
        int guess;

        cout << "\n===== ГРА 'ВГАДАЙ ЧИСЛО' =====" << endl;
        cout << "Я загадав число вiд 1 до 500. Спробуй вгадати!" << endl;

        while (true) {
            cout << "\nВведи своє число: ";
            cin >> guess;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Помилка! Введи цiле число." << endl;
                continue;
            }

            attempts++;

            if (guess < secretNumber) {
                cout << "Загадане число бiльше!" << endl;
            }
            else if (guess > secretNumber) {
                cout << "Загадане число менше!" << endl;
            }
            else {
                cout << "\nВiтаю! Ти вгадав число " << secretNumber << "!" << endl;
                cout << "Кiлькiсть спроб: " << attempts << endl;
                stats.saveGame(attempts, secretNumber);
                break;
            }
        }
    }

    // Показати статистику
    void viewStatistics() {
        stats.showStatistics();
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    GuessNumberGame game;
    int choice;

    while (true) {
        cout << "\n===== МЕНЮ =====" << endl;
        cout << "1. Грати" << endl;
        cout << "2. Переглянути статистику" << endl;
        cout << "3. Вийти" << endl;
        cout << "Твiй вибiр: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Невiрний вибiр. Спробуй ще раз." << endl;
            continue;
        }

        switch (choice) {
        case 1:
            game.play();
            break;
        case 2:
            game.viewStatistics();
            break;
        case 3:
            cout << "Дякую за гру! До побачення!" << endl;
            return 0;
        default:
            cout << "Невiрний вибiр. Спробуй ще раз." << endl;
        }
    }

    return 0;
}