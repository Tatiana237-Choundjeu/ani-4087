#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
    long long v, B, D;
    cin >> v >> B >> D;

    long long t0;
    int N;
    cin >> t0 >> N;

    if (N == 0)
    {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long instantPrecedent = t0;

    long long distanceSansBorne = 0;
    long long distanceAvecBorne = 0;

    long long sautSansBorne = 0;
    long long sautAvecBorne = 0;

    int imageSansBorne = 0;
    int imageAvecBorne = 0;

    int remplacements = 0;

    for (int i = 1; i <= N; i++)
    {
        long long t;
        int p;

        cin >> t >> p;

        // Calcul du pas de temps
        long long pas = t - instantPrecedent;

        // Déplacement sans borne
        long long deplacementSansBorne = v * pas * p;

        distanceSansBorne += deplacementSansBorne;

        // Recherche du plus grand saut sans borne
        long long valeurAbsolueSans = llabs(deplacementSansBorne);

        if (valeurAbsolueSans > sautSansBorne)
        {
            sautSansBorne = valeurAbsolueSans;
            imageSansBorne = i;
        }

        // Application de la borne
        long long pasBorne = pas;

        if (pas < 0 || pas > B)
        {
            pasBorne = D;
            remplacements++;
        }

        // Déplacement avec borne
        long long deplacementAvecBorne = v * pasBorne * p;

        distanceAvecBorne += deplacementAvecBorne;

        // Recherche du plus grand saut avec borne
        long long valeurAbsolueAvec = llabs(deplacementAvecBorne);

        if (valeurAbsolueAvec > sautAvecBorne)
        {
            sautAvecBorne = valeurAbsolueAvec;
            imageAvecBorne = i;
        }

        // Mise à jour de l'instant précédent
        instantPrecedent = t;
    }

    // Affichage sans borne
    cout << "SANS_BORNE DISTANCE " << distanceSansBorne
         << " SAUT " << sautSansBorne << " IMAGE ";

    if (sautSansBorne == 0)
        cout << "AUCUNE\n";
    else
        cout << imageSansBorne << "\n";

    // Affichage avec borne
    cout << "AVEC_BORNE DISTANCE " << distanceAvecBorne
         << " SAUT " << sautAvecBorne << " IMAGE ";

    if (sautAvecBorne == 0)
        cout << "AUCUNE\n";
    else
        cout << imageAvecBorne << "\n";

    // Nombre de remplacements
    cout << "REMPLACES " << remplacements << "\n";

    return 0;
}
