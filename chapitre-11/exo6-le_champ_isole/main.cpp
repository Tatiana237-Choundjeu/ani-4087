#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Vérifie si un caractère est une lettre, un chiffre ou un underscore.
bool estCaractereNom(char c)
{
    return isalnum(static_cast<unsigned char>(c)) || c == '_';
}

// Recherche un nom entier dans un texte.
bool contientNom(const string &texte, const string &nom)
{
    if (nom.empty())
    {
        return false;
    }

    size_t position = texte.find(nom);

    while (position != string::npos)
    {
        bool debutCorrect = (position == 0) ||
            !estCaractereNom(texte[position - 1]);

        size_t fin = position + nom.size();

        bool finCorrect = (fin == texte.size()) ||
            !estCaractereNom(texte[fin]);

        if (debutCorrect && finCorrect)
        {
            return true;
        }

        position = texte.find(nom, position + 1);
    }

    return false;
}

// Vérifie si une ligne est un commentaire.
bool estCommentaire(const string &texte)
{
    size_t position = 0;

    while (position < texte.size() &&
           isspace(static_cast<unsigned char>(texte[position])))
    {
        position++;
    }

    return texte.compare(position, 2, "//") == 0;
}

int main()
{
    int k;
    cin >> k;

    vector<string> nomsC(k);

    for (int i = 0; i < k; i++)
    {
        cin >> nomsC[i];
    }

    int m;
    cin >> m;

    vector<string> nomsD(m);

    for (int i = 0; i < m; i++)
    {
        cin >> nomsD[i];
    }

    int N;
    cin >> N;

    cin.ignore();

    int decisions = 0;
    int fuites = 0;
    int definis = 0;

    for (int l = 1; l <= N; l++)
    {
        string zone;
        string texte;

        cin >> zone;
        getline(cin, texte);

        if (estCommentaire(texte))
        {
            continue;
        }

        bool contientC = false;
        bool contientD = false;

        for (const string &nom : nomsC)
        {
            if (contientNom(texte, nom))
            {
                contientC = true;
                break;
            }
        }

        for (const string &nom : nomsD)
        {
            if (contientNom(texte, nom))
            {
                contientD = true;
                break;
            }
        }

        if (zone == "INIT" && contientC)
        {
            decisions++;
        }

        if ((zone == "BOUCLE" || zone == "SCENE") && contientC)
        {
            cout << "FUITE " << l << " " << zone << "\n";
            fuites++;
        }

        if (zone != "FABRIQUE" && contientD)
        {
            cout << "DEFINI " << l << " " << zone << "\n";
            definis++;
        }
    }

    cout << "DECISIONS " << decisions << "\n";
    cout << "FUITES " << fuites << "\n";
    cout << "DEFINIS " << definis << "\n";

    if (fuites == 0 && definis == 0)
    {
        cout << "ABSTRACTION TENUE\n";
    }
    else
    {
        cout << "ABSTRACTION FUIT\n";
    }

    return 0;
}
