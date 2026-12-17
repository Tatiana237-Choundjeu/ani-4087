#include <iostream>
#include <cmath>
#include <cstdlib>

using namespace std;

int moduloPositif(int k)
{
    return ((k % 4) + 4) % 4;
}

long long distanceEntiere(long long vx, long long vz)
{
    long long carre = vx * vx + vz * vz;

    long long distance = static_cast<long long>(
        sqrt(static_cast<long double>(carre))
    );

    while ((distance + 1) * (distance + 1) <= carre)
    {
        distance++;
    }

    while (distance * distance > carre)
    {
        distance--;
    }

    return distance;
}

string determinerCote(long long vx, long long vz,
                      int droiteX, int droiteZ)
{
    long long R = vx * droiteX + vz * droiteZ;

    if (R > 0)
    {
        return "DROITE";
    }
    else if (R < 0)
    {
        return "GAUCHE";
    }

    return "AXE";
}

int main()
{
    long long sx, sz;
    cin >> sx >> sz;

    int N;
    cin >> N;

    long long decalageX = 0;
    long long decalageZ = 0;

    long long ecartMax = 0;

    for (int t = 1; t <= N; t++)
    {
        long long hx, hz, mx, mz;
        int k;

        cin >> hx >> hz >> k >> mx >> mz;

        // Mise à jour du décalage du monde.
        decalageX += mx;
        decalageZ += mz;

        // Normalisation du lacet.
        k = moduloPositif(k);

        // Vecteur droite selon le lacet.
        int droiteX[] = {1, 0, -1, 0};
        int droiteZ[] = {0, -1, 0, 1};

        // Position de l'auditeur AVEC le décalage.
        long long avecX = hx + decalageX;
        long long avecZ = hz + decalageZ;

        // Position de l'auditeur SANS le décalage.
        long long sansX = hx;
        long long sansZ = hz;

        // Vecteurs allant des auditeurs vers la source.
        long long vxAvec = sx - avecX;
        long long vzAvec = sz - avecZ;

        long long vxSans = sx - sansX;
        long long vzSans = sz - sansZ;

        // Distances entières.
        long long distAvec = distanceEntiere(vxAvec, vzAvec);
        long long distSans = distanceEntiere(vxSans, vzSans);

        // Détermination des côtés.
        string coteAvec = determinerCote(
            vxAvec, vzAvec, droiteX[k], droiteZ[k]
        );

        string coteSans = determinerCote(
            vxSans, vzSans, droiteX[k], droiteZ[k]
        );

        cout << t << " AVEC " << distAvec << " " << coteAvec
             << " SANS " << distSans << " " << coteSans << "\n";

        // Calcul du plus grand écart entre les distances.
        long long ecart = abs(distAvec - distSans);

        if (ecart > ecartMax)
        {
            ecartMax = ecart;
        }
    }

    cout << "ECART_MAX " << ecartMax << "\n";

    return 0;
}
