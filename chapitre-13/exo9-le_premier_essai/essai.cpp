#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Mouvement
{
    int debut;
    string genre;
};

struct Signe
{
    int instant;
    string genre;
};

string obtenirRisque(const string& genre)
{
    if (genre == "TETE" || genre == "MARCHE")
        return "NUL";

    if (genre == "CONSTANTE")
        return "FAIBLE";

    if (genre == "ACCELERE" || genre == "VERTICAL")
        return "FORT";

    if (genre == "ROTATION" || genre == "SUBI")
        return "TRES_FORT";

    return "NUL";
}

int main()
{
    int T, N;
    cin >> T >> N;

    vector<Mouvement> mouvements;
    vector<Signe> signes;

    for (int i = 0; i < N; i++)
    {
        int t;
        string type, genre;

        cin >> t >> type >> genre;

        if (type == "MOUVEMENT")
        {
            mouvements.push_back({t, genre});
        }
        else if (type == "SIGNE")
        {
            signes.push_back({t, genre});
        }
    }

    // Affichage des segments
    if (mouvements.empty())
    {
        cout << "SEGMENT AUCUN\n";
    }
    else
    {
        for (size_t i = 0; i < mouvements.size(); i++)
        {
            int debut = mouvements[i].debut;

            int fin = T;

            if (i + 1 < mouvements.size())
                fin = mouvements[i + 1].debut;

            string genre = mouvements[i].genre;
            string risque = obtenirRisque(genre);

            cout << "SEGMENT "
                 << debut << " "
                 << fin << " "
                 << genre << " "
                 << risque << "\n";
        }
    }

    // Recherche du premier signe
    int premierSigne = T;
    string genrePremierSigne = "AUCUN";

    if (!signes.empty())
    {
        premierSigne = signes[0].instant;
        genrePremierSigne = signes[0].genre;

        cout << "PREMIER_SIGNE "
             << premierSigne << " "
             << genrePremierSigne << "\n";
    }
    else
    {
        cout << "PREMIER_SIGNE AUCUN\n";
    }

    // Détermination du moment d'arrêt
    int arret = premierSigne;

    cout << "ARRET " << arret << "\n";

    // Calcul du conflit avant l'arrêt
    int conflit = 0;

    for (size_t i = 0; i < mouvements.size(); i++)
    {
        int debut = mouvements[i].debut;

        int fin = T;

        if (i + 1 < mouvements.size())
            fin = mouvements[i + 1].debut;

        if (debut >= arret)
            continue;

        if (fin > arret)
            fin = arret;

        string risque = obtenirRisque(mouvements[i].genre);

        if (risque == "FORT" || risque == "TRES_FORT")
        {
            conflit += fin - debut;
        }
    }

    cout << "CONFLIT " << conflit << "\n";

    // Calcul du temps passé après le moment où il fallait arrêter
    int deTrop = T - arret;

    cout << "DE_TROP " << deTrop << "\n";

    return 0;
}
