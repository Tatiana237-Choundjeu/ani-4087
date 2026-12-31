#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Paquet
{
    long long numero;
    long long position;
};

int main()
{
    int N;
    cin >> N;

    vector<Paquet> paquets(N);

    for (int i = 0; i < N; i++)
    {
        cin >> paquets[i].numero >> paquets[i].position;
    }

    long long dernierNumeroSans = -1;
    long long dernierePositionSans = 0;

    long long dernierNumeroAvec = -1;
    long long dernierePositionAvec = 0;

    long long bondsSans = 0;
    long long bondsAvec = 0;

    long long reculMaxSans = 0;
    long long reculMaxAvec = 0;

    long long maximumRecu = -1;
    long long desordre = 0;
    long long jetes = 0;

    bool premierSans = true;
    bool premierAvec = true;

    for (int i = 0; i < N; i++)
    {
        long long n = paquets[i].numero;
        long long x = paquets[i].position;

        cout << i + 1 << " " << n << " SANS " << x << " AVEC ";

        if (!premierSans)
        {
            if (n < dernierNumeroSans)
            {
                bondsSans++;
            }

            if (x < dernierePositionSans)
            {
                reculMaxSans = max(reculMaxSans,
                                   dernierePositionSans - x);
            }
        }

        dernierNumeroSans = n;
        dernierePositionSans = x;
        premierSans = false;

        if (premierAvec || n >= dernierNumeroAvec)
        {
            if (!premierAvec)
            {
                if (n < dernierNumeroAvec)
                {
                    bondsAvec++;
                }

                if (x < dernierePositionAvec)
                {
                    reculMaxAvec = max(reculMaxAvec,
                                       dernierePositionAvec - x);
                }
            }

            dernierNumeroAvec = n;
            dernierePositionAvec = x;
            premierAvec = false;

            cout << x << '\n';
        }
        else
        {
            jetes++;
            cout << "JETE\n";
        }

        if (maximumRecu != -1 && n < maximumRecu)
        {
            desordre++;
        }

        maximumRecu = max(maximumRecu, n);
    }

    cout << "BONDS SANS " << bondsSans
         << " AVEC " << bondsAvec << '\n';

    cout << "RECUL_MAX SANS " << reculMaxSans
         << " AVEC " << reculMaxAvec << '\n';

    cout << "DESORDRE " << desordre
         << " SUR " << N << '\n';

    cout << "JETES " << jetes << '\n';

    return 0;
}
