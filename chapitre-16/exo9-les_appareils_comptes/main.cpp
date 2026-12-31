#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

using namespace std;

struct Appareil {
    string serie;
    string etat;
    string abi;
};

// Supprime les séquences de couleur ANSI.
string retirerCouleurs(const string& ligne) {
    string resultat;

    for (size_t i = 0; i < ligne.size(); ++i) {
        size_t debut = string::npos;

        // Véritable caractère ESC suivi de '['.
        if (static_cast<unsigned char>(ligne[i]) == 27 &&
            i + 1 < ligne.size() && ligne[i + 1] == '[') {
            debut = i + 2;
        }
        // Représentation textuelle ^[[.
        else if (ligne[i] == '^' &&
                 i + 2 < ligne.size() &&
                 ligne[i + 1] == '[' &&
                 ligne[i + 2] == '[') {
            debut = i + 3;
        }

        if (debut != string::npos) {
            size_t j = debut;

            while (j < ligne.size() &&
                   (isdigit(static_cast<unsigned char>(ligne[j])) ||
                    ligne[j] == ';')) {
                ++j;
            }

            if (j < ligne.size() && ligne[j] == 'm') {
                i = j;
                continue;
            }
        }

        resultat += ligne[i];
    }

    return resultat;
}

// Vérifie la validité d'un numéro de série.
bool serieValide(const string& serie) {
    if (serie.empty()) {
        return false;
    }

    string base = serie;

    size_t position = serie.find(':');

    if (position != string::npos) {
        if (serie.find(':', position + 1) != string::npos) {
            return false;
        }

        base = serie.substr(0, position);
        string port = serie.substr(position + 1);

        if (port.empty()) {
            return false;
        }

        for (char c : port) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }

    bool alphanumerique = false;

    for (char c : base) {
        if (isalnum(static_cast<unsigned char>(c))) {
            alphanumerique = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }

    return alphanumerique;
}

int main() {
    string ligne;
    bool enteteTrouvee = false;

    vector<Appareil> appareils;

    int prets = 0;
    bool unauthorized = false;
    bool offline = false;
    bool abiMelangees = false;

    string premiereSerie;
    string premiereAbi;

    while (getline(cin, ligne)) {
        ligne = retirerCouleurs(ligne);

        stringstream flux(ligne);
        vector<string> champs;
        string champ;

        while (flux >> champ) {
            champs.push_back(champ);
        }

        if (!enteteTrouvee) {
            if (!champs.empty() && champs[0] == "SERIAL") {
                enteteTrouvee = true;
            }
            continue;
        }

        if (champs.size() < 4 || !serieValide(champs[0])) {
            continue;
        }

        Appareil appareil;
        appareil.serie = champs[0];
        appareil.etat = champs[1];
        appareil.abi = champs.back();

        appareils.push_back(appareil);

        if (appareil.etat == "device") {
            ++prets;

            if (prets == 1) {
                premiereSerie = appareil.serie;
                premiereAbi = appareil.abi;
            } else if (appareil.abi != premiereAbi) {
                abiMelangees = true;
            }
        } else if (appareil.etat == "unauthorized") {
            unauthorized = true;
        } else if (appareil.etat == "offline") {
            offline = true;
        }
    }

    for (size_t i = 0; i < appareils.size(); ++i) {
        cout << i + 1 << " "
             << appareils[i].serie << " "
             << appareils[i].etat << "\n";
    }

    cout << "APPAREILS " << appareils.size()
         << " PRETS " << prets << "\n";

    if (prets == 0) {
        if (unauthorized) {
            cout << "NON_AUTORISE\n";
        } else if (offline) {
            cout << "HORS_LIGNE\n";
        } else {
            cout << "AUCUN\n";
        }
    } else if (abiMelangees) {
        cout << "ABI_MELANGEES\n";
    } else {
        cout << "CIBLE " << premiereSerie
             << " " << premiereAbi << "\n";
    }

    return 0;
}
