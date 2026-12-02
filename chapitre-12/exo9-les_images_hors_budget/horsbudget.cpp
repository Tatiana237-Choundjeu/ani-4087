#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long B, L;
    int N;

    cin >> B >> L >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    vector<long long> temps(N);
    long long somme = 0;
    long long maximum = 0;
    long long horsBudget = 0;

    int longueurActuelle = 0;
    int debutActuel = 0;
    int meilleureLongueur = 0;
    int meilleurDebut = 0;

    for (int i = 0; i < N; i++) {
        cin >> temps[i];

        somme += temps[i];

        if (temps[i] > maximum || i == 0) {
            maximum = temps[i];
        }

        if (temps[i] > B) {
            horsBudget++;

            if (longueurActuelle == 0) {
                debutActuel = i + 1;
            }

            longueurActuelle++;

            if (longueurActuelle > meilleureLongueur) {
                meilleureLongueur = longueurActuelle;
                meilleurDebut = debutActuel;
            }
        } else {
            longueurActuelle = 0;
        }
    }

    vector<long long> tries = temps;
    sort(tries.begin(), tries.end());

    long long moyenne = somme / N;
    long long mediane = tries[(N - 1) / 2];
    long long pourMille = horsBudget * 1000 / N;

    cout << "MOYENNE " << moyenne << '\n';
    cout << "MEDIANE " << mediane << '\n';
    cout << "MAX " << maximum << '\n';
    cout << "HORS_BUDGET " << horsBudget << '\n';
    cout << "POUR_MILLE " << pourMille << '\n';

    long long debutClasse = (tries[0] / L) * L;
    long long finClasse = (maximum / L) * L;

    for (long long a = debutClasse; a <= finClasse; a += L) {
        int compte = 0;

        for (int i = 0; i < N; i++) {
            if (temps[i] >= a && temps[i] < a + L) {
                compte++;
            }
        }

        cout << "HISTO " << a << " " << compte << '\n';
    }

    if (meilleureLongueur == 0) {
        cout << "SERIE 0\n";
    } else {
        cout << "SERIE " << meilleureLongueur
             << " DEBUT " << meilleurDebut << '\n';
    }

    return 0;
}
