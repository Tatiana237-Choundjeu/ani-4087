#include <iostream>
#include <cstdlib>

using namespace std;

int moduloPositif(int valeur)
{
    return ((valeur % 4) + 4) % 4;
}

void tourner(int a, int b, int k, int &x, int &z)
{
    k = moduloPositif(k);

    if (k == 0)
    {
        x = a;
        z = b;
    }
    else if (k == 1)
    {
        x = b;
        z = -a;
    }
    else if (k == 2)
    {
        x = -a;
        z = -b;
    }
    else
    {
        x = -b;
        z = a;
    }
}

bool estVu(int x, int z, int hx, int hz, int avantX, int avantZ,
           int droiteX, int droiteZ)
{
    int vx = x - hx;
    int vz = z - hz;

    int F = vx * avantX + vz * avantZ;
    int G = vx * droiteX + vz * droiteZ;

    return F > 0 && abs(G) <= F;
}

int main()
{
    int mx, mz, bx, bz, tx, tz, ax, az;
    cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az;

    int N;
    cin >> N;

    int compteMonde = 0;
    int compteCorps = 0;
    int compteMain = 0;
    int compteTete = 0;

    for (int t = 1; t <= N; t++)
    {
        int hx, hz, hk, px, pz, pk;
        cin >> hx >> hz >> hk >> px >> pz >> pk;

        hk = moduloPositif(hk);
        pk = moduloPositif(pk);

        int avantX[] = {0, -1, 0, 1};
        int avantZ[] = {-1, 0, 1, 0};

        int droiteX[] = {1, 0, -1, 0};
        int droiteZ[] = {0, -1, 0, 1};

        int panneauMainX, panneauMainZ;
        tourner(ax, az, pk, panneauMainX, panneauMainZ);

        panneauMainX += px;
        panneauMainZ += pz;

        int panneauTeteX, panneauTeteZ;
        tourner(tx, tz, hk, panneauTeteX, panneauTeteZ);

        panneauTeteX += hx;
        panneauTeteZ += hz;

        int positionsX[] = {
            mx,
            hx + bx,
            panneauMainX,
            panneauTeteX
        };

        int positionsZ[] = {
            mz,
            hz + bz,
            panneauMainZ,
            panneauTeteZ
        };

        const char *ancrages[] = {
            "MONDE",
            "CORPS",
            "MAIN",
            "TETE"
        };

        bool visibilite[4];

        for (int i = 0; i < 4; i++)
        {
            visibilite[i] = estVu(
                positionsX[i],
                positionsZ[i],
                hx,
                hz,
                avantX[hk],
                avantZ[hk],
                droiteX[hk],
                droiteZ[hk]
            );

            cout << t << " " << ancrages[i] << " "
                 << positionsX[i] << " " << positionsZ[i] << " "
                 << (visibilite[i] ? "VU" : "HORS") << "\n";
        }

        if (visibilite[0]) compteMonde++;
        if (visibilite[1]) compteCorps++;
        if (visibilite[2]) compteMain++;
        if (visibilite[3]) compteTete++;
    }

    cout << "VU MONDE " << compteMonde
         << " CORPS " << compteCorps
         << " MAIN " << compteMain
         << " TETE " << compteTete << "\n";

    return 0;
}
