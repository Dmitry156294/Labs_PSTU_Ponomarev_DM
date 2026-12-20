#include <iostream>
using namespace std;

int dataArr[100], nextArr[100], prevArr[100], head = -1, freeIdx = 0;

void print()
{
    int cur = head;
    while (cur != -1)
    {
        cout << dataArr[cur] << " ";
        cur = nextArr[cur];
    }
    cout << endl;
}

void addStart(int val)
{
    int node = freeIdx++;
    dataArr[node] = val;
    prevArr[node] = -1;
    nextArr[node] = head;
    if (head != -1)
    {
        prevArr[head] = node;
    }
    head = node;
}

void addEnd(int val)
{
    if (head == -1)
    {
        addStart(val);
        return;
    }

    int cur = head;
    while (nextArr[cur] != -1)
    {
        cur = nextArr[cur];
    }

    int node = freeIdx++;
    dataArr[node] = val;
    nextArr[node] = -1;
    prevArr[node] = cur;
    nextArr[cur] = node;
}

void addIndex(int idx, int val)
{
    if (idx <= 0 || head == -1)
    {
        addStart(val);
        return;
    }

    int cur = head;
    for (int i = 0; i < idx - 1 && nextArr[cur] != -1; i++)
    {
        cur = nextArr[cur];
    }

    int node = freeIdx++;
    dataArr[node] = val;
    nextArr[node] = nextArr[cur];
    prevArr[node] = cur;
    if (nextArr[cur] != -1)
    {
        prevArr[nextArr[cur]] = node;
    }
    nextArr[cur] = node;
}

void addBefore(int target, int val)
{
    if (head == -1 || dataArr[head] == target)
    {
        addStart(val);
        return;
    }

    int cur = head;
    while (cur != -1 && dataArr[cur] != target)
    {
        cur = nextArr[cur];
    }

    if (cur != -1)
    {
        int node = freeIdx++;
        dataArr[node] = val;
        nextArr[node] = cur;
        prevArr[node] = prevArr[cur];
        nextArr[prevArr[cur]] = node;
        prevArr[cur] = node;
    }
}

void addAfter(int target, int val)
{
    int cur = head;
    while (cur != -1 && dataArr[cur] != target)
    {
        cur = nextArr[cur];
    }

    if (cur != -1)
    {
        int node = freeIdx++;
        dataArr[node] = val;
        nextArr[node] = nextArr[cur];
        prevArr[node] = cur;
        if (nextArr[cur] != -1)
        {
            prevArr[nextArr[cur]] = node;
        }
        nextArr[cur] = node;
    }
}

void delIndex(int idx)
{
    int cur = head;
    for (int i = 0; i < idx && cur != -1; i++)
    {
        cur = nextArr[cur];
    }

    if (cur == -1)
    {
        return;
    }

    if (prevArr[cur] != -1)
    {
        nextArr[prevArr[cur]] = nextArr[cur];
    }
    else
    {
        head = nextArr[cur];
    }

    if (nextArr[cur] != -1)
    {
        prevArr[nextArr[cur]] = prevArr[cur];
    }
}

void sort()
{
    if (head == -1)
    {
        return;
    }

    for (int cur = nextArr[head]; cur != -1; cur = nextArr[cur])
    {
        int val = dataArr[cur];
        int pos = prevArr[cur];
        while (pos != -1 && dataArr[pos] > val)
        {
            dataArr[nextArr[pos]] = dataArr[pos];
            pos = prevArr[pos];
        }

        if (pos != -1)
        {
            dataArr[nextArr[pos]] = val;
        }
        else
        {
            dataArr[head] = val;
        }
    }
}

void dup()
{
    int cur = head;
    while (cur != -1)
    {
        int node = freeIdx++;
        dataArr[node] = dataArr[cur];
        nextArr[node] = nextArr[cur];
        prevArr[node] = cur;
        if (nextArr[cur] != -1)
        {
            prevArr[nextArr[cur]] = node;
        }
        nextArr[cur] = node;
        cur = nextArr[node];
    }
}

int main()
{
    int count, val, idx, target, k;

    cout << "1. Сколько элементов создать: ";
    cin >> count;
    cout << "Введите элементы: ";
    for (int i = 0; i < count; i++)
    {
        cin >> val;
        addEnd(val);
    }
    print();

    cout << "2. Введите число в начало: ";
    cin >> val;
    addStart(val);
    cout << "Введите число в конец: ";
    cin >> val;
    addEnd(val);
    cout << "Введите индекс и число: ";
    cin >> idx >> val;
    addIndex(idx, val);
    print();

    cout << "3. Введите число, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    addBefore(target, val);
    cout << "Введите число, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    addAfter(target, val);
    print();

    cout << "4. Введите начальный индекс и количество K: ";
    cin >> idx >> k;
    for (int i = 0; i < k; i++)
    {
        delIndex(idx);
    }
    cout << "Введите " << k << " новых чисел для вставки: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addIndex(idx + i, val);
    }
    print();

    cout << "6. Сортировка вставками:" << endl;
    sort();
    print();

    cout << "7. Удвоение:" << endl;
    dup();
    print();

    cout << "8. Введите количество K элементов для удаления: ";
    cin >> k;
    cout << "Введите " << k << " индексов (по убыванию): ";
    for (int i = 0; i < k; i++)
    {
        cin >> idx;
        delIndex(idx);
    }
    cout << "Введите " << k << " чисел в начало: ";
    for (int i = 0; i < k; i++)
    {
        cin >> val;
        addStart(val);
    }
    print();

    return 0;
}
