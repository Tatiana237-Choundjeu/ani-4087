#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <utility>
#include <cctype>

using namespace std;

struct Copie {
    string machine;
    string chemin;
    string dossier;
    bool ici;
    bool dansDepot;
};

// Normalise un chemin.
string normaliser(const string& chemin) {
    string resultat = chemin;

    for (char& c : resultat) {
        if (c == '\\') {
            c = '/';
        }

        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    while (!resultat.empty() && resultat.back() == '/') {
        resultat.pop_back();
    }

    return resultat;
}

// Retourne le dossier contenant un fichier.
string obtenirDossier(const string& chemin) {
    size_t position = chemin.find_last_of('/');

    if (position == string::npos) {
        return "";
    }

    return chemin.substr(0, position);
}

int main() {
    string machineTravail;
    string depot;
    int K;

    cin >> machineTravail >> depot >> K;

    depot = normaliser(depot);

    vector<Copie> copies;
    set<pair<string, string>> endroits;

    bool toutesIci = true;
    bool copieDansDepot = false;

    for (int i = 0; i < K; ++i) {
        Copie copie;

        cin >> copie.machine >> copie.chemin;

        copie.chemin = normaliser(copie.chemin);
        copie.dossier = obtenirDossier(copie.chemin);

        copie.ici = (copie.machine == machineTravail);

        copie.dansDepot = copie.ici &&
            copie.chemin.size() > depot.size() &&
            copie.chemin.compare(0, depot.size(), depot) == 0 &&
            copie.chemin[depot.size()] == '/';

        if (!copie.ici) {
            toutesIci = false;
        }

        if (copie.dansDepot) {
            copieDansDepot = true;
        }

        endroits.insert({copie.machine, copie.dossier});

        copies.push_back(copie);
    }

    string machineMotDePasse;
    string cheminMotDePasse;

    cin >> machineMotDePasse >> cheminMotDePasse;

    cheminMotDePasse = normaliser(cheminMotDePasse);

    string dossierMotDePasse =
        obtenirDossier(cheminMotDePasse);

    bool motDePasseACote = false;

    for (const Copie& copie : copies) {
        if (copie.machine == machineMotDePasse &&
            copie.dossier == dossierMotDePasse) {
            motDePasseACote = true;
            break;
        }
    }

    // Affichage des copies.
    for (size_t i = 0; i < copies.size(); ++i) {
        cout << i + 1 << " "
             << (copies[i].ici ? "ICI" : "AILLEURS") << " "
             << (copies[i].dansDepot
                     ? "DANS_LE_DEPOT"
                     : "HORS_DU_DEPOT")
             << "\n";
    }

    // Nombre d'endroits distincts.
    cout << "ENDROITS " << endroits.size() << "\n";

    bool probleme = false;

    if (endroits.size() < 3) {
        cout << "MANQUE_ENDROITS\n";
        probleme = true;
    }

    if (toutesIci) {
        cout << "AUCUNE_COPIE_AILLEURS\n";
        probleme = true;
    }

    if (motDePasseACote) {
        cout << "MOT_DE_PASSE_A_COTE\n";
        probleme = true;
    }

    if (copieDansDepot) {
        probleme = true;
    }

    cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE")
         << "\n";

    return 0;
}
