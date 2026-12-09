#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

bool estEntierValide(const string& valeur)
{
    if (valeur.empty())
        return false;

    for (char caractere : valeur)
    {
        if (!isdigit(static_cast<unsigned char>(caractere)))
            return false;
    }

    return true;
}

int main()
{
    int N;
    cin >> N;

    string deplacement = "teleportation";
    string rotation = "crans";
    string angle = "30";
    string vignettage = "modere";
    string vitesse = "2500";

    bool choixDeplacement = false;
    bool choixRotation = false;
    bool choixAngle = false;
    bool choixVignettage = false;
    bool choixVitesse = false;

    vector<string> refuses;
    vector<string> inconnues;

    for (int i = 0; i < N; i++)
    {
        string cle, valeur;
        cin >> cle >> valeur;

        if (cle == "deplacement")
        {
            if (valeur == "teleportation" || valeur == "continu")
            {
                deplacement = valeur;
                choixDeplacement = true;
            }
            else
            {
                refuses.push_back(cle);
            }
        }
        else if (cle == "rotation")
        {
            if (valeur == "crans" || valeur == "continue")
            {
                rotation = valeur;
                choixRotation = true;
            }
            else
            {
                refuses.push_back(cle);
            }
        }
        else if (cle == "angle")
        {
            if (estEntierValide(valeur))
            {
                int nombre = stoi(valeur);

                if (nombre >= 15 && nombre <= 90)
                {
                    angle = valeur;
                    choixAngle = true;
                }
                else
                {
                    refuses.push_back(cle);
                }
            }
            else
            {
                refuses.push_back(cle);
            }
        }
        else if (cle == "vignettage")
        {
            if (valeur == "aucun" || valeur == "leger" ||
                valeur == "modere" || valeur == "fort")
            {
                vignettage = valeur;
                choixVignettage = true;
            }
            else
            {
                refuses.push_back(cle);
            }
        }
        else if (cle == "vitesse")
        {
            if (estEntierValide(valeur))
            {
                int nombre = stoi(valeur);

                if (nombre >= 1000 && nombre <= 3000)
                {
                    vitesse = valeur;
                    choixVitesse = true;
                }
                else
                {
                    refuses.push_back(cle);
                }
            }
            else
            {
                refuses.push_back(cle);
            }
        }
        else
        {
            inconnues.push_back(cle);
        }
    }

    cout << "deplacement " << deplacement << " "
         << (choixDeplacement ? "CHOISI" : "DEFAUT") << "\n";

    cout << "rotation " << rotation << " "
         << (choixRotation ? "CHOISI" : "DEFAUT") << "\n";

    cout << "angle " << angle << " "
         << (choixAngle ? "CHOISI" : "DEFAUT") << "\n";

    cout << "vignettage " << vignettage << " "
         << (choixVignettage ? "CHOISI" : "DEFAUT") << "\n";

    cout << "vitesse " << vitesse << " "
         << (choixVitesse ? "CHOISI" : "DEFAUT") << "\n";

    cout << "acceleration aucune FIXE\n";
    cout << "vertical jamais FIXE\n";

    cout << "REFUSES";

    if (refuses.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& cle : refuses)
            cout << " " << cle;
    }

    cout << "\n";

    cout << "INCONNUES";

    if (inconnues.empty())
    {
        cout << " AUCUNE";
    }
    else
    {
        for (const string& cle : inconnues)
            cout << " " << cle;
    }

    cout << "\n";

    return 0;
}
