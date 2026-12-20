#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node* next;
};

struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

void push(Queue& q, int val)
{
    Node* node = new Node;
    node->val = val;
    node->next = nullptr;
    if (q.tail == nullptr)
    {
        q.head = q.tail = node;
    }
    else
    {
        q.tail->next = node;
        q.tail = node;
    }
    q.size++;
}

int pop(Queue& q)
{
    int val = q.head->val;
    Node* del = q.head;
    q.head = q.head->next;
    if (q.head == nullptr)
    {
        q.tail = nullptr;
    }
    delete del;
    q.size--;
    return val;
}

void print(Queue& q)
{
    Node* cur = q.head;
    while (cur != nullptr)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << endl;
}

void addEnd(Queue& q, int val)
{
    push(q, val);
}

void addIndex(Queue& q, int idx, int val)
{
    int count = q.size;
    for (int i = 0; i < idx && i < count; i++)
    {
        push(q, pop(q));
    }
    push(q, val);
    for (int i = idx; i < count; i++)
    {
        push(q, pop(q));
    }
}

void addStart(Queue& q, int val)
{
    addIndex(q, 0, val);
}

void addBefore(Queue& q, int target, int val)
{
    int count = q.size;
    bool done = false;
    for (int i = 0; i < count; i++)
    {
        int cur = pop(q);
        if (cur == target && !done)
        {
            push(q, val);
            done = true;
        }
        push(q, cur);
    }
}

void addAfter(Queue& q, int target, int val)
{
    int count = q.size;
    bool done = false;
    for (int i = 0; i < count; i++)
    {
        int cur = pop(q);
        push(q, cur);
        if (cur == target && !done)
        {
            push(q, val);
            done = true;
        }
    }
}

void delIndex(Queue& q, int idx)
{
    int count = q.size;
    for (int i = 0; i < count; i++)
    {
        int cur = pop(q);
        if (i != idx)
        {
            push(q, cur);
        }
    }
}

void sort(Queue& q)
{
    if (q.head == nullptr)
    {
        return;
    }

    Node* sorted = nullptr;
    Node* cur = q.head;
    while (cur != nullptr)
    {
        Node* next = cur->next;
        if (sorted == nullptr || cur->val < sorted->val)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Node* pos = sorted;
            while (pos->next != nullptr && pos->next->val < cur->val)
            {
                pos = pos->next;
            }
            cur->next = pos->next;
            pos->next = cur;
        }
        cur = next;
    }

    q.head = sorted;
    Node* last = q.head;
    while (last->next != nullptr)
    {
        last = last->next;
    }
    q.tail = last;
}

void dup(Queue& q)
{
    int count = q.size;
    for (int i = 0; i < count; i++)
    {
        int val = pop(q);
        push(q, val);
        push(q, val);
    }
}

int main()
{
    Queue q;
    int count, val, idx, target, k;

    cout << "1. Сколько элементов создать: ";
    cin >> count;
    cout << "Введите элементы: ";
    for (int i = 0; i < count; i++)
    {
        cin >> val;
        addEnd(q, val);
    }
    print(q);

    cout << "2. Введите число в начало: ";
    cin >> val;
    addStart(q, val);
    cout << "Введите число в конец: ";
    cin >> val;
    addEnd(q, val);
    cout << "Введите индекс и число: ";
    cin >> idx >> val;
    addIndex(q, idx, val);
    print(q);

    cout << "3. Введите число, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    addBefore(q, target, val);
    cout << "Введите число, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    addAfter(q, target, val);
    print(q);

    cout << "4. Введите начальный индекс и количество K: ";
    cin >> idx >> k;
    for (int i = 0; i < k; i++)
    {
        delIndex(q, idx);
    }
    cout << "Введите " << k << " новых чисел для вставки: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addIndex(q, idx + i, val);
    }
    print(q);

    cout << "6. Сортировка вставками:" << endl;
    sort(q);
    print(q);

    cout << "7. Удвоение:" << endl;
    dup(q);
    print(q);

    cout << "8. Введите количество K элементов для удаления: ";
    cin >> k;
    cout << "Введите " << k << " индексов (по убыванию): ";
    for (int i = 0; i < k; i++)
    {
        cin >> idx;
        delIndex(q, idx);
    }
    cout << "Введите " << k << " чисел в начало: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addStart(q, val);
    }
    print(q);

    return 0;
}
