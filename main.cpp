#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Вычисляет префикс-функцию для строки s
vector<int> computePrefixFunction(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);

    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            j++;
        }
        pi[i] = j;
    }

    return pi;
}

// Ищет все позиции начала образца pattern в строке text через КМП
vector<int> kmpSearchAll(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.size();
    int m = (int)pattern.size();

    if (m == 0 || m > n) {
        return positions;
    }

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }

    return positions;
}

// Заменяет все непересекающиеся вхождения pattern на replacement, используя позиции из КМП
string replaceAllKMP(const string& text, const string& pattern, const string& replacement) {
    if (pattern.empty()) {
        return text;
    }

    vector<int> positions = kmpSearchAll(text, pattern);
    string result = "";
    int posIdx = 0;
    int i = 0;
    int n = (int)text.size();
    int m = (int)pattern.size();

    while (i < n) {
        if (posIdx < (int)positions.size() && i == positions[posIdx]) {
            result += replacement;
            i += m;
            posIdx++;

            // пропускаем перекрывающиеся позиции, которые попали внутрь замененного куска
            while (posIdx < (int)positions.size() && positions[posIdx] < i) {
                posIdx++;
            }
        } else {
            result += text[i];
            i++;
        }
    }

    return result;
}

// Часть 2 (вариант 11): проверка палиндрома с использованием string, reverse и equal
bool isPalindromeSTL(string s) {
    string cleaned = "";
    for (char ch : s) {
        if (ch != ' ') {
            cleaned += (char)tolower((unsigned char)ch);
        }
    }

    string rev = cleaned;
    reverse(rev.begin(), rev.end());

    return equal(cleaned.begin(), cleaned.end(), rev.begin());
}

int main() {
    cout << "=== Лабораторная работа 15, вариант 11 ===\n\n";

    // Тестовые данные (без ручного ввода)
    string text = "ababaababcabab";
    string pattern = "abab";
    string replacement = "XYZ";

    // 1. Префикс-функция для образца
    vector<int> pi = computePrefixFunction(pattern);
    cout << "Образец: " << pattern << "\n";
    cout << "Префикс-функция: ";
    for (int x : pi) {
        cout << x << " ";
    }
    cout << "\n\n";

    // 2. Поиск всех вхождений через КМП
    vector<int> positions = kmpSearchAll(text, pattern);
    cout << "Текст: " << text << "\n";
    cout << "Позиции вхождений \"" << pattern << "\": ";
    if (positions.empty()) {
        cout << "нет";
    } else {
        for (int pos : positions) {
            cout << pos << " ";
        }
    }
    cout << "\n";

    // 3. Замена всех вхождений
    string replaced = replaceAllKMP(text, pattern, replacement);
    cout << "После замены на \"" << replacement << "\": " << replaced << "\n\n";

    // 4. Часть 2: проверка палиндрома через STL (reverse + equal)
    vector<string> words = {"radar", "level", "hello", "Madam"};
    cout << "Проверка палиндромов (STL):\n";
    for (const string& w : words) {
        cout << w << " -> " << (isPalindromeSTL(w) ? "палиндром" : "не палиндром") << "\n";
    }

    return 0;
}
