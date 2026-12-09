#include <iostream>

struct Node {
    int value;
    Node* next;
};

void pushBack(Node*& head, Node*& tail, int value) {
    Node* node = new Node{value, nullptr};
    if (head == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
}

void printList(Node* head) {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        std::cout << cur->value;
        if (cur->next != nullptr) std::cout << ' ';
    }
    std::cout << std::endl;
}

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

bool isThreeDigitAllOdd(int n) {
    if (n < 100 || n > 999) return false;
    for (int x = n; x > 0; x /= 10) {
        if ((x % 10) % 2 == 0) return false;
    }
    return true;
}

bool hasThreeDigitAllOdd(Node* head) {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (isThreeDigitAllOdd(cur->value)) return true;
    }
    return false;
}

int firstDigit(int n) {
    while (n >= 10) n /= 10;
    return n;
}

void sortByFirstDigitDesc(Node* head) {
    for (bool swapped = true; swapped;) {
        swapped = false;
        for (Node* cur = head; cur != nullptr && cur->next != nullptr; cur = cur->next) {
            if (firstDigit(cur->value) < firstDigit(cur->next->value)) {
                int tmp = cur->value;
                cur->value = cur->next->value;
                cur->next->value = tmp;
                swapped = true;
            }
        }
    }
}

bool hasDigit8(int n) {
    for (int x = n; x > 0; x /= 10) {
        if (x % 10 == 8) return true;
    }
    return false;
}

void removeWithout8AndDuplicate(Node*& head) {
    while (head != nullptr && !hasDigit8(head->value)) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }

    for (Node* cur = head; cur != nullptr; cur = cur->next->next) {
        Node* dup = new Node{cur->value, cur->next};
        cur->next = dup;

        while (dup->next != nullptr && !hasDigit8(dup->next->value)) {
            Node* tmp = dup->next;
            dup->next = tmp->next;
            delete tmp;
        }
    }
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;

    int x;
    while (std::cin >> x) {
        pushBack(head, tail, x);
    }

    if (head == nullptr) return 0;

    if (hasThreeDigitAllOdd(head)) {
        removeWithout8AndDuplicate(head);
    } else {
        sortByFirstDigitDesc(head);
    }

    printList(head);
    clearList(head);
    return 0;
}
