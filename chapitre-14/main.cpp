#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <set>
#include <utility>

using namespace std;

int main()
{
    int hx, hy, hz;
    cin >> hx >> hy >> hz;

    int sx, sy, sz;
    cin >> sx >> sy >> sz;

    string mode;
    cin >> mode;

    int N;
    cin >> N;

    const double PI = acos(-1.0);

    // Vecteur de la tete vers la source, en metres
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;

    // Distance entre la tete et la source
    double dist = sqrt(vx * vx + vy * vy + vz * vz);

    // Attenuation avec un plancher de 1 metre
    double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    int premierLacet = 0;

    // Ensemble des couples de gains arrondis
    set<pair<int, int>> couples;

    cout << fixed << setprecision(3);

    for (int i = 0; i < N; i++)
    {
        int lacet;
        cin >> lacet;

        if (i == 0)
        {
            premierLacet = lacet;
        }

        // Choix du lacet selon le mode
        int angle = lacet;

        if (mode == "FIGEE")
        {
            angle = premierLacet;
        }

        // Conversion en radians
        double radians = angle * PI / 180.0;

        // Calcul du cosinus et du sinus
        double cosL = cos(radians);
        double sinL = sin(radians);

        double g, d;

        if (dist == 0.0)
        {
            g = 1.0;
            d = 1.0;
        }
        else
        {
            // Calcul de la position laterale de la source
            double c = (vx * cosL - vz * sinL) / dist;

            // Protection contre les petites erreurs numeriques
            c = max(-1.0, min(1.0, c));

            // Gains des oreilles gauche et droite
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        // Arrondi au millieme
        int gainGauche = static_cast<int>(round(g * 1000.0));
        int gainDroite = static_cast<int>(round(d * 1000.0));

        // Conservation des couples arrondis
        couples.insert({gainGauche, gainDroite});

        // Determination du cote entendu
        string cote;

        if (d > 1.3 * g)
        {
            cote = "DROITE";
        }
        else if (g > 1.3 * d)
        {
            cote = "GAUCHE";
        }
        else
        {
            cote = "INCERTAIN";
        }

        cout << lacet << " "
             << gainGauche / 1000.0 << " "
             << gainDroite / 1000.0 << " "
             << cote << "\n";
    }

    cout << "DIFFERENTES " << couples.size() << "\n";

    return 0;
}
