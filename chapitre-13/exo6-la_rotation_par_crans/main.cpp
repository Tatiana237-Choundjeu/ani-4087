#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
    int S, C;
    cin >> S >> C;

    int N;
    cin >> N;

    if (N == 0)
    {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;

    int cumul = 0;
    int nombreCrans = 0;
    int sansArmement = 0;

    for (int i = 1; i <= N; i++)
    {
        int a;
        cin >> a;

        int pivot = 0;

        // Compter les rotations sans système d'armement
        if (abs(a) > S)
        {
            sansArmement++;
        }

        // Gestion de l'armement
        if (!arme && abs(a) > S)
        {
            if (a > 0)
                pivot = C;
            else
                pivot = -C;

            arme = true;
        }
        else if (arme && 2 * abs(a) < S)
        {
            arme = false;
        }

        // Mise à jour du cumul
        cumul += pivot;

        if (pivot != 0)
        {
            nombreCrans++;
        }

        // Ramener le lacet entre 0 et 359
        int lacet = ((cumul % 360) + 360) % 360;

        cout << i << " "
             << pivot << " "
             << lacet << "\n";
    }

    // Résumé final
    cout << "CRANS " << nombreCrans
         << " SANS_ARMEMENT " << sansArmement << "\n";

    return 0;
}
