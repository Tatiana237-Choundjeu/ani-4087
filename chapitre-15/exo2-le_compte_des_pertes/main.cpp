#include <iostream>
#include <set>
#include <iomanip>
#include <iterator>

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

    long long recus = static_cast<long long>(numeros.size());
    long long doublons = N - recus;

    long long minimum = *numeros.begin();
    long long maximum = *numeros.rbegin();

    long long attendus = maximum - minimum + 1;
    long long perdus = attendus - recus;

    // Calcul du taux avec un arrondi au centième.
    long long taux = (perdus * 10000 + attendus / 2) / attendus;

    // Recherche de la plus longue rafale de pertes.
    long long rafale = 0;
    long long precedent = minimum;

    for (auto it = std::next(numeros.begin());
         it != numeros.end(); ++it) {

        long long manque = *it - precedent - 1;

        if (manque > rafale) {
            rafale = manque;
        }

        precedent = *it;
    }

    // Calcul de la durée maximale du silence.
    long long silence = (rafale + 1) * I;

    cout << "RECUS " << recus << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "ATTENDUS " << attendus << '\n';
    cout << "PERDUS " << perdus << '\n';

    cout << "TAUX " << taux / 100 << '.'
         << setw(2) << setfill('0') << taux % 100 << '\n';

    cout << "RAFALE " << rafale << '\n';
    cout << "SILENCE " << silence << '\n';

    if (silence > B) {
        cout << "VERDICT FIGE\n";
    } else {
        cout << "VERDICT FLUIDE\n";
    }

    return 0;
}
