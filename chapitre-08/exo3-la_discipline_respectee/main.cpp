#include <iostream>
#include <string>

using namespace std;

int main() {
    int n, N;
    cin >> n >> N;

    // État de la chaîne
    int prochaine = 0;
    int imageEmpruntee = -1;

    // Informations sur les images
    bool dessinEffectue = false;
    bool nouvelleImageRendue = false;
    bool derniereImageDessinee = false;

    // Compteurs
    int soumises = 0;
    int refus = 0;
    int horsEmprunt = 0;

    for (int i = 0; i < N; i++) {
        string ordre;
        cin >> ordre;

        if (ordre == "acquire") {
            if (imageEmpruntee != -1) {
                cout << "ACQUIRE REFUSE\n";
                refus++;
            } else {
                imageEmpruntee = prochaine;
                dessinEffectue = false;

                cout << "ACQUIRE " << imageEmpruntee << "\n";
            }
        }

        else if (ordre == "draw") {
            if (imageEmpruntee == -1) {
                cout << "DRAW HORS EMPRUNT\n";
                horsEmprunt++;
            } else {
                dessinEffectue = true;

                cout << "DRAW " << imageEmpruntee << "\n";
            }
        }

        else if (ordre == "release") {
            if (imageEmpruntee == -1) {
                cout << "RELEASE REFUSE\n";
                refus++;
            } else {
                // Mémoriser l'image qui vient d'être rendue
                derniereImageDessinee = dessinEffectue;
                nouvelleImageRendue = true;

                // Libérer l'image
                imageEmpruntee = -1;

                // Passer à l'image suivante
                prochaine = (prochaine + 1) % n;

                cout << "RELEASE OK\n";
            }
        }

        else if (ordre == "submit") {
            if (imageEmpruntee != -1) {
                cout << "SUBMIT REFUSE EMPRUNTEE\n";
                refus++;
            }

            else if (!nouvelleImageRendue) {
                cout << "SUBMIT REFUSE RIEN\n";
                refus++;
            }

            else {
                int j = (prochaine + n - 1) % n;

                if (derniereImageDessinee) {
                    cout << "SUBMIT " << j << "\n";
                } else {
                    cout << "SUBMIT " << j << " VIDE\n";
                }

                soumises++;
                nouvelleImageRendue = false;
            }
        }
    }

    // Bilan final
    cout << "SOUMISES " << soumises << "\n";
    cout << "REFUS " << refus << "\n";
    cout << "HORS EMPRUNT " << horsEmprunt << "\n";

    return 0;
}
