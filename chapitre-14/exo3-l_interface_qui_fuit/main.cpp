#include <iostream>
#include <cstdlib>

using namespace std;

int calculerPas(int ecart)
{
    int pas = ecart / 2;

    if (pas == 0 && ecart != 0)
    {
        pas = (ecart > 0) ? 1 : -1;
    }

    return pas;
}

int main()
{
    int A, T, K;
    cin >> A >> T >> K;

    int lacetMonde = 0;
    int lacetTete = 0;

    int lectureMonde = -1;
    int lectureTete = -1;

    for (int t = 0; t <= K; t++)
    {
        int ecartMonde = A - lacetMonde;
        int ecartTete = A;

        // Vérification de la lecture dès l'essai 0.
        if (lectureMonde == -1 && abs(ecartMonde) <= T)
        {
            lectureMonde = t;
        }

        if (lectureTete == -1 && abs(ecartTete) <= T)
        {
            lectureTete = t;
        }

        cout << t << " "
             << lacetMonde << " " << ecartMonde << " "
             << lacetTete << " " << ecartTete << "\n";

        // Préparation du mouvement pour l'essai suivant.
        if (t < K)
        {
            int pasMonde = calculerPas(ecartMonde);
            int pasTete = calculerPas(ecartTete);

            lacetMonde += pasMonde;
            lacetTete += pasTete;
        }
    }

    if (lectureMonde != -1)
    {
        cout << "MONDE LU " << lectureMonde << "\n";
    }
    else
    {
        cout << "MONDE JAMAIS\n";
    }

    if (lectureTete != -1)
    {
        cout << "TETE LU " << lectureTete << "\n";
    }
    else
    {
        cout << "TETE JAMAIS\n";
    }

    return 0;
}
