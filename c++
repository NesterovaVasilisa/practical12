#include <iostream>
#include <string>

using namespace std;

// Глобальные переменные для настроек
string playerName = "Гость";
int playerLives = 3;
int playerScore = 0;

// Функции для вывода меню и обработки выбора
void showMainMenu();
void showRules();
void showSettings();
void startGame();
void exitGame();

int main() {
    int choice;
    bool running = true;

    while (running) {
        showMainMenu();
        cout << "Выберите пункт меню (1-4): ";
        cin >> choice;

        // Обработка выбора меню
        if (choice == 1) {
            startGame();
        } else if (choice == 2) {
            showSettings();
        } else if (choice == 3) {
            showRules();
        } else if (choice == 4) {
            cout << "Выход из программы. До свидания!" << endl;
            running = false; // Завершаем цикл
        } else {
            cout << "Некорректный ввод. Пожалуйста, выберите число от 1 до 4." << endl;
        }
    }

    return 0;
}

// Функция отображения главного меню
void showMainMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Начать игру" << endl;
    cout << "2. Настройки" << endl;
    cout << "3. Правила" << endl;
    cout << "4. Выйти" << endl;
}

// Функция отображения правил
void showRules() {
    bool inRules = true;
    int choice;
    while (inRules) {
        cout << "\n=== Правила игры ===" << endl;
        cout << "• За правильный ответ вы получаете очки." << endl;
        cout << "• За правильный ответ вы проходите к следующему вопросу." << endl;
        cout << "• За неправильный ответ вы теряете жизнь." << endl;
        cout << "Введите 0, чтобы вернуться в главное меню: ";
        cin >> choice;
        if (choice == 0) {
            inRules = false;
        } else {
            cout << "Некорректный ввод. Пожалуйста, введите 0 для возврата." << endl;
        }
    }
}

// Функция настроек
void showSettings() {
    bool inSettings = true;
    int choice;
    while (inSettings) {
        cout << "\n=== Настройки ===" << endl;
        cout << "1. Редактировать имя игрока (текущие: " << playerName << ")" << endl;
        cout << "2. Установить количество жизней (текущие: " << playerLives << ")" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Выберите пункт: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Введите новое имя игрока: ";
            cin >> ws; // для очистки буфера
            getline(cin, playerName);
            cout << "Имя обновлено." << endl;
        } else if (choice == 2) {
            cout << "Введите количество жизней (1 или более): ";
            cin >> playerLives;
            if (playerLives < 1) {
                cout << "Некорректное значение. Установлено 3 по умолчанию." << endl;
                playerLives = 3;
            }
        } else if (choice == 3) {
            inSettings = false;
        } else {
            cout << "Некорректный выбор. Попробуйте снова." << endl;
        }
    }
}

// Функция начала игры
void startGame() {
    playerScore = 0;
    int lives = playerLives;
    bool gameOver = false;

    // Массив вопросов, вариантов и правильных ответов
    const int NUM_QUESTIONS = 3; // Для примера
    string questions[NUM_QUESTIONS] = {
        "Что означает аббревиатура IT?",
        "Что такое переменная в программировании?",
        "Какой язык программирования используется в этом примере?"
    };

    string options[NUM_QUESTIONS][4] = {
        {"1. Information Technology", "2. Internet Transfer", "3. Internal Tool", "4. None"},
        {"1. Общий контейнер для хранения данных", "2. Тип данных", "3. Тип переменной", "4. Операция"},
        {"1. Python", "2. C++", "3. JavaScript", "4. Ruby"}
    };

    int correctAnswers[NUM_QUESTIONS] = {1, 1, 2}; // правильные варианты

    int questionIndex = 0;

    while (questionIndex < NUM_QUESTIONS && lives > 0) {
        cout << "\nВопрос " << questionIndex + 1 << ": " << questions[questionIndex] << endl;
        for (int i = 0; i < 4; i++) {
            cout << options[questionIndex][i] << endl;
        }
        int answer;
        cout << "Ваш ответ (1-4): ";
        cin >> answer;

        // Проверка ответа
        if (answer == correctAnswers[questionIndex]) {
            cout << "Правильно! +10 очков." << endl;
            playerScore += 10;
            questionIndex++;
        } else {
            cout << "Неправильно! Вы теряете жизнь." << endl;
            lives--;
            cout << "Осталось жизней: " << lives << endl;
            if (lives == 0) {
                cout << "Игра окончена. У вас закончились жизни." << endl;
            }
        }
    }

    cout << "\nИгра завершена. Ваш результат: " << playerScore << " очков." << endl;
}
