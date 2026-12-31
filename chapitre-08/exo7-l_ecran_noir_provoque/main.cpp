#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

int main() {
    int N;
    cin >> N;

    // Gestion des poignées des cibles.
    uint64_t prochainePoignee = 101;
    uint64_t cibleCourante = 0;

    // Poignée enregistrée dans la chaîne.
    uint64_t imageEnregistree = 0;

    // Numéro des images dessinées.
    int numeroImage = 0;

    // Compteurs.
    int affichees = 0;
    int noires = 0;
    int perimees = 0;

    for (int i = 0; i < N; i++) {
        string ordre;
        cin >> ordre;

        if (ordre == "cible") {
            int w, h;
            cin >> w >> h;

            // Créer une nouvelle cible.
            cibleCourante = prochainePoignee;

            cout << "CIBLE " << cibleCourante << " "
                 << w << " " << h << "\n";

            prochainePoignee++;
        }

        else if (ordre == "chaine") {
            // Une nouvelle chaîne est créée.
            // Son emplacement 0 est initialement vide.
            imageEnregistree = 0;
        }

        else if (ordre == "enregistre") {
            // Enregistrer la poignée de la cible courante.
            imageEnregistree = cibleCourante;
        }

        else if (ordre == "image") {
            numeroImage++;

            // Vérifier ce que la chaîne transmet au compositeur.
            if (imageEnregistree == 0) {
                cout << "IMAGE " << numeroImage << " NOIR\n";
                noires++;
            }

            else if (imageEnregistree == cibleCourante) {
                cout << "IMAGE " << numeroImage
                     << " AFFICHE " << imageEnregistree << "\n";
                affichees++;
            }

            else {
                cout << "IMAGE " << numeroImage
                     << " PERIMEE " << imageEnregistree << "\n";
                perimees++;
            }
        }
    }

    // Bilan final.
    cout << "AFFICHEES " << affichees << "\n";
    cout << "NOIRES " << noires << "\n";
    cout << "PERIMEES " << perimees << "\n";

    return 0;
}
