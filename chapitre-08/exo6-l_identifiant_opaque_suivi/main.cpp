#include <iostream>
#include <vector>
#include <unordered_set>
#include <cstdint>

using namespace std;

int main() {
    int n, N;
    cin >> n >> N;

    // Les emplacements de la chaîne sont initialisés à 0.
    vector<uint64_t> images(n, 0);

    // Ensemble des textures actuellement existantes.
    unordered_set<uint64_t> textures;

    // Compteurs.
    int mortes = 0;
    int larges = 0;

    const uint64_t LIMITE_32 = 4294967295ULL;

    for (int k = 0; k < N; k++) {
        string ordre;
        cin >> ordre;

        if (ordre == "cree") {
            uint64_t h;
            cin >> h;

            // Créer une texture.
            textures.insert(h);
        }

        else if (ordre == "detruit") {
            uint64_t h;
            cin >> h;

            // Détruire une texture.
            textures.erase(h);
        }

        else if (ordre == "set") {
            uint64_t i, h;
            cin >> i >> h;

            if (i >= static_cast<uint64_t>(n)) {
                cout << "SET IGNORE " << i << "\n";
            } else {
                // Ranger la poignée dans la chaîne.
                images[static_cast<size_t>(i)] = h;

                // Compter les poignées dépassant 32 bits.
                if (h > LIMITE_32) {
                    larges++;
                }
            }
        }

        else if (ordre == "get") {
            uint64_t i;
            cin >> i;

            uint64_t h = 0;

            // Lire la poignée si l'index existe.
            if (i < static_cast<uint64_t>(n)) {
                h = images[static_cast<size_t>(i)];
            }

            if (h == 0) {
                cout << "GET " << i << " 0 VIDE\n";
            }

            else if (textures.find(h) != textures.end()) {
                cout << "GET " << i << " " << h << " VIVANTE\n";
            }

            else {
                cout << "GET " << i << " " << h << " MORTE\n";
                mortes++;
            }
        }
    }

    // Bilan final.
    cout << "MORTES " << mortes << "\n";
    cout << "LARGES " << larges << "\n";

    return 0;
}
