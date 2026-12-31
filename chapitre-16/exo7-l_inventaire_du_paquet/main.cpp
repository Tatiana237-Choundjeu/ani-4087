#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

struct Fichier {
    string chemin;
    uint64_t octets;
    string type;
    string verdict;
    uint64_t reduction = 0;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers;
    uint64_t total = 0;
    uint64_t gain = 0;

    const uint64_t SEUIL = 102400;

    for (int i = 0; i < n; ++i) {
        Fichier fichier;

        cin >> fichier.chemin >> fichier.octets >> fichier.type;

        if (fichier.type == "TEXTURE") {
            uint64_t livree, employee;
            cin >> livree >> employee;

            if (livree > employee) {
                uint64_t rapport = livree / employee;
                fichier.reduction = rapport * rapport;
                fichier.verdict = "REDUIRE";
            } else {
                fichier.verdict = "NECESSAIRE";
            }

        } else if (fichier.type == "EXECUTABLE") {
            string configuration;
            cin >> configuration;

            if (configuration == "Debug") {
                fichier.verdict = "REFAIRE_EN_RELEASE";
            } else {
                fichier.verdict = "NECESSAIRE";
            }

        } else {
            fichier.verdict = "A_JUSTIFIER";
        }

        total += fichier.octets;

        if (fichier.octets > SEUIL) {
            if (fichier.verdict == "REDUIRE") {
                gain += fichier.octets
                      - fichier.octets / fichier.reduction;
            }

            fichiers.push_back(fichier);
        }
    }

    if (fichiers.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const Fichier& fichier : fichiers) {
            cout << fichier.chemin << " "
                 << fichier.octets << " "
                 << fichier.verdict;

            if (fichier.verdict == "REDUIRE") {
                cout << " " << fichier.reduction;
            }

            cout << "\n";
        }
    }

    cout << "TOTAL " << total << "\n";
    cout << "GAIN " << gain << "\n";
    cout << "APRES " << total - gain << "\n";

    return 0;
}
