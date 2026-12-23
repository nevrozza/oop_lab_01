#include "str/str_ops.h"
#include <iostream>
#include <limits>

using namespace std;

void skip_line() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

char *read_line() {
    size_t size = 0;
    size_t capacity = 16;
    char *line = new char[capacity];

    char ch;
    while (cin.get(ch) && ch != '\n') {
        if (size + 1 == capacity) {
            capacity *= 2;
            char *bigger = new char[capacity];
            line[size] = '\0';
            str_copy(bigger, line);
            str_delete(line);
            line = bigger;
        }
        line[size++] = ch;
    }
    line[size] = '\0';
    return line;
}

bool read_char(const char *prompt, char &ch) {
    while (cin) {
        cout << prompt;
        char *line = read_line();
        bool valid = str_len(line) == 1;
        if (valid) {
            ch = line[0];
        }
        str_delete(line);

        if (valid) {
            return true;
        }
        if (!cin) {
            break;
        }
        cout << "Введите один символ (char)\n";
    }
    return false;
}

int main() {
    char *s = nullptr;

    while (true) {
        cout << "1. Ввести строку\n"
                << "2. Напечатать\n"
                << "3. Длина\n"
                << "4. Скопировать в буфер и напечатать\n"
                << "5. Замена или удаление\n"
                << "0. Выход\n> ";
        char command;
        if (!(cin >> command)) {
            break;
        }
        skip_line();

        if (command == '0') {
            break;
        }
        switch (command) {
            case '1':
                cout << "Строка: ";
                str_delete(s);
                s = read_line();
                break;
            case '2':
                str_print(s);
                break;
            case '3':
                cout << "Длина: " << str_len(s) << '\n';
                break;
            case '4': {
                char *copy = str_alloc(s);
                str_print(copy);
                str_delete(copy);
                break;
            }
            case '5': {
                char operation = '\0';
                char ch;
                char replacement;
                while (read_char("1 – заменить, 2 – удалить: ", operation)) {
                    if (operation == '1' || operation == '2') {
                        break;
                    }
                    cout << "Неизвестная операция.\n";
                }
                if (operation == '1') {
                    if (read_char("Что заменить: ", ch) &&
                        read_char("На что заменить: ", replacement)) {
                        str_replace_char(s, ch, replacement);
                        str_print(s);
                    }
                } else if (operation == '2') {
                    if (read_char("Что удалить: ", ch)) {
                        cout << "Удалено: " << str_remove_char(s, ch) << '\n';
                        str_print(s);
                    }
                }
                break;
            }
            default:
                cout << "Неизвестная команда.\n";
        }
    }

    str_delete(s);
}
