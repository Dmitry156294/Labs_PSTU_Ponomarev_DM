#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;
    cin.ignore();

    char** a = new char*[n];

    for (int i = 0; i < n; i++)
    {
        a[i] = new char[100];
        cin.getline(a[i], 100);
    }

    int count = 0;

    for (int i = 0; i < n; i++)
    {
        int j = 0;
        while (a[i][j] != '\0') j++;

        if (j > 0 && a[i][0] == 'a' && a[i][j-1] == 'a')
        {
            delete[] a[i];
        }
        else
        {
            a[count] = a[i];
            count++;
        }
    }

    cout << "Result:" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << a[i] << endl;
        delete[] a[i];
    }

    delete[] a;

    return 0;
}
