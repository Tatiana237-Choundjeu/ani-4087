#include <iostream>
#include <cstdint>

using namespace std;

int main() {
    int N;
    cin >> N;

    int refusees = 0;
    int fauxSigne = 0;
    int fauxNonSigne = 0;

    for (int i = 0; i < N; i++) {
        int n;
        uint64_t r;

        cin >> n >> r;

        // Vérifier si la chaîne est valide.
        if (n == 0 || n > 4) {
            cout << n << " " << r << " REFUSEE\n";
            refusees++;
            continue;
        }

        // Calcul de la prochaine image sur 64 bits.
        int prochaine = static_cast<int>(r % static_cast<uint64_t>(n));

        // Formule correcte utilisée par le moteur.
        int juste = (prochaine + n - 1) % n;

        // Calcul avec un entier signé.
        int signe = (prochaine - 1) % n;

        // Calcul avec un entier non signé sur 32 bits.
        uint32_t prochaineNonSignee =
            static_cast<uint32_t>(prochaine);

        uint32_t numerateur =
            prochaineNonSignee - static_cast<uint32_t>(1);

        uint32_t nonsigne =
            numerateur % static_cast<uint32_t>(n);

        // Comparer les deux méthodes à la formule correcte.
        if (signe != juste) {
            fauxSigne++;
        }

        if (nonsigne != static_cast<uint32_t>(juste)) {
            fauxNonSigne++;
        }

        // Afficher les résultats de cet état.
        cout << n << " " << r << " "
             << prochaine << " "
             << juste << " "
             << signe << " "
             << nonsigne << "\n";
    }

    // Bilan final.
    cout << "REFUSEES " << refusees << "\n";
    cout << "FAUX SIGNE " << fauxSigne << "\n";
    cout << "FAUX NON SIGNE " << fauxNonSigne << "\n";

    return 0;
}
