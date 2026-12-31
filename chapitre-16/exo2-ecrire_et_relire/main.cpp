#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int sixPerdus = 0;
    int sixDifferents = 0;
    int neufPerdus = 0;
    int neufDifferents = 0;

    for (int i = 1; i <= n; ++i)
    {
        string valeur;
        cin >> valeur;

        float v = strtof(valeur.c_str(), nullptr);

        char t6[64];
        char t6Relu[64];

        char t9[64];
        char t9Relu[64];

        // Écriture avec 6 chiffres significatifs
        snprintf(t6, sizeof(t6), "%.*g", 6, v);

        float r6 = strtof(t6, nullptr);

        snprintf(t6Relu, sizeof(t6Relu), "%.*g", 6, r6);

        bool garde6 = (r6 == v);
        bool meme6 = (string(t6) == string(t6Relu));

        if (!garde6)
            ++sixPerdus;

        if (!meme6)
            ++sixDifferents;

        // Écriture avec 9 chiffres significatifs
        snprintf(t9, sizeof(t9), "%.*g", 9, v);

        float r9 = strtof(t9, nullptr);

        snprintf(t9Relu, sizeof(t9Relu), "%.*g", 9, r9);

        bool garde9 = (r9 == v);
        bool meme9 = (string(t9) == string(t9Relu));

        if (!garde9)
            ++neufPerdus;

        if (!meme9)
            ++neufDifferents;

        cout << i << " "
             << t6 << " "
             << (garde6 ? "GARDE" : "PERDU") << " "
             << (meme6 ? "MEME" : "DIFFERENT") << " "
             << t9 << " "
             << (garde9 ? "GARDE" : "PERDU") << " "
             << (meme9 ? "MEME" : "DIFFERENT")
             << '\n';
    }

    cout << "SIX PERDUS " << sixPerdus
         << " DIFFERENTS " << sixDifferents << '\n';

    cout << "NEUF PERDUS " << neufPerdus
         << " DIFFERENTS " << neufDifferents << '\n';

    return 0;
}
