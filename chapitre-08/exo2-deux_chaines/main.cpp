#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;

    int acceptees = 0;
    int emplacements = 0;
    int occupes = 0;
    int gauche = 0;
    int droit = 0;
    int sansNom = 0;

    for (int i = 0; i < N; i++) {
        int largeur, hauteur, images, oeil;
        string nom;

        cin >> largeur >> hauteur >> images >> oeil >> nom;

        // Remplacer le tiret par le nom affiché.
        string nomAffiche = (nom == "-") ? "SANS-NOM" : nom;

        // Vérifier d'abord les dimensions.
        if (largeur == 0 || hauteur == 0) {
            cout << "REFUSEE " << nomAffiche << " TAILLE\n";
        }

        // Vérifier ensuite le nombre d'images.
        else if (images == 0 || images > 4) {
            cout << "REFUSEE " << nomAffiche << " IMAGES\n";
        }

        // La chaîne est acceptée.
        else {
            string nomOeil = (oeil == 0) ? "GAUCHE" : "DROIT";

            cout << "CHAINE " << nomAffiche << " "
                 << largeur << " " << hauteur << " "
                 << images << " " << nomOeil << "\n";

            acceptees++;
            emplacements += 4;
            occupes += images;

            if (oeil == 0) {
                gauche++;
            } else {
                droit++;
            }

            if (nom == "-") {
                sansNom++;
            }
        }
    }

    // Bilan final.
    cout << "ACCEPTEES " << acceptees << "\n";
    cout << "EMPLACEMENTS " << emplacements << "\n";
    cout << "OCCUPES " << occupes << "\n";
    cout << "GAUCHE " << gauche << "\n";
    cout << "DROIT " << droit << "\n";
    cout << "SANS NOM " << sansNom << "\n";

    return 0;
}
