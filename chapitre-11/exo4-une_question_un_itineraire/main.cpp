#include <iostream>
#include <string>

using namespace std;

int main() {
    int K;
    cin >> K;
    cin.ignore();

    for (int i = 1; i <= K; i++) {
        string manifeste;
        getline(cin, manifeste);

        int L;
        cin >> L;
        cin.ignore();

        if (manifeste == "-") {
            cout << i << " REGISTRE AUCUN\n";
            continue;
        }

        cout << i << " MANIFESTE " << manifeste << "\n";

        if (L == -1) {
            cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        string contenu;
        string ligne;

        for (int j = 0; j < L; j++) {
            getline(cin, ligne);
            contenu += ligne + "\n";
        }

        string cle = "\"library_path\"";
        size_t position = contenu.find(cle);

        if (position == string::npos) {
            cout << i << " ECHEC CLE\n";
            continue;
        }

        position += cle.length();

        size_t deuxPoints = contenu.find(':', position);

        if (deuxPoints == string::npos) {
            cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }

        size_t guillemet1 = contenu.find('"', deuxPoints);

        if (guillemet1 == string::npos) {
            cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        size_t guillemet2 = contenu.find('"', guillemet1 + 1);

        if (guillemet2 == string::npos) {
            cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        string valeur;

        for (size_t j = guillemet1 + 1; j < guillemet2; j++) {
            if (contenu[j] == '\\' &&
                j + 1 < guillemet2 &&
                contenu[j + 1] == '\\') {
                continue;
            }

            valeur += contenu[j];
        }

        if (valeur.empty()) {
            cout << i << " ECHEC VIDE\n";
            continue;
        }

        cout << i << " VALEUR " << valeur << "\n";

        bool absolu = false;

        if (valeur.size() >= 2 && valeur[1] == ':') {
            absolu = true;
        }

        if (valeur[0] == '\\' || valeur[0] == '/') {
            absolu = true;
        }

        if (absolu) {
            cout << i << " ABSOLU\n";
            cout << i << " CHARGE " << valeur << "\n";
        } else {
            cout << i << " RELATIF\n";

            size_t separateur = manifeste.find_last_of("\\/");

            string dossier = manifeste.substr(0, separateur + 1);

            cout << i << " CHARGE " << dossier << valeur << "\n";
        }
    }

    return 0;
}
