#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    string type;
    long long W, H;

    cin >> type >> W >> H;

    // Pour le simulateur, chaque œil utilise la moitié de la fenêtre.
    if (type == "SIM") {
        W = W / 2;
    }

    long long a, b, T;
    cin >> a >> b >> T;

    int N;
    cin >> N;

    int meilleureEchelle = -1;

    cout << "RECOMMANDE " << W << " " << H << '\n';

    for (int i = 0; i < N; i++) {
        int echelle;
        cin >> echelle;

        // Borner l'échelle entre 20 et 200.
        echelle = max(20, min(200, echelle));

        // Calculer les dimensions de l'image.
        long long largeur = W * echelle / 100;
        long long hauteur = H * echelle / 100;

        // Appliquer le minimum de 64 pixels.
        largeur = max(64LL, largeur);
        hauteur = max(64LL, hauteur);

        // Calculer le nombre de pixels par œil.
        long long pixels = largeur * hauteur;

        // Calculer le temps GPU avec une division tronquée à la fin.
        long long gpu = a + (b * pixels) / 1000000;

        // Vérifier si l'échelle respecte le budget.
        if (gpu <= T) {
            cout << echelle << " "
                 << largeur << " "
                 << hauteur << " "
                 << pixels << " "
                 << gpu << " OK\n";

            if (echelle > meilleureEchelle) {
                meilleureEchelle = echelle;
            }
        } else {
            cout << echelle << " "
                 << largeur << " "
                 << hauteur << " "
                 << pixels << " "
                 << gpu << " TROP\n";
        }
    }

    if (meilleureEchelle == -1) {
        cout << "MEILLEURE AUCUNE\n";
    } else {
        cout << "MEILLEURE " << meilleureEchelle << '\n';
    }

    return 0;
}
