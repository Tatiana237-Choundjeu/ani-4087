#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Poste {
    string nom;
    long long cout;
};

int main() {
    long long tout;
    int N;

    cin >> tout >> N;

    vector<Poste> postes;
    long long total = 0;

    for (int i = 0; i < N; i++) {
        string nom;
        long long temps;

        cin >> nom >> temps;

        long long cout = tout - temps;

        postes.push_back({nom, cout});
        total += cout;
    }

    // Classer les postes du plus coûteux au moins coûteux.
    // stable_sort conserve l'ordre initial en cas d'égalité.
    stable_sort(postes.begin(), postes.end(),
        [](const Poste& a, const Poste& b) {
            return a.cout > b.cout;
        });

    for (int i = 0; i < N; i++) {
        cout << i + 1 << " "
             << postes[i].nom << " "
             << postes[i].cout << '\n';
    }

    cout << "TOTAL " << total << '\n';
    cout << "RESTE " << tout - total << '\n';

    return 0;
}
