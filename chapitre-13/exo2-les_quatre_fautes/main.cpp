#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    const double PI = 3.14159265358979323846;

    int v, N;
    cin >> v >> N;

    if (N == 0)
    {
        cout << "AUCUNE POSE\n";
        return 0;
    }

    int nbPlonge = 0;
    int nbMonte = 0;
    int nbLent = 0;
    int nbRoule = 0;
    int nbGarde = 0;

    for (int i = 1; i <= N; i++)
    {
        int lacet, tangage, roulis;
        cin >> lacet >> tangage >> roulis;

        // Conversion des angles en radians
        double yaw = lacet * PI / 180.0;
        double pitch = tangage * PI / 180.0;
        double roll = roulis * PI / 180.0;

        // Calcul du vecteur avant de la tête
        double Fx = -cos(pitch) * sin(yaw);
        double Fy = sin(pitch);
        double Fz = -cos(pitch) * cos(yaw);

        // Composante verticale du vecteur droite
        double Ry = sin(roll) * cos(pitch);

        // Calcul des trois vitesses
        double vy = v * Fy;

        double h = v * sqrt(Fx * Fx + Fz * Fz);

        double ly = v * Ry;

        // Arrondi des résultats avant les comparaisons
        long long vyArrondi = llround(vy);
        long long hArrondi = llround(h);
        long long lyArrondi = llround(ly);

        // Vérification du garde-fou avant tout arrondi
        double longueurHorizontale = sqrt(Fx * Fx + Fz * Fz);
        bool garde = longueurHorizontale <= 0.0001;

        // Détection des symptômes
        bool plonge = vyArrondi < 0;
        bool monte = vyArrondi > 0;
        bool lent = hArrondi < v;
        bool roule = lyArrondi != 0;

        // Comptage des symptômes
        if (plonge)
            nbPlonge++;

        if (monte)
            nbMonte++;

        if (lent)
            nbLent++;

        if (roule)
            nbRoule++;

        if (garde)
            nbGarde++;

        // Affichage des vitesses
        cout << i << " "
             << vyArrondi << " "
             << hArrondi << " "
             << lyArrondi;

        // Affichage des symptômes dans l'ordre imposé
        bool aucun = true;

        if (plonge)
        {
            cout << " PLONGE";
            aucun = false;
        }

        if (monte)
        {
            cout << " MONTE";
            aucun = false;
        }

        if (lent)
        {
            cout << " LENT";
            aucun = false;
        }

        if (roule)
        {
            cout << " ROULE";
            aucun = false;
        }

        if (garde)
        {
            cout << " GARDE";
            aucun = false;
        }

        if (aucun)
            cout << " AUCUNE";

        cout << "\n";
    }

    // Affichage du bilan final
    cout << "PLONGE " << nbPlonge
         << " MONTE " << nbMonte
         << " LENT " << nbLent
         << " ROULE " << nbRoule
         << " GARDE " << nbGarde << "\n";

    return 0;
}
