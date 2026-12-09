#include <iostream>

using namespace std;

int main()
{
    int L;
    cin >> L;

    int px, pz;
    cin >> px >> pz;

    int N;
    cin >> N;

    // Position actuelle de l'utilisateur
    int positionX = px;
    int positionZ = pz;

    // État de la gâchette à l'image précédente
    bool gachettePrecedente = false;

    // Dernier point visé
    int cibleX = 0;
    int cibleZ = 0;

    // Indique si le dernier point visé est valide
    bool cibleValide = false;

    // Nombre de téléportations effectuées
    int nombreSauts = 0;

    for (int i = 1; i <= N; i++)
    {
        int g, ox, oy, oz, dx, dy, dz;
        cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1)
        {
            // La gâchette est tenue : on calcule le point visé
            if (dy >= 0)
            {
                cibleValide = false;
                cout << i << " VISE HORS\n";
            }
            else
            {
                // Intersection du rayon avec le sol
                cibleX = ox + dx * oy / (-dy);
                cibleZ = oz + dz * oy / (-dy);

                // Vérification des limites de la salle
                if (cibleX >= -L && cibleX <= L &&
                    cibleZ >= -L && cibleZ <= L)
                {
                    cibleValide = true;

                    cout << i << " VISE "
                         << cibleX << " "
                         << cibleZ << "\n";
                }
                else
                {
                    cibleValide = false;
                    cout << i << " VISE HORS\n";
                }
            }
        }
        else
        {
            // La gâchette vient d'être relâchée
            if (gachettePrecedente)
            {
                if (cibleValide)
                {
                    // Téléportation vers le dernier point visé
                    positionX = cibleX;
                    positionZ = cibleZ;

                    nombreSauts++;

                    cout << i << " SAUT "
                         << positionX << " "
                         << positionZ << "\n";
                }
                else
                {
                    cout << i << " ANNULE\n";
                }
            }
        }

        // Mémorisation de l'état actuel de la gâchette
        gachettePrecedente = (g == 1);
    }

    // Affichage de la position finale
    cout << "POSITION "
         << positionX << " "
         << positionZ << "\n";

    // Affichage du nombre de téléportations
    cout << "SAUTS " << nombreSauts << "\n";

    return 0;
}
