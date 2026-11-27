#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cctype>

using namespace std;

bool estCaractereValide(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c == '_';
}

bool estAlphanumeriqueOuUnderscore(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           c == '_';
}

int main() {
    int N;
    cin >> N;

    string ligne;
    getline(cin, ligne);

    int entete = 0;
    vector<string> variables;
    unordered_set<string> dejaTrouvees;

    for (int i = 0; i < N; i++) {
        getline(cin, ligne);

        size_t debut = ligne.find_first_not_of(" \t");

        if (debut == string::npos) {
            break;
        }

        if (ligne.compare(debut, 2, "//") != 0) {
            break;
        }

        entete++;

        for (size_t j = 0; j + 3 < ligne.size(); j++) {
            if (ligne.compare(j, 3, "NK_") != 0) {
                continue;
            }

            if (j > 0 && estAlphanumeriqueOuUnderscore(ligne[j - 1])) {
                continue;
            }

            size_t fin = j + 3;

            while (fin < ligne.size() && estCaractereValide(ligne[fin])) {
                fin++;
            }

            if (fin == j + 3 || fin >= ligne.size() || ligne[fin] != '=') {
                continue;
            }

            string nom = ligne.substr(j, fin - j);

            if (dejaTrouvees.insert(nom).second) {
                variables.push_back(nom);
            }
        }
    }

    cout << "ENTETE " << entete << '\n';
    cout << "IGNOREES " << N - entete << '\n';

    if (variables.empty()) {
        cout << "VARIABLE AUCUNE\n";
    } else {
        for (const string& variable : variables) {
            cout << "VARIABLE " << variable << '\n';
        }
    }

    int part = 0;

    if (N > 0) {
        part = (100LL * entete) / N;
    }

    cout << "PART " << part << '\n';

    return 0;
}
