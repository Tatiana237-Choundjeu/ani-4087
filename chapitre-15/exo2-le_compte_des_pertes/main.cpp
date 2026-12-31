#include <iostream>
#include <set>
#include <iomanip>

using namespace std;

int main() {
    long long I, B;
    cin >> I >> B;

    int N;
    cin >> N;

    set<long long> numeros;

    for (int i = 0; i < N; ++i) {
        long long numero;
        cin >> numero;
        numeros.insert(numero);
    }

    // Cas particulier : aucun paquet reçu.
    if (numeros.empty()) {
        cout << "RECUS 0\n";
        cout << "DOUBLONS 0\n";
        cout << "ATTENDUS 0\n";
        cout << "PERDUS 0\n";
        cout << "TAUX 0.00\n";
        cout << "RAFALE 0\n";
        cout << "SILENCE 0\n";
        cout << "VERDICT FLUIDE\n";
        return 0;
    }

    // Nombre de paquets différents reçus.
    long long recus = static_cast<long long>(numeros.size());

    // Nombre de doublons.
    long long doublons = N - recus;

    // Premier et dernier numéros reçus.
    long long minimum = *numeros.begin();
    long long maximum = *numeros.rbegin();

    // Nombre total de paquets attendus.
    long long attendus = maximum - minimum + 1;

    // Nombre total de paquets perdus.
    long long perdus = attendus - recus;

    // Calcul exact du taux en centièmes de pourcentage.
    // L'ajout de attendus / 2 permet l'arrondi au plus proche,
    // avec les demi-centièmes arrondis vers le haut.
    long long taux = (perdus * 10000 + attendus / 2) / attendus;

    // Recherche de la plus longue rafale de pertes.
    long long rafale = 0;
    long long precedent = minimum;

    for (auto it = next(numeros.begin()); it != numeros.end
