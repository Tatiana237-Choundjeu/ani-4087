#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

bool estCaractereNom(char c)
{
    unsigned char caractere = static_cast<unsigned char>(c);

    return isalnum(caractere) || c == '_';
}

bool contientNom(const string &texte, const string &nom)
{
    if (nom.empty())
    {
        return false;
    }

    size_t position = texte.find(nom);

    while (position != string::npos)
    {
        bool debutCorrect = true;
        bool finCorrect = true;

        if (position > 0)
        {
            debutCorrect = !estCaractereNom(texte[position - 1]);
        }

        size_t fin = position + nom.size();

        if (fin < texte.size())
        {
            finCorrect = !estCaractereNom(texte[fin]);
        }

        if (debutCorrect && finCorrect)
        {
            return true;
        }

        position = texte.find(nom, position + 1);
    }

    return false;
}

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
    char etiquetteC;
    int k;

    cin >> etiquetteC >> k;

    vector<string> nomsC(k);

    for (int i = 0; i < k; i++)
    {
        cin >> nomsC[i];
    }

    char etiquetteD;
    int m;

    cin >> etiquetteD >> m;

    vector<string> nomsD(m);

    for (int i = 0; i < m; i++)
    {
        cin >> nomsD[i];
    }

    int N;
    cin >> N;

    int decisions = 0;
    int fuites = 0;
    int definis = 0;

    for (int ligne = 1; ligne <= N; ligne++)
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
            cout << "FUITE " << ligne << " " << zone << "\n";
            fuites++;
        }

        if (zone != "FABRIQUE" && contientD)
        {
            cout << "DEFINI " << ligne << " " << zone << "\n";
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
