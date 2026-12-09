#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

char low(char ch) {
    return static_cast<char>(tolower(static_cast<unsigned char>(ch)));
}

bool vowel(char ch) {
    ch = low(ch);
    return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
}

string lower(string text) {
    for (char& ch : text) ch = low(ch);
    return text;
}

vector<string> splitWords(const string& text) {
    vector<string> words;
    string word;
    for (char ch : text) {
        if (isalpha(static_cast<unsigned char>(ch))) word += ch;
        else if (!word.empty()) {
            words.push_back(word);
            word.clear();
        }
    }
    if (!word.empty()) words.push_back(word);
    return words;
}

string readFile(const string& name) {
    ifstream file(name);
    string text;
    char ch;
    while (file.get(ch)) text += ch;
    return text;
}

void task1() {
    map<int, set<string>> table;
    for (string word : splitWords(readFile("input.txt"))) {
        word = lower(word);
        int pairs = 0;
        for (size_t i = 1; i < word.size(); ++i) {
            if (vowel(word[i - 1]) && vowel(word[i])) ++pairs;
        }
        if (pairs > 0) table[pairs].insert(word);
    }
    ofstream out("result1.txt");
    for (auto it = table.rbegin(); it != table.rend(); ++it) {
        for (const string& word : it->second) {
            out << word << '\t' << it->first << '\n';
        }
    }
}

bool sameVowels(const string& word) {
    set<char> seen;
    for (char ch : word) {
        if (vowel(ch) && !seen.insert(low(ch)).second) return true;
    }
    return false;
}

void task2() {
    cout << "Введите английский текст: ";
    string text;
    getline(cin, text);
    vector<string> words = splitWords(text);
    bool removeConsonants = any_of(words.begin(), words.end(), sameVowels);
    vector<string> result;
    for (const string& word : words) {
        string changed;
        if (removeConsonants) {
            for (char ch : word) {
                if (vowel(ch)) changed += ch;
            }
            if (!changed.empty()) result.push_back(changed);
        } else if (count_if(word.begin(), word.end(), vowel) >= 3) {
            for (char ch : word) {
                changed += ch;
                if (vowel(ch)) changed += ch;
            }
            result.push_back(changed);
        } else {
            result.push_back(word);
        }
    }
    sort(result.begin(), result.end(), [](const string& a, const string& b) {
        return lower(a) < lower(b);
    });
    for (const string& word : result) cout << word << ' ';
    cout << '\n';
}

void task3() {
    string text = readFile("input.txt");
    vector<string> words = splitWords(text);
    size_t maxLength = 0;
    for (const string& word : words) maxLength = max(maxLength, word.size());
    set<char> longestLetters;
    for (const string& word : words) {
        if (word.size() == maxLength) {
            for (char ch : word) longestLetters.insert(low(ch));
        }
    }
    string result;
    size_t copied = 0;
    for (const string& word : words) {
        size_t begin = text.find(word, copied);
        result += text.substr(copied, begin - copied);
        set<char> missing;
        for (char ch : word) {
            if (!longestLetters.count(low(ch))) missing.insert(low(ch));
        }
        if (missing.empty()) {
            result += word;
        } else {
            for (char ch : word) {
                result += static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            result += '(';
            for (char ch : missing) result += ch;
            result += ')';
        }
        copied = begin + word.size();
    }
    result += text.substr(copied);
    ofstream out("output.txt");
    out << result;
}

int main() {
    int choice;
    for (;;) {
        cout << "\n1 - задача 1\n"
                "2 - задача 2\n"
                "3 - задача 3\n"
                "0 - выход\n"
                "Выбор: ";
        if (!(cin >> choice)) break;
        cin.ignore(10000, '\n');
        if (choice == 0) break;
        if (choice == 1) task1();
        else if (choice == 2) task2();
        else if (choice == 3) task3();
    }
}
