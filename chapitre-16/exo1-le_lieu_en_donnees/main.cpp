#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

struct CommandeGardee {
    int idStable;
    int idReutilise;
    string nom;
};

int main()
{
    int n;
    cin >> n;

    unordered_map<string, int> stable;
    unordered_map<int, string> elementsStables;

    unordered_map<string, int> reutilise;
    unordered_map<int, string> elementsReutilises;

    priority_queue<int, vector<int>, greater<int>> numerosLibres;

    vector<CommandeGardee> commandes;

    int prochainStable = 1;
    int prochainReutilise = 1;
    int erreurs = 0;

    for (int i = 0; i < n; ++i)
    {
        string operation;
        cin >> operation;

        if (operation == "AJOUT")
        {
            string nom;
            cin >> nom;

            stable[nom] = prochainStable;
            elementsStables[prochainStable] = nom;
            ++prochainStable;

            int id;

            if (!numerosLibres.empty())
            {
                id = numerosLibres.top();
                numerosLibres.pop();
            }
            else
            {
                id = prochainReutilise;
                ++prochainReutilise;
            }

            reutilise[nom] = id;
            elementsReutilises[id] = nom;
        }
        else if (operation == "SUPPR")
        {
            string nom;
            cin >> nom;

            int idStable = stable[nom];
            int idReutilise = reutilise[nom];

            elementsStables.erase(idStable);
            stable.erase(nom);

            elementsReutilises.erase(idReutilise);
            reutilise.erase(nom);

            numerosLibres.push(idReutilise);
        }
        else if (operation == "GARDE")
        {
            string nom;
            cin >> nom;

            CommandeGardee commande;

            commande.nom = nom;
            commande.idStable = stable[nom];
            commande.idReutilise = reutilise[nom];

            commandes.push_back(commande);
        }
        else if (operation == "RETROUVE")
        {
            int g;
            cin >> g;

            const CommandeGardee& commande = commandes[g - 1];

            string nomStable = "ABSENT";
            string nomReutilise = "ABSENT";

            auto itStable = elementsStables.find(commande.idStable);

            if (itStable != elementsStables.end())
            {
                nomStable = itStable->second;
            }

            auto itReutilise = elementsReutilises.find(commande.idReutilise);

            if (itReutilise != elementsReutilises.end())
            {
                nomReutilise = itReutilise->second;

                if (nomReutilise != commande.nom)
                {
                    ++erreurs;
                }
            }

            cout << g << " STABLE " << nomStable
                 << " REUTILISE " << nomReutilise << '\n';
        }
    }

    if (elementsStables.empty())
    {
        cout << "AUCUN\n";
    }
    else
    {
        for (int id = 1; id < prochainStable; ++id)
        {
            auto it = elementsStables.find(id);

            if (it != elementsStables.end())
            {
                cout << id << " " << it->second << '\n';
            }
        }
    }

    cout << "PROCHAIN " << prochainStable << '\n';
    cout << "ERREURS " << erreurs << '\n';

    return 0;
}
