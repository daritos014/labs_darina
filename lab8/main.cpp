#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
struct Word {
    size_t pos;
    string text;
    Word(size_t p, string t) : pos(p), text(move(t)) {}
};
char low(char c) { // символ строки -> нижний регистр
    return static_cast<char>(tolower(static_cast<unsigned char>(c)));
}
bool vowel(char c) { // символ строки: гласная или нет
    c = low(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}
string lower(string s) { // строка целиком -> нижний регистр
    for (char& c : s) c = low(c);
    return s;
}
vector<Word> split(const string& s) { // строка -> слова с позициями
    vector<Word> ws;
    ws.reserve(s.size() / 2 + 1); // память под слова заранее
    size_t st = 0;
    for (size_t i = 0; i <= s.size(); ++i) {
        if (i < s.size() && isalpha(static_cast<unsigned char>(s[i]))) continue; // внутри слова
        if (i > st) ws.emplace_back(st, s.substr(st, i - st)); // конец слова -> подстрока
        st = i + 1;
    }
    return ws;
}
string readFile(const string& fn) { // файл -> строка
    ifstream f(fn);
    string s;
    f.seekg(0, ios::end);
    streamsize len = f.tellg();
    f.seekg(0, ios::beg);
    if (len > 0) s.reserve(static_cast<size_t>(len)); // память под всю строку
    char c;
    while (f.get(c)) s += c; // дописываем символы в строку
    return s;
}
void task1(const vector<Word>& ws) {
    vector<pair<int, string>> res;
    res.reserve(ws.size());
    for (const Word& w : ws) {
        string str = lower(w.text); // слово-строка в нижнем регистре
        int p = 0;
        for (size_t i = 1; i < str.size(); ++i) {
            if (vowel(str[i - 1]) && vowel(str[i])) ++p; // пары соседних гласных в строке
        }
        if (p == 0) continue;
        bool dup = false;
        for (const auto& e : res) {
            if (e.second == str) { dup = true; break; } // одинаковые строки-слова не дублируем
        }
        if (!dup) res.emplace_back(p, str);
    }
    sort(res.begin(), res.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });
    ofstream out("result1.txt");
    for (size_t i = 0; i < res.size() && i < 2000; ++i) {
        out << res[i].second << '\t' << res[i].first << '\n';
    }
}
void task2(const vector<Word>& ws) {
    const string vw = "aeiou";
    bool del = false;
    for (const Word& w : ws) {
        bool seen[5] = {};
        for (char c : w.text) {
            size_t j = vw.find(low(c));
            if (j == string::npos) continue;
            if (seen[j]) { del = true; break; } // повтор гласной в строке слова
            seen[j] = true;
        }
        if (del) break;
    }
    vector<string> res;
    res.reserve(ws.size());
    for (const Word& w : ws) {
        string t;
        if (del) {
            t.reserve(w.text.size());
            for (char c : w.text) if (vowel(c)) t += c; // из строки оставляем гласные
            if (!t.empty()) res.emplace_back(move(t));
        } else {
            int k = 0;
            for (char c : w.text) k += vowel(c); // считаем гласные в строке
            if (k >= 3) {
                t.reserve(w.text.size() * 2);
                for (char c : w.text) {
                    t += c;
                    if (vowel(c)) t += c; // гласная строка удваивается
                }
                res.emplace_back(move(t));
            } else {
                res.emplace_back(w.text);
            }
        }
    }
    sort(res.begin(), res.end(), [](const string& a, const string& b) {
        return lower(a) < lower(b); // строки по алфавиту без учёта регистра
    });
    for (const string& s : res) cout << s << ' ';
    cout << '\n';
}
void task3(const string& s, const vector<Word>& ws) {
    size_t maxLen = 0;
    for (const Word& w : ws) {
        if (w.text.size() > maxLen) maxLen = w.text.size(); // длина самой длинной строки
    }
    bool inMax[26] = {};
    for (const Word& w : ws) {
        if (w.text.size() == maxLen) {
            for (char c : w.text) inMax[low(c) - 'a'] = true; // буквы этих строк
        }
    }
    string res;
    res.reserve(s.size() * 2);
    size_t at = 0;
    for (const Word& w : ws) {
        res += s.substr(at, w.pos - at); // пробелы и знаки берём из исходной строки
        bool used[26] = {};
        string add;
        add.reserve(26);
        for (char c : w.text) {
            int j = low(c) - 'a';
            if (!inMax[j] && !used[j]) {
                used[j] = true;
                add += low(c); // буква строки, которой нет в длинных словах
            }
        }
        if (add.empty()) {
            res += w.text;
        } else {
            sort(add.begin(), add.end());
            for (char c : w.text) {
                res += static_cast<char>(toupper(static_cast<unsigned char>(c))); // строка заглавными
            }
            res += '(';
            res += add;
            res += ')';
        }
        at = w.pos + w.text.size();
    }
    res += s.substr(at);
    ofstream out("output.txt");
    out << res;
}
int main() {
    string s = readFile("input.txt");
    vector<Word> ws = split(s);
    task1(ws);
    task2(ws);
    task3(s, ws);
}
