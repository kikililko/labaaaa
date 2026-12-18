#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>

using namespace std;

// Проверка символов без готовых функций обработки строк
bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') return char(c - 'A' + 'a');
    return c;
}

char toUpperChar(char c) {
    if (c >= 'a' && c <= 'z') return char(c - 'a' + 'A');
    return c;
}

bool isPunctuation(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' ||
           c == ':' || c == ';' || c == '-' || c == '(' ||
           c == ')' || c == '"' || c == '\\' || c == '/' ||
           c == '\'' || c == '[' || c == ']' || c == '{' ||
           c == '}' || c == '_';
}

bool isSeparator(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
           isPunctuation(c);
}

void removeLastSpace(string& value) {
    if (value.length() > 0 && value[value.length() - 1] == ' ') {
        string temp = "";
        for (int i = 0; i < (int)value.length() - 1; i++)
            temp += value[i];
        value = temp;
    }
}

string lowerWord(const string& word) {
    string result = word;
    for (int i = 0; i < (int)result.length(); i++)
        result[i] = toLowerChar(result[i]);
    return result;
}

// Ручное разбиение текста на слова. Слова состоят из латинских букв и цифр.
vector<string> splitWordsManually(const string& text) {
    vector<string> words;
    string current = "";

    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if (isLetter(c) || isDigit(c)) {
            current += c;
        } else {
            if (current.length() > 0) {
                words.push_back(current);
                current = "";
            }
        }
    }

    if (current.length() > 0) words.push_back(current);
    return words;
}

// Нормализация пробелов, пунктуации и регистра
string editText(const string& text) {
    string result = "";
    bool previousSpace = true;

    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];

        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            if (!previousSpace && result.length() > 0) {
                result += ' ';
                previousSpace = true;
            }
        } else if (isPunctuation(c)) {
            removeLastSpace(result);

            if (c == '.' && i + 2 < (int)text.length() &&
                text[i + 1] == '.' && text[i + 2] == '.') {
                if (result.length() == 0 ||
                    !isPunctuation(result[result.length() - 1]))
                    result += "...";
                i += 2;
            } else if (result.length() == 0 ||
                       !isPunctuation(result[result.length() - 1])) {
                result += c;
            }
            previousSpace = false;
        } else {
            result += toLowerChar(c);
            previousSpace = false;
        }
    }

    removeLastSpace(result);

    // Первая буква каждого слова — заглавная, остальные — строчные.
    bool newWord = true;
    for (int i = 0; i < (int)result.length(); i++) {
        if (isLetter(result[i])) {
            if (newWord) result[i] = toUpperChar(result[i]);
            else result[i] = toLowerChar(result[i]);
            newWord = false;
        } else if (isSeparator(result[i])) {
            newWord = true;
        }
    }

    return result;
}

// 1. Обратный порядок слов
vector<string> reverseWords(const vector<string>& words) {
    vector<string> result;
    for (int i = (int)words.size() - 1; i >= 0; i--)
        result.push_back(words[i]);
    return result;
}

// 2. Алфавитная сортировка пузырьком
vector<string> sortWords(const vector<string>& words) {
    vector<string> result = words;
    for (int i = 0; i < (int)result.size(); i++) {
        for (int j = 0; j + 1 < (int)result.size() - i; j++) {
            if (lowerWord(result[j]) > lowerWord(result[j + 1])) {
                string temp = result[j];
                result[j] = result[j + 1];
                result[j + 1] = temp;
            }
        }
    }
    return result;
}

// 3. Слова без цифр
vector<string> wordsWithoutDigits(const vector<string>& words) {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++)
            if (isDigit(words[i][j])) hasDigit = true;
        if (!hasDigit) result.push_back(words[i]);
    }
    return result;
}

// 4. Слова, в которых есть одинаковые буквы
vector<string> wordsWithRepeatedLetters(const vector<string>& words) {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); i++) {
        bool repeated = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (!isLetter(words[i][j])) continue;
            for (int k = j + 1; k < (int)words[i].length(); k++) {
                if (toLowerChar(words[i][j]) == toLowerChar(words[i][k]))
                    repeated = true;
            }
        }
        if (repeated) result.push_back(words[i]);
    }
    return result;
}

// 5. Слова, где первая буква встречается ещё раз
vector<string> wordsWithRepeatedFirstLetter(const vector<string>& words) {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); i++) {
        int firstPosition = -1;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isLetter(words[i][j])) {
                firstPosition = j;
                break;
            }
        }
        if (firstPosition == -1) continue;

        char first = toLowerChar(words[i][firstPosition]);
        bool found = false;
        for (int j = firstPosition + 1; j < (int)words[i].length(); j++) {
            if (isLetter(words[i][j]) &&
                toLowerChar(words[i][j]) == first) found = true;
        }
        if (found) result.push_back(words[i]);
    }
    return result;
}

// 6. Разделение на слова только из букв, только из цифр и смешанные
void printWordGroups(const vector<string>& words) {
    cout << "Только буквы: ";
    for (int i = 0; i < (int)words.size(); i++) {
        bool letters = true;
        for (int j = 0; j < (int)words[i].length(); j++)
            if (!isLetter(words[i][j])) letters = false;
        if (letters) cout << words[i] << " ";
    }

    cout << "\nТолько цифры: ";
    for (int i = 0; i < (int)words.size(); i++) {
        bool digits = true;
        for (int j = 0; j < (int)words[i].length(); j++)
            if (!isDigit(words[i][j])) digits = false;
        if (digits) cout << words[i] << " ";
    }

    cout << "\nБуквы и цифры: ";
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasLetter = false, hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isLetter(words[i][j])) hasLetter = true;
            if (isDigit(words[i][j])) hasDigit = true;
        }
        if (hasLetter && hasDigit) cout << words[i] << " ";
    }
    cout << "\n";
}

void printWords(const vector<string>& words) {
    if (words.size() == 0) {
        cout << "Нет слов.\n";
        return;
    }
    for (int i = 0; i < (int)words.size(); i++)
        cout << words[i] << (i + 1 == (int)words.size() ? "\n" : " ");
}

// 1. Первая буква каждого слова — заглавная
vector<string> capitalizeWords(const vector<string>& words) {
    vector<string> result = words;
    for (int i = 0; i < (int)result.size(); i++) {
        bool firstLetter = true;
        for (int j = 0; j < (int)result[i].length(); j++) {
            if (isLetter(result[i][j])) {
                if (firstLetter) result[i][j] = toUpperChar(result[i][j]);
                else result[i][j] = toLowerChar(result[i][j]);
                firstLetter = false;
            }
        }
    }
    return result;
}

// 2. Количество символов в каждом слове
void printWordLengths(const vector<string>& words) {
    for (int i = 0; i < (int)words.size(); i++)
        cout << words[i] << " — " << words[i].length() << "\n";
}

// 3. Удаление заданных символов
vector<string> removeChosenChars(const vector<string>& words, const string& chars) {
    vector<string> result = words;
    for (int i = 0; i < (int)result.size(); i++) {
        string newWord = "";
        for (int j = 0; j < (int)result[i].length(); j++) {
            bool removeChar = false;
            for (int k = 0; k < (int)chars.length(); k++)
                if (result[i][j] == chars[k]) removeChar = true;
            if (!removeChar) newWord += result[i][j];
        }
        result[i] = newWord;
    }
    return result;
}

// 4. Замена цифр буквами: 1 -> a, ..., 9 -> i, 0 не меняется
vector<string> replaceDigitsWithLetters(const vector<string>& words) {
    vector<string> result = words;
    for (int i = 0; i < (int)result.size(); i++) {
        for (int j = 0; j < (int)result[i].length(); j++) {
            if (result[i][j] >= '1' && result[i][j] <= '9')
                result[i][j] = char('a' + (result[i][j] - '1'));
        }
    }
    return result;
}

// 5. Перенос цифр в конец слова
vector<string> moveDigitsToEnd(const vector<string>& words) {
    vector<string> result = words;
    for (int i = 0; i < (int)words.size(); i++) {
        string letters = "", digits = "";
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isDigit(words[i][j])) digits += words[i][j];
            else letters += words[i][j];
        }
        result[i] = letters + digits;
    }
    return result;
}

// 6. Вертикальный вывод
void printVertical(const vector<string>& words) {
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++)
            cout << words[i][j] << "\n";
        cout << "\n";
    }
}

// 7. Вывод в 2 или 3 колонки с выравниванием по правому краю
void printColumns(const vector<string>& words) {
    if (words.size() == 0) return;
    int columns = words.size() <= 10 ? 2 : 3;
    int width = 0;
    for (int i = 0; i < (int)words.size(); i++)
        if ((int)words[i].length() > width) width = words[i].length();

    int rows = ((int)words.size() + columns - 1) / columns;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            int index = c * rows + r;
            if (index < (int)words.size())
                cout << setw(width) << words[index] << "   ";
        }
        cout << "\n";
    }
}

// Линейный поиск всех вхождений
vector<int> linearSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return result;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) j++;
        if (j == m) result.push_back(i);
    }
    return result;
}

// КМП
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return result;

    vector<int> pi(m, 0);
    int j = 0;
    for (int i = 1; i < m; i++) {
        while (j > 0 && pattern[i] != pattern[j]) j = pi[j - 1];
        if (pattern[i] == pattern[j]) j++;
        pi[i] = j;
    }

    j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) j++;
        if (j == m) {
            result.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return result;
}

// Бойер-Мур: эвристика плохого символа
vector<int> boyerMooreSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return result;

    int last[256];
    for (int i = 0; i < 256; i++) last[i] = -1;
    for (int i = 0; i < m; i++)
        last[(unsigned char)pattern[i]] = i;

    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[shift + j]) j--;

        if (j < 0) {
            result.push_back(shift);
            shift++;
        } else {
            int bad = (unsigned char)text[shift + j];
            int step = j - last[bad];
            if (step < 1) step = 1;
            shift += step;
        }
    }
    return result;
}

void printPositions(const vector<int>& positions) {
    if (positions.size() == 0) {
        cout << "Не найдено\n";
        return;
    }
    for (int i = 0; i < (int)positions.size(); i++)
        cout << positions[i] << " ";
    cout << "\n";
}

bool samePositions(const vector<int>& a, const vector<int>& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] != b[i]) return false;
    return true;
}

double measureLinear(const string& text, const string& pattern, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) linearSearch(text, pattern);
    auto finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count() / repeats;
}

double measureKmp(const string& text, const string& pattern, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) kmpSearch(text, pattern);
    auto finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count() / repeats;
}

double measureBoyerMoore(const string& text, const string& pattern, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) boyerMooreSearch(text, pattern);
    auto finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count() / repeats;
}

// Тестовые строки для сравнения скорости
void benchmark() {
    vector<int> sizes;
    sizes.push_back(1000);
    sizes.push_back(100000);

    for (int t = 0; t < (int)sizes.size(); t++) {
        string text = "";
        string base = "abacabadabacaba";
        while ((int)text.length() < sizes[t]) {
            text += base[(int)text.length() % (int)base.length()];
        }

        string pattern = "";
        int startIndex = sizes[t] / 2;
        int patternLength = sizes[t] == 1000 ? 5 : 20;
        for (int i = 0; i < patternLength; i++)
            pattern += text[startIndex + i];

        int repeats = sizes[t] == 1000 ? 100 : 5;
        vector<int> a = linearSearch(text, pattern);
        vector<int> b = kmpSearch(text, pattern);
        vector<int> c = boyerMooreSearch(text, pattern);

        cout << "\nТекст: " << sizes[t] << " символов, образец: "
             << pattern.length() << " символов\n";
        cout << "Результаты совпадают: "
             << (samePositions(a, b) && samePositions(a, c) ? "да" : "нет") << "\n";
        cout << "Линейный поиск: " << measureLinear(text, pattern, repeats) << " мс\n";
        cout << "КМП: " << measureKmp(text, pattern, repeats) << " мс\n";
        cout << "Бойер-Мур: " << measureBoyerMoore(text, pattern, repeats) << " мс\n";
    }
}

// Индивидуальное задание: оставить только первое вхождение каждого слова
vector<string> removeDuplicates(const vector<string>& words) {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); i++) {
        bool exists = false;
        for (int j = 0; j < (int)result.size(); j++) {
            if (lowerWord(words[i]) == lowerWord(result[j])) exists = true;
        }
        if (!exists) result.push_back(words[i]);
    }
    return result;
}

int main() {
    string text = "";
    vector<string> words;
    int choice;

    do {
        cout << "\n========== ОБРАБОТКА СТРОК ==========\n";
        cout << "1. Ввести текст с клавиатуры\n";
        cout << "2. Прочитать текст из файла\n";
        cout << "3. Показать исходный текст и слова\n";
        cout << "4. Отредактировать текст\n";
        cout << "5. Задания на выборку слов (все 6)\n";
        cout << "6. Задания на преобразование слов (все 7)\n";
        cout << "7. Поиск подстроки тремя алгоритмами\n";
        cout << "8. Сравнить скорость алгоритмов\n";
        cout << "9. Индивидуальное задание: удалить дубликаты\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;
        cin.ignore(10000, '\n');

        if (choice == 1) {
            cout << "Введите последовательность (до 50 слов):\n";
            getline(cin, text);
            words = splitWordsManually(text);
            cout << "Слов найдено: " << words.size() << "\n";
        } else if (choice == 2) {
            string fileName;
            cout << "Введите имя файла: ";
            getline(cin, fileName);
            ifstream file(fileName.c_str());
            if (!file.is_open()) {
                cout << "Не удалось открыть файл.\n";
            } else {
                text = "";
                string line;
                while (getline(file, line)) {
                    if (text.length() > 0) text += ' ';
                    text += line;
                }
                file.close();
                words = splitWordsManually(text);
                cout << "Файл прочитан. Слов: " << words.size() << "\n";
            }
        } else if (choice == 3) {
            cout << "Текст: " << text << "\n";
            cout << "Слова: ";
            printWords(words);
        } else if (choice == 4) {
            text = editText(text);
            words = splitWordsManually(text);
            cout << "После редактирования: " << text << "\n";
        } else if (choice == 5) {
            cout << "\n1. Обратный порядок: ";
            printWords(reverseWords(words));
            cout << "2. Алфавитный порядок: ";
            printWords(sortWords(words));
            cout << "3. Без цифр: ";
            printWords(wordsWithoutDigits(words));
            cout << "4. С повторяющимися буквами: ";
            printWords(wordsWithRepeatedLetters(words));
            cout << "5. Первая буква встречается повторно: ";
            printWords(wordsWithRepeatedFirstLetter(words));
            cout << "6. Группировка по составу:\n";
            printWordGroups(words);
        } else if (choice == 6) {
            cout << "\n1. Первая буква заглавная: ";
            printWords(capitalizeWords(words));
            cout << "2. Длина слов:\n";
            printWordLengths(words);
            string chars;
            cout << "3. Введите символы для удаления: ";
            getline(cin, chars);
            cout << "После удаления: ";
            printWords(removeChosenChars(words, chars));
            cout << "4. Цифры заменены буквами: ";
            printWords(replaceDigitsWithLetters(words));
            cout << "5. Цифры в конце слов: ";
            printWords(moveDigitsToEnd(words));
            cout << "6. Вертикальный вывод:\n";
            printVertical(words);
            cout << "7. Вывод в колонки:\n";
            printColumns(words);
        } else if (choice == 7) {
            string pattern;
            cout << "Введите подстроку для поиска: ";
            getline(cin, pattern);
            if (pattern.length() == 0) {
                cout << "Подстрока не должна быть пустой.\n";
            } else {
                cout << "Линейный поиск: ";
                printPositions(linearSearch(text, pattern));
                cout << "КМП: ";
                printPositions(kmpSearch(text, pattern));
                cout << "Бойер-Мур: ";
                printPositions(boyerMooreSearch(text, pattern));
            }
        } else if (choice == 8) {
            benchmark();
        } else if (choice == 9) {
            cout << "Без повторов: ";
            printWords(removeDuplicates(words));
        } else if (choice == 0) {
            cout << "Работа завершена.\n";
        } else {
            cout << "Нет такого пункта меню.\n";
        }

    } while (choice != 0);

    return 0;
}
