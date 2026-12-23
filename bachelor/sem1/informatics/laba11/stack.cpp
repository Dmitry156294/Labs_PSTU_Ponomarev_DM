#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node* next;
};

void push(Node*& top, int val)
{
    Node* node = new Node;
    node->val = val;
    node->next = top;
    top = node;
}

int pop(Node*& top)
{
    int val = top->val;
    Node* del = top;
    top = top->next;
    delete del;
    return val;
}

void print(Node* top)
{
    Node* cur = top;
    while (cur != nullptr)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << endl;
}

void addStart(Node*& top, int val)
{
    push(top, val);
}

void addEnd(Node*& top, int val)
{
    Node* temp = nullptr;
    while (top != nullptr)
    {
        push(temp, pop(top));
    }
    push(top, val);
    while (temp != nullptr)
    {
        push(top, pop(temp));
    }
}

void addIndex(Node*& top, int idx, int val)
{
    Node* temp = nullptr;
    for (int i = 0; i < idx && top != nullptr; i++)
    {
        push(temp, pop(top));
    }
    push(top, val);
    while (temp != nullptr)
    {
        push(top, pop(temp));
    }
}

void addBefore(Node*& top, int target, int val)
{
    Node* temp = nullptr;
    while (top != nullptr && top->val != target)
    {
        push(temp, pop(top));
    }
    if (top != nullptr)
    {
        push(top, val);
    }
    while (temp != nullptr)
    {
        push(top, pop(temp));
    }
}

void addAfter(Node*& top, int target, int val)
{
    Node* temp = nullptr;
    while (top != nullptr && top->val != target)
    {
        push(temp, pop(top));
    }
    if (top != nullptr)
    {
        push(temp, pop(top));
        push(top, val);
    }
    while (temp != nullptr)
    {
        push(top, pop(temp));
    }
}

void delIndex(Node*& top, int idx)
{
    Node* temp = nullptr;
    for (int i = 0; i < idx && top != nullptr; i++)
    {
        push(temp, pop(top));
    }
    if (top != nullptr)
    {
        pop(top);
    }
    while (temp != nullptr)
    {
        push(top, pop(temp));
    }
}

void sort(Node*& top)
{
    Node* sorted = nullptr;
    while (top != nullptr)
    {
        int val = pop(top);
        while (sorted != nullptr && sorted->val < val)
        {
            push(top, pop(sorted));
        }
        push(sorted, val);
    }
    top = sorted;
}

void dup(Node*& top)
{
    Node* temp = nullptr;
    while (top != nullptr)
    {
        push(temp, pop(top));
    }
    while (temp != nullptr)
    {
        int val = pop(temp);
        push(top, val);
        push(top, val);
    }
}

int main()
{
    Node* top = nullptr;
    int count, val, idx, target, k;

    cout << "1. Сколько элементов создать: ";
    cin >> count;
    cout << "Введите элементы: ";
    for (int i = 0; i < count; i++)
    {
        cin >> val;
        addEnd(top, val);
    }
    print(top);

    cout << "2. Введите число в начало (на вершину): ";
    cin >> val;
    addStart(top, val);
    cout << "Введите число в конец (на дно): ";
    cin >> val;
    addEnd(top, val);
    cout << "Введите индекс и число: ";
    cin >> idx >> val;
    addIndex(top, idx, val);
    print(top);

    cout << "3. Введите число, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    addBefore(top, target, val);
    cout << "Введите число, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    addAfter(top, target, val);
    print(top);

    cout << "4. Введите начальный индекс и количество K: ";
    cin >> idx >> k;
    for (int i = 0; i < k; i++)
    {
        delIndex(top, idx);
    }
    cout << "Введите " << k << " новых чисел для вставки: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addIndex(top, idx + i, val);
    }
    print(top);

    cout << "6. Сортировка вставками:" << endl;
    sort(top);
    print(top);

    cout << "7. Удвоение:" << endl;
    dup(top);
    print(top);

    cout << "8. Введите количество K элементов для удаления: ";
    cin >> k;
    cout << "Введите " << k << " индексов (по убыванию): ";
    for (int i = 0; i < k; i++)
    {
        cin >> idx;
        delIndex(top, idx);
    }
    cout << "Введите " << k << " чисел в начало: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addStart(top, val);
    }
    print(top);

    return 0;
}
