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

// Supprime les séquences ANSI de couleur.
string retirerCouleurs(const string& ligne) {
    string resultat;

    for (size_t i = 0; i < ligne.size(); ++i) {
        if (ligne[i] == '\033' &&
            i + 1 < ligne.size() &&
            ligne[i + 1] == '[') {

            size_t j = i + 2;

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

// Vérifie si un numéro de série est valide.
bool serieValide(const string& serie) {
    if (serie.empty()) {
        return false;
    }

    size_t positionDeuxPoints = serie.find(':');
    string base = serie;

    // Vérification de l'éventuel port.
    if (positionDeuxPoints != string::npos) {
        if (serie.find(':', positionDeuxPoints + 1) != string::npos) {
            return false;
        }

        base = serie.substr(0, positionDeuxPoints);
        string port = serie.substr(positionDeuxPoints + 1);

        if (port.empty()) {
            return false;
        }

        for (char c : port) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }

    bool contientAlphanumerique = false;

    for (char c : base) {
        if (isalnum(static_cast<unsigned char>(c))) {
            contientAlphanumerique = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }

    return contientAlphanumerique;
}

int main() {
    string ligne;
    bool enteteTrouvee = false;

    vector<Appareil> appareils;

    int prets = 0;
    bool unauthorized = false;
    bool offline = false;

    string premiereSeriePrete;
    string premiereAbiPrete;
    bool abiMelangees = false;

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
                premiereSeriePrete = appareil.serie;
                premiereAbiPrete = appareil.abi;
            } else if (appareil.abi != premiereAbiPrete) {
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
        cout << "CIBLE " << premiereSeriePrete
             << " " << premiereAbiPrete << "\n";
    }

    return 0;
}
