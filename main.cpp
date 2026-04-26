#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct CharNode {
    char val;
    CharNode* next;
};

struct DoubleNode {
    double val;
    DoubleNode* next;
};

struct StringNode {
    string val;
    StringNode* next;
};

struct StringQueue {
    StringNode* head = nullptr;
    StringNode* tail = nullptr;
};

void pushChar(CharNode*& top, char v) {
    top = new CharNode{v, top};
}

char popChar(CharNode*& top) {
    if (!top) return '\0';
    char v = top->val;
    CharNode* t = top;
    top = top->next;
    delete t;
    return v;
}

char peekChar(CharNode* top) {
    return top ? top->val : '\0';
}

void pushDouble(DoubleNode*& top, double v) {
    top = new DoubleNode{v, top};
}

double popDouble(DoubleNode*& top) {
    if (!top) return 0;
    double v = top->val;
    DoubleNode* t = top;
    top = top->next;
    delete t;
    return v;
}

void enqueue(StringQueue& q, string v) {
    StringNode* n = new StringNode{v, nullptr};
    if (!q.head) q.head = q.tail = n;
    else {
        q.tail->next = n;
        q.tail = n;
    }
}

string dequeue(StringQueue& q) {
    if (!q.head) return "";
    string v = q.head->val;
    StringNode* t = q.head;
    q.head = q.head->next;
    if (!q.head) q.tail = nullptr;
    delete t;
    return v;
}

int getWeight(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

bool isOp(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

void replaceVars(string& s) {
    for (int i = 0; i < s.length(); i++) {
        if (isalpha(s[i])) {
            char v = s[i];
            cout << "Введите значение для " << v << ": ";
            string val;
            cin >> val;
            for (int j = 0; j < s.length(); j++) {
                if (s[j] == v) {
                    s.replace(j, 1, val);
                    j += val.length() - 1;
                }
            }
        }
    }
}

bool checkInfix(string s) {
    int bal = 0;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '(') bal++;
        if (s[i] == ')') bal--;
        if (bal < 0) return false;
        if (i > 0 && isOp(s[i]) && isOp(s[i - 1])) return false;
    }
    return bal == 0;
}

void getElements(string s, string arr[], int& count) {
    string num = "";
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == ' ') continue;
        if (isdigit(s[i]) || s[i] == '.' || (s[i] == '-' && (i == 0 || s[i - 1] == '(' || isOp(s[i - 1])))) {
            num += s[i];
        } else {
            if (num != "") {
                arr[count++] = num;
                num = "";
            }
            arr[count++] = string(1, s[i]);
        }
    }
    if (num != "") arr[count++] = num;
}

StringQueue buildRpn(string arr[], int count) {
    cout << "\n--- Сборка ОПЗ ---\n";
    StringQueue q;
    CharNode* st = nullptr;

    for (int i = 0; i < count; i++) {
        string t = arr[i];
        if (t.length() > 1 || isdigit(t[0])) {
            enqueue(q, t);
            cout << "В очередь: " << t << "\n";
        } else if (t == "(") {
            pushChar(st, '(');
            cout << "В стек: (\n";
        } else if (t == ")") {
            while (peekChar(st) != '(' && peekChar(st) != '\0') {
                char op = popChar(st);
                enqueue(q, string(1, op));
                cout << "Из стека в очередь: " << op << "\n";
            }
            popChar(st);
            cout << "Удаляем ( из стека\n";
        } else {
            while (peekChar(st) != '\0' && getWeight(peekChar(st)) >= getWeight(t[0])) {
                char op = popChar(st);
                enqueue(q, string(1, op));
                cout << "Из стека в очередь: " << op << "\n";
            }
            pushChar(st, t[0]);
            cout << "В стек: " << t[0] << "\n";
        }
    }
    while (peekChar(st) != '\0') {
        char op = popChar(st);
        enqueue(q, string(1, op));
        cout << "Остаток из стека: " << op << "\n";
    }
    return q;
}

StringQueue buildDpn(string arr[], int count) {
    cout << "\n--- Сборка ППЗ ---\n";
    StringQueue tq;
    CharNode* st = nullptr;

    for (int i = count - 1; i >= 0; i--) {
        string t = arr[i];
        if (t.length() > 1 || isdigit(t[0])) {
            enqueue(tq, t);
            cout << "Во врем. очередь: " << t << "\n";
        } else if (t == ")") {
            pushChar(st, ')');
            cout << "В стек: )\n";
        } else if (t == "(") {
            while (peekChar(st) != ')' && peekChar(st) != '\0') {
                char op = popChar(st);
                enqueue(tq, string(1, op));
                cout << "Из стека во врем. очередь: " << op << "\n";
            }
            popChar(st);
            cout << "Удаляем ) из стека\n";
        } else {
            while (peekChar(st) != '\0' && getWeight(peekChar(st)) > getWeight(t[0])) {
                char op = popChar(st);
                enqueue(tq, string(1, op));
                cout << "Из стека во врем. очередь: " << op << "\n";
            }
            pushChar(st, t[0]);
            cout << "В стек: " << t[0] << "\n";
        }
    }
    while (peekChar(st) != '\0') {
        char op = popChar(st);
        enqueue(tq, string(1, op));
        cout << "Остаток из стека: " << op << "\n";
    }

    string rev[100];
    int rCount = 0;
    while (tq.head) rev[rCount++] = dequeue(tq);

    StringQueue q;
    for (int i = rCount - 1; i >= 0; i--) enqueue(q, rev[i]);
    return q;
}

double calcRpn(StringQueue q) {
    cout << "\n--- Вычисление ОПЗ ---\n";
    DoubleNode* st = nullptr;
    while (q.head) {
        string t = dequeue(q);
        if (t.length() > 1 || isdigit(t[0])) {
            pushDouble(st, stod(t));
            cout << "В стек: " << t << "\n";
        } else {
            double b = popDouble(st);
            double a = popDouble(st);
            double r = 0;
            if (t == "+") r = a + b;
            if (t == "-") r = a - b;
            if (t == "*") r = a * b;
            if (t == "/") r = a / b;
            pushDouble(st, r);
            cout << "Считаем: " << a << t << b << " = " << r << "\n";
        }
    }
    return popDouble(st);
}

double calcDpn(StringQueue q) {
    cout << "\n--- Вычисление ППЗ ---\n";
    string arr[100];
    int count = 0;
    while (q.head) arr[count++] = dequeue(q);

    DoubleNode* st = nullptr;
    for (int i = count - 1; i >= 0; i--) {
        string t = arr[i];
        if (t.length() > 1 || isdigit(t[0])) {
            pushDouble(st, stod(t));
            cout << "В стек: " << t << "\n";
        } else {
            double a = popDouble(st);
            double b = popDouble(st);
            double r = 0;
            if (t == "+") r = a + b;
            if (t == "-") r = a - b;
            if (t == "*") r = a * b;
            if (t == "/") r = a / b;
            pushDouble(st, r);
            cout << "Считаем: " << a << t << b << " = " << r << "\n";
        }
    }
    return popDouble(st);
}

void printQueue(StringQueue q) {
    StringNode* c = q.head;
    while (c) {
        cout << c->val << " ";
        c = c->next;
    }
    cout << "\n";
}

int main() {
    cout << "Введите выражение: ";
    string s;
    getline(cin, s);

    replaceVars(s);
    cout << "Итоговое выражение: " << s << "\n";

    if (!checkInfix(s)) {
        cout << "Ошибка в выражении.\n";
        return 0;
    }

    string arr[100];
    int count = 0;
    getElements(s, arr, count);

    StringQueue rpn = buildRpn(arr, count);
    cout << "Результат ОПЗ: ";
    printQueue(rpn);
    cout << "Ответ: " << calcRpn(rpn) << "\n";

    StringQueue dpn = buildDpn(arr, count);
    cout << "Результат ППЗ: ";
    printQueue(dpn);
    cout << "Ответ: " << calcDpn(dpn) << "\n";

    return 0;
}