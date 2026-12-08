
#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    char line[200], first[200], word[200];

    ofstream out("F1.txt");

    cout << "Enter 10 lines:" << endl;

    for (int i = 0; i < 10; i++)
    {
        cin.getline(line, 200);
        out << line << endl;
    }

    out.close();

    ifstream in("F1.txt");
    in >> first;
    in.close();

    in.open("F1.txt");
    ofstream f2("F2.txt");

    while (in.getline(line, 200))
    {
        int i = 0;
        bool found = false;

        while (line[i] != '\0')
        {
            while (line[i] == ' ' || line[i] == '\t')
                i++;

            int k = 0;

            while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t')
                word[k++] = line[i++];

            word[k] = '\0';

            bool same = true;
            k = 0;

            while (first[k] != '\0' || word[k] != '\0')
            {
                if (first[k] != word[k])
                    same = false;
                k++;
            }

            if (same)
                found = true;
        }

        if (!found)
            f2 << line << endl;
    }

    in.close();
    f2.close();

    ifstream result("F2.txt");

    int count = 0;

    if (result.getline(line, 200))
    {
        for (int i = 0; line[i] != '\0'; i++)
        {
            char c = line[i];

            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
            {
                if (c != 'a' && c != 'e' && c != 'i' &&
                    c != 'o' && c != 'u' && c != 'y' &&
                    c != 'A' && c != 'E' && c != 'I' &&
                    c != 'O' && c != 'U' && c != 'Y')
                    count++;
            }
        }
    }

    result.close();

    cout << "Consonants: " << count << endl;

    return 0;
}
