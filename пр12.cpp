#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <algorithm>

using namespace std;

struct Question {
    string text;
    vector<string> options;
    char correct_answer;
};
string playerName = "Игрок";
int questionsCount = 10; 
char interfaceColor = '>';

vector<Question> questions = {
    {"Системный язык программирования?", {"Python", "C#", "Ruby", "C++"}, 'D'},
    {"Какой язык называют языком разметки гипертекста?", {"CSS", "JavaScript", "HTML", "PHP"}, 'C'},
    {"Какой из этих языков компилируемый?", {"Python", "Java", "C++", "Ruby"}, 'C'},
    {"Какая структура данных использует принцип LIFO?", {"Очередь", "Стек", "Массив", "Список"}, 'B'},
    {"Какой оператор используется для динамического выделения памяти в C++?", {"malloc", "new", "alloc", "create"}, 'B'}
};

void clearScreen() {
    for (int i = 0; i < 50; ++i) cout << endl;
}

void showRules() {
    clearScreen();
    cout << "--- ПРАВИЛА ИГРЫ ---" << endl;
    cout << "1. Игрок получает очки за правильный ответ на вопрос." << endl;
    cout << "2. При неправильном ответе игрок теряет жизнь." << endl;
    cout << "3. Игра заканчивается, когда заканчиваются жизни или вопросы." << endl;
    cout << "--------------------" << endl;
    cout << "Нажмите Enter, чтобы вернуться в главное меню...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void showSettings() {
    clearScreen();
    cout << "--- НАСТРОЙКИ ---" << endl;
    cout << "Текущее имя игрока: " << playerName << endl;
    cout << "Введите новое имя: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, playerName);

    cout << "Текущее количество вопросов для игры: " << questionsCount << endl;
    cout << "Выберите количество вопросов (8, 10, 12): ";
    int countChoice;
    cin >> countChoice;
    if (countChoice == 8 || countChoice == 10 || countChoice == 12) {
        questionsCount = countChoice;
    }
    else {
        cout << "Неверный выбор, количество вопросов осталось " << questionsCount << "." << endl;
    }

    cout << "Текущий символ интерфейса (цвет): " << interfaceColor << endl;
    cout << "Введите новый символ интерфейса (например, *, #, $): ";
    char colorChoice;
    cin >> colorChoice;
    interfaceColor = colorChoice;

    cout << "Настройки обновлены." << endl;
    cout << "Нажмите Enter, чтобы вернуться в главное меню...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void startGame() {
    clearScreen();
    int questionsToAsk = min((int)questions.size(), questionsCount);

    cout << "Привет, " << playerName << "! Игра началась!" << endl;
    int score = 0;
    int lives = 3;
    int currentQ = 0;
    char answerInput;
    while (lives > 0 && currentQ < questionsToAsk) {
        cout << "[" << interfaceColor << "] Игрок: " << playerName << " | жизни: " << lives << " | очки: " << score << endl;
        cout << "[" << currentQ + 1 << "] Вопрос: " << questions[currentQ].text << endl;
        cout << "[A] " << questions[currentQ].options[0] << " [B] " << questions[currentQ].options[1] << endl;
        cout << "[C] " << questions[currentQ].options[2] << " [D] " << questions[currentQ].options[3] << endl;
        cout << "[" << interfaceColor << "] Выбрать ответ (A, B, C, D): ";
        cin >> answerInput;

        char upperAnswer = toupper(answerInput);

        if (upperAnswer == questions[currentQ].correct_answer) {
            score += 10;
            cout << "Верно!" << endl;
        }
        else {
            lives--;
            cout << "Неверно. Правильный ответ был: " << questions[currentQ].correct_answer << endl;
        }
        currentQ++;
        cout << "Нажмите Enter для продолжения...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        clearScreen();
    }
    clearScreen();
    cout << "--- ИГРА ОКОНЧЕНА ---" << endl;
    if (lives == 0) {
        cout << "Игрок " << playerName << " потерял все жизни и проиграл." << endl;
    }
    else {
        cout << "Поздравляем, " << playerName << "! Вы завершили викторину!" << endl;
    }
    cout << "Оставшиеся жизни: " << lives << " | Набранные баллы: " << score << endl;
    cout << "Нажмите Enter, чтобы вернуться в главное меню...";
    cin.get();
}

int main() {
    cout << "Добро пожаловать в игру 'Викторина'!" << endl;

    int choice = 0;
    while (choice != 4) {
        clearScreen();
        cout << "--- ГЛАВНОЕ МЕНЮ ---" << endl;
        cout << "1. Начать игру" << endl;
        cout << "2. Настройки" << endl;
        cout << "3. Правила" << endl;
        cout << "4. Выйти" << endl;
        cout << "Выберите пункт меню: ";
        cin >> choice;

        if (choice == 1) {
            startGame();
        }
        else if (choice == 2) {
            showSettings();
        }
        else if (choice == 3) {
            showRules();
        }
        else if (choice == 4) {
            cout << "Выход из приложения. До свидания!" << endl;
        }
        else {
            cout << "Неверный выбор. Попробуйте снова." << endl;
            cout << "Нажмите Enter для продолжения...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }

    return 0;
}
