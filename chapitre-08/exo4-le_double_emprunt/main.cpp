#include <iostream>
#include <cstdint>
#include <array>

using namespace std;

int main() {
    int n, N;
    uint32_t v;

    cin >> n >> v >> N;

    // Les 26 variables a à z.
    array<uint32_t, 26> variables;

    for (int i = 0; i < 26; i++) {
        variables[i] = v;
    }

    // État de la chaîne.
    int prochaine = 0;
    bool empruntee = false;

    for (int i = 0; i < N; i++) {
        string ordre;
        cin >> ordre;

        if (ordre == "acquire") {
            char lettre;
            cin >> lettre;

            int indice = lettre - 'a';

            if (empruntee) {
                // Refus : la variable conserve sa valeur.
                cout << "ACQUIRE FAUX " << lettre << " "
                     << variables[indice] << "\n";
            } else {
                // Emprunt réussi.
                variables[indice] = static_cast<uint32_t>(prochaine);
                empruntee = true;

                cout << "ACQUIRE VRAI " << lettre << " "
                     << variables[indice] << "\n";
            }
        }

        else if (ordre == "release") {
            if (!empruntee) {
                // Rien à libérer.
                cout << "RELEASE FAUX\n";
            } else {
                // Libération réussie.
                prochaine = (prochaine + 1) % n;
                empruntee = false;

                cout << "RELEASE VRAI\n";
            }
        }

        else if (ordre == "last") {
            int dernier = (prochaine + n - 1) % n;
            cout << "LAST " << dernier << "\n";
        }
    }

    // Bilan final.
    cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << "\n";
    cout << "PROCHAINE " << prochaine << "\n";

    return 0;
}
