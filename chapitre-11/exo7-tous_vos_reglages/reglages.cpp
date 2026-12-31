#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Reglage
{
    string nom;
    bool declare = false;
    bool ecrit = false;
    bool env = false;
    bool lit = false;
    bool getenv = false;
};

int main()
{
    int R;
    cin >> R;

    vector<Reglage> reglages;
    unordered_map<string, int> positions;

    for (int i = 0; i < R; i++)
    {
        string nom;
        string action;

        cin >> nom >> action;

        if (positions.find(nom) == positions.end())
        {
            positions[nom] = static_cast<int>(reglages.size());

            Reglage nouveau;
            nouveau.nom = nom;

            reglages.push_back(nouveau);
        }

        Reglage &reglage = reglages[positions[nom]];

        if (action == "DECLARE")
        {
            reglage.declare = true;
        }
        else if (action == "ECRIT")
        {
            reglage.ecrit = true;
        }
        else if (action == "ENV")
        {
            reglage.env = true;
        }
        else if (action == "LIT")
        {
            reglage.lit = true;
        }
        else if (action == "GETENV")
        {
            reglage.getenv = true;
        }
    }

    int nombreMenu = 0;

    for (const Reglage &reglage : reglages)
    {
        string classe;

        if (reglage.getenv)
        {
            classe = "CACHE";
        }
        else if (!reglage.lit)
        {
            classe = "FANTOME";
        }
        else if (!reglage.ecrit && !reglage.env)
        {
            classe = "CONSTANTE";
        }
        else
        {
            classe = "MENU";
            nombreMenu++;
        }

        cout << reglage.nom << " " << classe << "\n";
    }

    cout << "MENU " << nombreMenu
         << " SUR " << reglages.size() << "\n";

    return 0;
}
