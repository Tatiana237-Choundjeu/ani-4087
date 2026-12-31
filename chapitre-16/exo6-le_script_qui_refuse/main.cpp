#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Normalise un chemin :
// - remplace les antislashs par des slashs ;
// - met les lettres en minuscules ;
// - retire les slashs finaux.
string normaliserChemin(string chemin) {
    for (char& c : chemin) {
        if (c == '\\') {
            c = '/';
        } else {
            c = static_cast<char>(
                tolower(static_cast<unsigned char>(c))
            );
        }
    }

    while (!chemin.empty() && chemin.back() == '/') {
        chemin.pop_back();
    }

    return chemin;
}

struct Appareil {
    string serie;
    string etat;
    string abi;
};

int main() {
    int S;
    cin >> S;

    if (S == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    const vector<string> etapes = {
        "CONSTRUIRE",
        "EMPAQUETER",
        "SIGNER",
        "INSTALLER"
    };

    for (int s = 1; s <= S; ++s) {
        string configuration;
        string depot;
        string cle;
        string journal;

        cin >> configuration >> depot >> cle >> journal;

        int D;
        cin >> D;

        vector<Appareil> appareils(D);

        for (int i = 0; i < D; ++i) {
            cin >> appareils[i].serie
                >> appareils[i].etat
                >> appareils[i].abi;
        }

        string mode;
        cin >> mode;

        // 1. Vérification de la configuration.
        if (configuration != "Release") {
            cout << s << " ARRET CONFIGURATION\n";
            continue;
        }

        cout << s << " OK CONFIGURATION\n";

        // 2. Vérification de la clé.
        if (cle == "AUCUNE") {
            cout << s << " ARRET CLE_ABSENTE\n";
            continue;
        }

        string depotNormalise = normaliserChemin(depot);
        string cleNormalisee = normaliserChemin(cle);

        string prefixe = depotNormalise + "/";

        if (cleNormalisee.compare(0, prefixe.size(), prefixe) == 0) {
            cout << s << " ARRET CLE_DANS_LE_DEPOT\n";
            continue;
        }

        cout << s << " OK CLE\n";

        // 3. Vérification du journal.
        if (journal == "OUI") {
            cout << s << " OK JOURNAL\n";
        } else {
            cout << s << " REMARQUE JOURNAL\n";
        }

        // 4. Vérification des appareils.
        int appareilsPrets = 0;
        bool unauthorized = false;
        bool offline = false;

        string abiCommune;
        bool abiMelangees = false;

        for (const Appareil& appareil : appareils) {
            if (appareil.etat == "device") {
                ++appareilsPrets;

                if (appareilsPrets == 1) {
                    abiCommune = appareil.abi;
                } else if (appareil.abi != abiCommune) {
                    abiMelangees = true;
                }
            } else if (appareil.etat == "unauthorized") {
                unauthorized = true;
            } else if (appareil.etat == "offline") {
                offline = true;
            }
        }

        if (appareilsPrets == 0) {
            if (unauthorized) {
                cout << s << " ARRET NON_AUTORISE\n";
            } else if (offline) {
                cout << s << " ARRET HORS_LIGNE\n";
            } else {
                cout << s << " ARRET AUCUN_APPAREIL\n";
            }

            continue;
        }

        cout << s << " OK APPAREILS " << appareilsPrets << "\n";

        if (abiMelangees) {
            cout << s << " ARRET ABI_MELANGEES\n";
            continue;
        }

        cout << s << " OK ABI " << abiCommune << "\n";

        // 5. Toutes les vérifications ont réussi.
        cout << s << " TOUT_PASSE\n";

        if (mode == "VERIFIER") {
            cout << s << " RIEN_FAIT\n";
            continue;
        }

        if (mode == "POUR_DE_VRAI") {
            int codes[4];

            for (int i = 0; i < 4; ++i) {
                cin >> codes[i];
            }

            bool echec = false;

            for (int i = 0; i < 4; ++i) {
                if (codes[i] == 0) {
                    cout << s << " FAIT " << etapes[i] << "\n";
                } else {
                    cout << s << " ECHEC " << etapes[i] << "\n";
                    echec = true;
                    break;
                }
            }

            if (!echec) {
                cout << s << " LIVRE\n";
            }
        }
    }

    return 0;
}
