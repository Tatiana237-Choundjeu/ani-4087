#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, C;
    cin >> L >> C;

    long long px, pz, nx, nz, h;
    cin >> px >> pz >> nx >> nz >> h;

    int P;
    cin >> P;

    const long double PI = acosl(-1.0L);

    long double D = static_cast<long double>(L) / C;

    int compteurLisible = 0;

    long double distanceMax = 0.0L;
    bool positionValide = false;

    cout << fixed << setprecision(1);

    for (int i = 1; i <= P; i++)
    {
        long long x, z;
        cin >> x >> z;

        long long vx = x - px;
        long long vz = z - pz;

        // Vérifier si le visiteur est derrière le panneau
        long long produit = vx * nx + vz * nz;

        if (produit <= 0)
        {
            cout << i << " DOS\n";
            continue;
        }

        // Calcul de la distance au carré
        long long distanceCarree = vx * vx + vz * vz;

        // Vérifier si le visiteur est trop proche
        if (distanceCarree < 250000)
        {
            cout << i << " " << 0 << " TROP_PRES\n";
            continue;
        }

        // Calcul de la distance réelle
        long double distance = sqrtl(
            static_cast<long double>(distanceCarree)
        );

        // Conserver la plus grande distance valide
        if (!positionValide || distance > distanceMax)
        {
            distanceMax = distance;
            positionValide = true;
        }

        // Calcul de l'angle apparent en radians
        long double angle = 2.0L * atanl(
            static_cast<long double>(h) / (2.0L * distance)
        );

        // Conversion en degrés
        long double angleDegres = angle * 180.0L / PI;

        // Nombre de pixels occupés par une lettre
        long double pixels = angleDegres * D;

        // Déterminer la lisibilité
        string verdict;

        if (pixels < 12.0L)
        {
            verdict = "ILLISIBLE";
        }
        else if (pixels < 20.0L)
        {
            verdict = "PENIBLE";
        }
        else
        {
            verdict = "LISIBLE";
            compteurLisible++;
        }

        // Distance arrondie au millimètre
        long long d = llroundl(distance);

        cout << i << " "
             << d << " "
             << pixels << " "
             << verdict << "\n";
    }

    // Nombre de positions lisibles
    cout << "LISIBLE " << compteurLisible
         << " SUR " << P << "\n";

    // Calcul de la hauteur minimale nécessaire
    if (!positionValide)
    {
        cout << "HAUTEUR_MIN AUCUNE\n";
    }
    else
    {
        long double A = 20.0L / D;

        long double angleMinimum = A * PI / 180.0L;

        long double hauteurMin = 2.0L * distanceMax
                               * tanl(angleMinimum / 2.0L);

        long long m = static_cast<long long>(ceill(hauteurMin));

        cout << "HAUTEUR_MIN " << m << "\n";
    }

    return 0;
}
