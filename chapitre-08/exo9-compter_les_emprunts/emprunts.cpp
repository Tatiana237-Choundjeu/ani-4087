#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n, N;
    cin >> n >> N;

    vector<string> trames(N);

    for (int i = 0; i < N; i++) {
        cin >> trames[i];
    }

    // État de la chaîne : true si une image reste empruntée.
    bool imageEmpruntee = false;

    int reussies = 0;
    int refusees = 0;
    int liberations = 0;

    int premiereFuite = 0;

    for (int i = 0; i < N; i++) {
        int numero = i + 1;

        // Chaque trame commence par un emprunt.
        if (imageEmpruntee) {
            refusees++;
            cout << numero << " BLOQUEE\n";
            continue;
        }

        // Le premier emprunt réussit.
        imageEmpruntee = true;
        reussies++;

        if (trames[i] == "normal") {
            // L'image est correctement libérée.
            imageEmpruntee = false;
            liberations++;

            cout << numero << " OK\n";
        }
        else if (trames[i] == "sortie") {
            // La trame sort sans libérer l'image.
            // C'est une fuite.
            if (premiereFuite == 0) {
                premiereFuite = numero;
            }

            cout << numero << " FUITE\n";
        }
        else if (trames[i] == "double") {
            // Le deuxième emprunt est refusé.
            refusees++;

            // Le premier emprunt est ensuite libéré.
            imageEmpruntee = false;
            liberations++;

            cout << numero << " DOUBLE\n";
        }
    }

    // Calcul du bilan.
    int ecart = reussies - liberations;

    cout << "REUSSIES " << reussies << "\n";
    cout << "REFUSEES " << refusees << "\n";
    cout << "LIBERATIONS " << liberations << "\n";
    cout << "ECART " << ecart << "\n";

    if (premiereFuite == 0) {
        cout << "PREMIERE FUITE AUCUNE\n";
    } else {
        cout << "PREMIERE FUITE " << premiereFuite << "\n";
    }

    return 0;
}
