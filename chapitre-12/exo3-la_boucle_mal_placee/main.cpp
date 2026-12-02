#include <iostream>
#include <string>

using namespace std;

int main() {
    long long v, dt, T;

    cin >> v >> dt >> T;

    long long attendue = T * v * dt;

    int N;
    cin >> N;

    cout << "ATTENDUE " << attendue << '\n';

    int fausses = 0;

    for (int i = 1; i <= N; i++) {
        int E, K;
        string D;

        cin >> E >> D >> K;

        // Déterminer le nombre de mises à jour par image.
        int u;

        if (D == "DEHORS") {
            u = 1;
        } else {
            u = E;
        }

        // Calculer la position après T images.
        long long position = (T * u * v * dt) / K;

        // Déterminer le verdict.
        string verdict;

        if (u == K) {
            verdict = "JUSTE";
        } else if (u > K) {
            verdict = "TROP_VITE";
        } else {
            verdict = "TROP_LENT";
        }

        if (verdict != "JUSTE") {
            fausses++;
        }

        cout << i
             << " MAJ " << u
             << " POSITION " << position
             << " " << verdict << '\n';
    }

    cout << "FAUSSES " << fausses << '\n';

    return 0;
}
