#include <iostream>
using namespace std;

struct Node
{
    char s[100];
    Node* next;
    Node* prev;
};

struct List
{
    Node* head;
    Node* tail;
    bool two;
};

void add(List& l, int n, char s[])
{
    Node* p = new Node;
    int i = 0;

    while (s[i] != '\0')
    {
        (*p).s[i] = s[i];
        i++;
    }
    (*p).s[i] = '\0';

    (*p).next = NULL;
    (*p).prev = NULL;

    if (l.head == NULL)
        l.head = l.tail = p;
    else if (n == 0)
    {
        (*p).next = l.head;
        if (l.two) (*l.head).prev = p;
        l.head = p;
    }
    else
    {
        Node* q = l.head;

        for (i = 0; i < n - 1 && (*q).next != NULL; i++)
            q = (*q).next;

        (*p).next = (*q).next;
        (*p).prev = q;

        if ((*q).next != NULL && l.two)
            (*(*q).next).prev = p;

        (*q).next = p;

        if ((*p).next == NULL)
            l.tail = p;
    }
}

void del(List& l, int n)
{
    Node* p = l.head;
    Node* q = NULL;

    for (int i = 0; i < n && p != NULL; i++)
    {
        q = p;
        p = (*p).next;
    }

    if (p == NULL) return;

    if (q == NULL)
        l.head = (*p).next;
    else
        (*q).next = (*p).next;

    if ((*p).next != NULL && l.two)
        (*(*p).next).prev = q;

    if (p == l.tail)
        l.tail = q;

    delete p;
}

void print(List l)
{
    for (Node* p = l.head; p != NULL; p = (*p).next)
        cout << (*p).s << " ";

    cout << endl;
}

void findAdd(List& l, char key[], char s[], bool after)
{
    for (Node* p = l.head; p != NULL; p = (*p).next)
    {
        int i = 0;

        while ((*p).s[i] == key[i] && (*p).s[i] != '\0')
            i++;

        if ((*p).s[i] == key[i])
        {
            int n = 0;
            Node* q = l.head;

            while (q != p)
            {
                q = (*q).next;
                n++;
            }

            add(l, n + after, s);
            return;
        }
    }
}

void sort(List& l, bool up)
{
    if (l.head == NULL) return;

    Node* p = (*l.head).next;

    while (p != NULL)
    {
        char s[100];
        int i = 0;

        while ((*p).s[i] != '\0')
        {
            s[i] = (*p).s[i];
            i++;
        }
        s[i] = '\0';

        Node* q = p;
        p = (*p).next;

        while (q != l.head)
        {
            Node* prev = (*q).prev;

            if (!l.two) break;

            i = 0;
            while ((*prev).s[i] == s[i] && (*prev).s[i] != '\0')
                i++;

            if ((up && (*prev).s[i] <= s[i]) ||
                (!up && (*prev).s[i] >= s[i]))
                break;

            i = 0;
            while ((*prev).s[i] != '\0')
            {
                (*q).s[i] = (*prev).s[i];
                i++;
            }
            (*q).s[i] = '\0';

            q = prev;
        }

        i = 0;
        while (s[i] != '\0')
        {
            (*q).s[i] = s[i];
            i++;
        }
        (*q).s[i] = '\0';
    }
}

void clear(List& l)
{
    while (l.head != NULL)
        del(l, 0);
}

void doubleList(List& l)
{
    Node* p = l.head;

    while (p != NULL)
    {
        char s[100];
        int i = 0;

        while ((*p).s[i] != '\0')
        {
            s[i] = (*p).s[i];
            i++;
        }
        s[i] = '\0';

        p = (*p).next;
        add(l, 100000, s);
    }
}

int main()
{
    List a = {NULL, NULL, false};
    List b = {NULL, NULL, true};

    int n, k, i, c;
    char s[100], key[100];

    cout << "Kolichestvo elementov: ";
    cin >> n;

    for (i = 0; i < n; i++)
    {
        cin >> s;
        add(a, i, s);
        add(b, i, s);
    }

    do
    {
        cout << "\n1 - Pechat";
        cout << "\n2 - Dobavit v nachalo";
        cout << "\n3 - Dobavit v konec";
        cout << "\n4 - Dobavit po indeksu";
        cout << "\n5 - Dobavit pered elementom";
        cout << "\n6 - Dobavit posle elementa";
        cout << "\n7 - Udalit K elementov";
        cout << "\n8 - Dobavit K elementov";
        cout << "\n9 - Sortirovka po vozrastaniyu";
        cout << "\n10 - Sortirovka po ubivaniyu";
        cout << "\n11 - Udvoenie spiska";
        cout << "\n0 - Vyhod\n";

        cin >> c;

        if (c >= 2 && c <= 4)
        {
            i = 0;

            if (c == 3) i = 100000;

            if (c == 4)
            {
                cout << "Indeks: ";
                cin >> i;
            }

            cout << "Stroka: ";
            cin >> s;

            add(a, i, s);
            add(b, i, s);
        }

        if (c == 5 || c == 6)
        {
            cout << "Ishodnyy element: ";
            cin >> key;
            cout << "Novaya stroka: ";
            cin >> s;

            findAdd(a, key, s, c == 6);
            findAdd(b, key, s, c == 6);
        }

        if (c == 7 || c == 8)
        {
            cout << "Indeks i K: ";
            cin >> i >> k;

            for (int j = 0; j < k; j++)
            {
                if (c == 7)
                {
                    del(a, i);
                    del(b, i);
                }
                else
                {
                    cout << "Stroka: ";
                    cin >> s;
                    add(a, i + j, s);
                    add(b, i + j, s);
                }
            }
        }

        if (c == 9 || c == 10)
        {
            sort(a, c == 9);
            sort(b, c == 9);
        }

        if (c == 11)
        {
            doubleList(a);
            doubleList(b);
        }

        if (c != 0)
        {
            cout << "\nOdnosvyaznyy spisok: ";
            print(a);

            cout << "Dv svyaznyy spisok: ";
            print(b);
        }

    } while (c != 0);

    clear(a);
    clear(b);

    return 0;
}