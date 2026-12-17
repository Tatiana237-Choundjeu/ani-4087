#include <iostream>

using namespace std;

int main()
{
    int N;
    cin >> N;

    int incomplets = 0;

    for (int i = 1; i <= N; i++)
    {
        int fx, fy, fz;
        int ux, uy, uz;
        int sx, sy, sz;

        cin >> fx >> fy >> fz
            >> ux >> uy >> uz
            >> sx >> sy >> sz;

        // Calcul du produit vectoriel r = f x u
        int rx = fy * uz - fz * uy;
        int ry = fz * ux - fx * uz;
        int rz = fx * uy - fy * ux;

        // Vérification du vecteur haut nul
        bool hautNul = (ux == 0 && uy == 0 && uz == 0);

        // Vérification du vecteur droite nul
        bool droiteNulle = (rx == 0 && ry == 0 && rz == 0);

        if (hautNul || droiteNulle)
        {
            incomplets++;
        }

        // Détermination du côté
        string cote;

        if (droiteNulle)
        {
            cote = "SANS_DROITE";
        }
        else
        {
            int R = sx * rx + sy * ry + sz * rz;

            if (R > 0)
                cote = "DROITE";
            else if (R < 0)
                cote = "GAUCHE";
            else
                cote = "MILIEU";
        }

        // Détermination de la position en hauteur
        string haut;

        if (hautNul)
        {
            haut = "INCONNU";
        }
        else
        {
            int U = sx * ux + sy * uy + sz * uz;

            if (U > 0)
                haut = "DESSUS";
            else if (U < 0)
                haut = "DESSOUS";
            else
                haut = "NIVEAU";
        }

        // Détermination de la position avant/arrière
        int F = sx * fx + sy * fy + sz * fz;

        string avant;

        if (F > 0)
            avant = "DEVANT";
        else if (F < 0)
            avant = "DERRIERE";
        else
            avant = "TRAVERS";

        cout << i << " " << cote << " "
             << haut << " " << avant << "\n";
    }

    cout << "INCOMPLETS " << incomplets
         << " SUR " << N << "\n";

    return 0;
}
