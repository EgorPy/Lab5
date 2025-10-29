#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <locale.h>
#include <cstring>
#include <cctype>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cstdlib>

using namespace std;

double** createMatrix(int n, int m) {
    double** matrix = (double**)malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double*)malloc(m * sizeof(double));
    }
    return matrix;
}

void fillMatrix(double** matrix, int n, int m) {
    cout << "Введите элементы матрицы " << n << "x" << m << ":" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << "Элемент [" << i << "][" << j << "]: ";
            cin >> matrix[i][j];
        }
    }
}

void printMatrix(double** matrix, int n, int m) {
    cout << "Матрица:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << setw(8) << fixed << setprecision(2) << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

void findMultiplesInShadedArea(double** matrix, int n, int m, double value) {
    cout << "Элементы в заштрихованной области (1 и 3 четверти), кратные " << value << ":" << endl;

    int centerRow = n / 2;
    int centerCol = m / 2;

    bool found = false;

    for (int i = 0; i < centerRow; i++) {
        for (int j = centerCol; j < m; j++) {
            if (value != 0 && fmod(matrix[i][j], value) == 0) {
                cout << "matrix[" << i << "][" << j << "] = " << matrix[i][j] << endl;
                found = true;
            }
        }
    }

    for (int i = centerRow; i < n; i++) {
        for (int j = 0; j < centerCol; j++) {
            if (value != 0 && fmod(matrix[i][j], value) == 0) {
                cout << "matrix[" << i << "][" << j << "] = " << matrix[i][j] << endl;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "В заштрихованной области нет элементов, кратных " << value << endl;
    }
}

void deleteMatrix(double** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

char(*splitWords(const char* str, int& wordCount))[50] {
    static char words[100][50];
    wordCount = 0;
    int charIndex = 0;

    int i = 0;
    while (str[i] != '\0') {
        while (str[i] == ' ' && str[i] != '\0') {
            i++;
        }

        if (str[i] == '\0') break;

        charIndex = 0;

        while (str[i] != ' ' && str[i] != '\0') {
            words[wordCount][charIndex] = str[i];
            charIndex++;
            i++;
        }

        words[wordCount][charIndex] = '\0';
        wordCount++;

        if (wordCount >= 100) break;
    }

    return words;
}

void removeWordsWithSameEnds(const char* str) {
    int wordCount = 0;
    char(*words)[50] = splitWords(str, wordCount);

    char result[1000] = "";
    bool firstWord = true;

    for (int i = 0; i < wordCount; i++) {
        int li = strlen(words[i]);

        if (li == 0) continue;

        char first = words[i][0];
        char last = words[i][li - 1];

        if (first != last) {
            if (!firstWord) {
                strcat(result, " ");
            }
            strcat(result, words[i]);
            firstWord = false;
        }

        cout << "Слово: '" << words[i] << "'";
        cout << " | Первая: '" << first << "'";
        cout << " | Последняя: '" << last << "'";
        cout << " | " << (first == last ? "УДАЛЕНО" : "СОХРАНЕНО") << endl;
    }

    cout << "\nИсходный текст: '" << str << "'" << endl;
    cout << "Результат: '" << result << "'" << endl;
}

void moveDigitsToFront(char* str) {
    char digits[1000] = "";
    char nonDigits[1000] = "";
    int digitCount = 0;
    int nonDigitCount = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isdigit(str[i])) {
            digits[digitCount++] = str[i];
        }
        else {
            nonDigits[nonDigitCount++] = str[i];
        }
    }

    digits[digitCount] = '\0';
    nonDigits[nonDigitCount] = '\0';

    strcpy(str, digits);
    strcat(str, nonDigits);
}

int countRepeatedWords(const char* str) {
    int wordCount = 0;
    char(*words)[50] = splitWords(str, wordCount);

    int repeatedCount = 0;

    for (int i = 0; i < wordCount; i++) {
        if (strlen(words[i]) == 0) continue;

        bool foundDuplicate = false;

        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                foundDuplicate = true;
                words[j][0] = '\0';
            }
        }

        if (foundDuplicate) {
            repeatedCount++;
        }
    }

    return repeatedCount;
}


char** findWords(char* str, int& wordCount) {
    wordCount = 0;

    bool inWord = false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && !inWord) {
            wordCount++;
            inWord = true;
        }
        else if (str[i] == ' ') {
            inWord = false;
        }
    }

    char** wordPointers = (char**)malloc(wordCount * sizeof(char*));

    int wordIndex = 0;
    inWord = false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && !inWord) {
            wordPointers[wordIndex] = &str[i];
            wordIndex++;
            inWord = true;
        }
        else if (str[i] == ' ') {
            inWord = false;
            str[i] = '\0';
        }
    }

    return wordPointers;
}

void leftAlign(char* str) {
    int i = 0, j = 0;
    bool inWord = false;

    while (str[i] == ' ') {
        i++;
    }

    while (str[i] != '\0') {
        if (str[i] != ' ') {
            str[j] = str[i];
            j++;
            inWord = true;
        }
        else if (inWord) {
            str[j] = ' ';
            j++;
            inWord = false;
        }
        i++;
    }

    if (j > 0 && str[j - 1] == ' ') {
        j--;
    }

    str[j] = '\0';
}

vector<char*> inputText() {
    vector<char*> lines;
    char buffer[1000];

    cout << "Введите текст (для завершения введите 'end'):" << endl;

    while (true) {
        cin.getline(buffer, 1000);

        if (strcmp(buffer, "end") == 0) {
            break;
        }

        char* line = (char*)malloc((strlen(buffer) + 1) * sizeof(char));
        strcpy(line, buffer);
        lines.push_back(line);
    }

    return lines;
}

void modifyText(vector<char*>& lines) {
    for (int i = 0; i < lines.size(); i++) {
        int wordCount = 0;
        char** words = findWords(lines[i], wordCount);

        char* result = (char*)malloc((strlen(lines[i]) + wordCount * 2 + 1) * sizeof(char));
        result[0] = '\0';

        if ((i + 1) % 2 == 0) {
            for (int j = 0; j < wordCount; j++) {
                strcat(result, "!");
                strcat(result, words[j]);
                if (j < wordCount - 1) {
                    strcat(result, " ");
                }
            }
        }
        else {
            for (int j = 0; j < wordCount; j += 2) {
                strcat(result, words[j]);
                if (j + 2 < wordCount) {
                    strcat(result, " ");
                }
            }
        }

        free(lines[i]);
        lines[i] = result;

        free(words);
    }
}

void printText(const vector<char*>& lines) {
    cout << "Результат:" << endl;
    for (int i = 0; i < lines.size(); i++) {
        cout << "Строка " << i + 1 << ": " << lines[i] << endl;
    }
}

void leftAlignAll(vector<char*>& lines) {
    for (int i = 0; i < lines.size(); i++) {
        leftAlign(lines[i]);
    }
}

void freeText(vector<char*>& lines) {
    for (int i = 0; i < lines.size(); i++) {
        free(lines[i]);
    }
    lines.clear();
}


double** findMaxInShadedArea(double** matrix, int n, int m, int& count) {
    count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j > n - 1) {
                count++;
            }
        }
    }

    double** maxPointers = (double**)malloc(count * sizeof(double*));
    int index = 0;

    for (int i = 0; i < n; i++) {
        double* maxPtr = nullptr;
        for (int j = 0; j < m; j++) {
            if (i + j > n - 1) {
                if (maxPtr == nullptr || matrix[i][j] > *maxPtr) {
                    maxPtr = &matrix[i][j];
                }
            }
        }
        if (maxPtr != nullptr) {
            maxPointers[index++] = maxPtr;
        }
    }

    count = index;

    return maxPointers;
}

double* findMaxInShadedAreaSingle(double** matrix, int n, int m) {
    double* maxPtr = nullptr;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j > n - 1) {
                if (maxPtr == nullptr || matrix[i][j] > *maxPtr) {
                    maxPtr = &matrix[i][j];
                }
            }
        }
    }

    return maxPtr;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Задание 1" << endl << endl;

    char text1[1000];
    cout << "Введите первую строку: ";
    cin.getline(text1, 1000);

    cout << "=== Обработка первой строки ===" << endl;
    removeWordsWithSameEnds(text1);

    char text2[1000];
    cout << "\nВведите вторую строку: ";
    cin.getline(text2, 1000);

    cout << "\n=== Обработка второй строки ===" << endl;
    cout << "Исходная строка: '" << text2 << "'" << endl;

    moveDigitsToFront(text2);
    cout << "После перемещения цифр: '" << text2 << "'" << endl;

    int repeatedWords = countRepeatedWords(text2);
    cout << "Количество слов, встречающихся более одного раза: " << repeatedWords << endl;

    cout << endl;
    cout << "Задание 2" << endl << endl;

    int n, m;
    double value;

    cout << "Введите количество строк (N): ";
    cin >> n;
    cout << "Введите количество столбцов (M): ";
    cin >> m;

    double** matrix = createMatrix(n, m);

    fillMatrix(matrix, n, m);

    printMatrix(matrix, n, m);

    cout << "Введите значение для проверки кратности: ";
    cin >> value;

    findMultiplesInShadedArea(matrix, n, m, value);

    deleteMatrix(matrix, n);

    cout << endl;
    cout << "Задание 3" << endl << endl;

    cin.ignore();

    vector<char*> text = inputText();

    modifyText(text);

    cout << "Текст после изменений:" << endl;
    printText(text);

    leftAlignAll(text);

    cout << "Текст после выравнивания по левому краю:" << endl;
    printText(text);

    freeText(text);

    cout << endl;
    cout << "Задание 4" << endl << endl;

    int n4, m4;
    cout << "Введите количество строк (N): ";
    cin >> n4;
    cout << "Введите количество столбцов (M): ";
    cin >> m4;

    double** matrix4 = createMatrix(n4, m4);
    fillMatrix(matrix4, n4, m4);

    printMatrix(matrix4, n4, m4);

    int count;
    double** maxPointers = findMaxInShadedArea(matrix4, n4, m4, count);

    cout << "Максимальные элементы в заштрихованной области (ниже побочной диагонали):" << endl;
    for (int i = 0; i < count; i++) {
        cout << "Указатель: " << maxPointers[i] << ", Значение: " << *maxPointers[i] << endl;
    }

    double* maxElement = findMaxInShadedAreaSingle(matrix4, n4, m4);
    if (maxElement != nullptr) {
        cout << "Абсолютный максимальный элемент в заштрихованной области: " << *maxElement << endl;
    }

    free(maxPointers);
    deleteMatrix(matrix4, n4);

    return 0;
}
