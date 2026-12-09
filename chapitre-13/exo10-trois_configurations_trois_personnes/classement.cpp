#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Configuration
{
    string nom;
    int note;
    int indice;
};

int main()
{
    int P, C;
    cin >> P >> C;

    if (P == 0)
    {
        cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    vector<string> noms(C);

    for (int i = 0; i < C; i++)
    {
        cin >> noms[i];
    }

    vector<vector<string>> classements(P);
    vector<vector<int>> notesParRang(P, vector<int>(C, 0));

    vector<int> sommes(C, 0);
    vector<int> sommesRangs(C, 0);

    for (int i = 0; i < P; i++)
    {
        string nomPersonne;
        cin >> nomPersonne;

        vector<Configuration> configurations(C);

        for (int j = 0; j < C; j++)
        {
            string nomConfig;
            int note;

            cin >> nomConfig >> note;

            int indice = 0;

            for (int k = 0; k < C; k++)
            {
                if (noms[k] == nomConfig)
                {
                    indice = k;
                    break;
                }
            }

            configurations[j] = {nomConfig, note, indice};

            sommes[indice] += note;
        }

        // Classement : meilleures notes en premier.
        // En cas d'égalité, on conserve l'ordre initial des noms.
        stable_sort(
            configurations.begin(),
            configurations.end(),
            [](const Configuration& a, const Configuration& b)
            {
                return a.note > b.note;
            }
        );

        cout << nomPersonne;

        for (int j = 0; j < C; j++)
        {
            cout << " " << configurations[j].nom;

            notesParRang[i][j] = configurations[j].note;
            sommesRangs[j] += configurations[j].note;

            classements[i].push_back(configurations[j].nom);
        }

        cout << "\n";
    }

    // Vérification de l'identité des classements
    bool identiques = true;

    for (int i = 1; i < P; i++)
    {
        if (classements[i] != classements[0])
        {
            identiques = false;
            break;
        }
    }

    if (identiques)
        cout << "IDENTIQUES OUI\n";
    else
        cout << "IDENTIQUES NON\n";

    // Moyennes par configuration
    for (int i = 0; i < C; i++)
    {
        int moyenne = sommes[i] * 10 / P;

        cout << "MOYENNE "
             << noms[i] << " "
             << moyenne << "\n";
    }

    // Moyennes par rang de passage
    for (int i = 0; i < C; i++)
    {
        int moyenne = sommesRangs[i] * 10 / P;

        cout << "PASSAGE "
             << i + 1 << " "
             << moyenne << "\n";
    }

    // Recherche de la configuration première chez tout le monde
    string premierPartout = "AUCUNE";

    for (int i = 0; i < C; i++)
    {
        bool premiere = true;

        for (int j = 0; j < P; j++)
        {
            if (classements[j][0] != noms[i])
            {
                premiere = false;
                break;
            }
        }

        if (premiere)
        {
            premierPartout = noms[i];
            break;
        }
    }

    cout << "PREMIER_PARTOUT "
         << premierPartout << "\n";

    // Recherche de la configuration seconde chez tout le monde
    string secondPartout = "AUCUNE";

    if (C >= 2)
    {
        for (int i = 0; i < C; i++)
        {
            bool seconde = true;

            for (int j = 0; j < P; j++)
            {
                if (classements[j][1] != noms[i])
                {
                    seconde = false;
                    break;
                }
            }

            if (seconde)
            {
                secondPartout = noms[i];
                break;
            }
        }
    }

    cout << "SECOND_PARTOUT "
         << secondPartout << "\n";

    return 0;
}
