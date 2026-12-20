#include <iostream>
using namespace std;

struct Node
{
    int x;
    Node* next;
};

Node* top = nullptr;

void push(int x)
{
    Node* p = new Node;
    p->x = x;
    p->next = top;
    top = p;
}

void pop()
{
    Node* p = top;
    if(top != nullptr)
    {
        top=top->next;
        delete p;
    }
}

void print()
{
    Node* p = top;
    while(p != nullptr)
    {
        cout<<p->x<<" ";
        p = p->next;
    }
}

int main()
{
    Node* top = nullptr;
    push(42);
    push(30);
    push(67);
    push(52);

    pop();

    print();

    return 0;
}