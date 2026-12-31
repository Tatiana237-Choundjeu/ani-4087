#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

struct Fichier
{
    string nom;
    vector<string> inclusions;
};

struct Element
{
    string nom;
    string chemin;
};

int main()
{
    int E;
    cin >> E;

    unordered_set<string> externes;

    for (int i = 0; i < E; i++)
    {
        string nom;
        cin >> nom;
        externes.insert(nom);
    }

    int F;
    cin >> F;

    unordered_map<string, Fichier> projet;
    vector<string> fichiersCpp;

    for (int i = 0; i < F; i++)
    {
        Fichier fichier;
        int k;

        cin >> fichier.nom >> k;

        for (int j = 0; j < k; j++)
        {
            string inclusion;
            cin >> inclusion;
            fichier.inclusions.push_back(inclusion);
        }

        if (fichier.nom.size() >= 4 &&
            fichier.nom.substr(fichier.nom.size() - 4) == ".cpp")
        {
            fichiersCpp.push_back(fichier.nom);
        }

        projet[fichier.nom] = fichier;
    }

    int touchees = 0;
    int total = static_cast<int>(fichiersCpp.size());

    for (const string &unite : fichiersCpp)
    {
        queue<Element> aExplorer;
        unordered_set<string> visites;

        visites.insert(unite);

        aExplorer.push({unite, unite});

        bool trouve = false;

        while (!aExplorer.empty() && !trouve)
        {
            Element courant = aExplorer.front();
            aExplorer.pop();

            auto fichier = projet.find(courant.nom);

            if (fichier == projet.end())
            {
                continue;
            }

            for (const string &inclusion : fichier->second.inclusions)
            {
                string nouveauChemin = courant.chemin + ">" + inclusion;

                if (externes.find(inclusion) != externes.end())
                {
                    cout << unite << " OUI " << nouveauChemin << "\n";
                    touchees++;
                    trouve = true;
                    break;
                }

                if (projet.find(inclusion) != projet.end() &&
                    visites.find(inclusion) == visites.end())
                {
                    visites.insert(inclusion);

                    aExplorer.push({
                        inclusion,
                        nouveauChemin
                    });
                }
            }
        }

        if (!trouve)
        {
            cout << unite << " NON\n";
        }
    }

    cout << "TOUCHEES " << touchees
         << " SUR " << total << "\n";

    return 0;
}
