#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

struct F {
    char name[40], dir[40], country[40];
    float profit;
} f1, a[100];

FILE *f, *t;
int i, n, k;
char nm[40];

int main() {
    f = fopen("f.dat", "wb");
    for (i = 0; i < 5; i++) {
        cin >> f1.name >> f1.dir >> f1.country >> f1.profit;
        fwrite(&f1, sizeof(F), 1, f);
    }
    fclose(f);

    f = fopen("f.dat", "rb");
    while (fread(&f1, sizeof(F), 1, f) == 1)
        cout << f1.name << " " << f1.dir << " " << f1.country << " " << f1.profit << "\n";
    fclose(f);

    f = fopen("f.dat", "rb");
    t = fopen("tmp.dat", "wb");
    n = 0;
    while (fread(&a[n], sizeof(F), 1, f) == 1) n++;
    for (i = 0; i < n - 2; i++)
        fwrite(&a[i], sizeof(F), 1, t);
    fclose(f); fclose(t);
    remove("f.dat"); rename("tmp.dat", "f.dat");

    cout << "После какого названия: "; cin >> nm;
    cin >> f1.name >> f1.dir >> f1.country >> f1.profit;

    f = fopen("f.dat", "rb");
    t = fopen("tmp.dat", "wb");
    n = 0;
    while (fread(&a[n], sizeof(F), 1, f) == 1) n++;
    for (i = 0; i < n; i++) {
        fwrite(&a[i], sizeof(F), 1, t);
        if (strcmp(a[i].name, nm) == 0)
            fwrite(&f1, sizeof(F), 1, t);
    }
    fclose(f); fclose(t);
    remove("f.dat"); rename("tmp.dat", "f.dat");
    f = fopen("f.dat", "rb");
    while (fread(&f1, sizeof(F), 1, f) == 1)
        cout << f1.name << " " << f1.dir << " " << f1.country << " " << f1.profit << "\n";
    fclose(f);

    return 0;
}