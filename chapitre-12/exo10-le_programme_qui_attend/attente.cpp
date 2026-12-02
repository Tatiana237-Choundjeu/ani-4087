#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

long long mediane(vector<long long> valeurs) {
    sort(valeurs.begin(), valeurs.end());
    return valeurs[(valeurs.size() - 1) / 2];
}

int main() {
    long long B;
    int R;

    cin >> B >> R;

    if (R == 0) {
        cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int serie = 0; serie < R; serie++) {
        string nom;
        int n;
        cin >> nom >> n;

        vector<long long> gpu(n);
        vector<long long> cpu(n);
        vector<long long> intervalle(n);

        for (int i = 0; i < n; i++) {
            cin >> gpu[i] >> cpu[i] >> intervalle[i];
        }

        long long g = mediane(gpu);
        long long c = mediane(cpu);
        long long inter = mediane(intervalle);

        long long cadence = 1000000LL / inter;

        bool gpuGrand = 2LL * g > B;
        bool cpuGrand = 2LL * c > B;

        string verdict;

        if (gpuGrand && cpuGrand) {
            verdict = "LES_DEUX";
        } else if (gpuGrand) {
            verdict = "CARTE";
        } else if (cpuGrand) {
            verdict = "PROCESSEUR";
        } else if (inter > B) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        cout << nom
             << " GPU " << g
             << " CPU " << c
             << " INTERVALLE " << inter
             << " CADENCE " << cadence
             << " " << verdict << '\n';
    }

    return 0;
}
