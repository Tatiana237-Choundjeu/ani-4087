#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

bool tientBudget(long long temps, long long frequence) {
    return temps * frequence <= 10000;
}

string etat(long long temps, long long frequence) {
    return tientBudget(temps, frequence) ? "OK" : "TROP";
}

int main() {
    long long F;
    cin >> F;

    long long sd, sr;
    cin >> sd >> sr;

    long long td, tr;
    cin >> td >> tr;

    int N;
    cin >> N;

    long long sommeD = 0;
    long long sommeR = 0;

    int faussesAlertes = 0;
    int vraisProblemes = 0;

    cout << fixed << setprecision(2);

    for (int i = 1; i <= N; ++i) {
        long long d, r;
        cin >> d >> r;

        sommeD += d;
        sommeR += r;

        bool debugOK = tientBudget(d, F);
        bool releaseOK = tientBudget(r, F);

        string verdict;

        if (debugOK && releaseOK) {
            verdict = "RIEN";
        } else if (!debugOK && releaseOK) {
            verdict = "FAUSSE_ALERTE";
            ++faussesAlertes;
        } else if (!debugOK && !releaseOK) {
            verdict = "VRAI_PROBLEME";
        } else {
            verdict = "A_VERIFIER";
        }

        if (!releaseOK) {
            ++vraisProblemes;
        }

        cout << i << " "
             << (debugOK ? "OK" : "TROP") << " "
             << (releaseOK ? "OK" : "TROP") << " "
             << verdict << "\n";
    }

    cout << "TAILLE " << static_cast<double>(sd) / sr << "\n";
    cout << "DEMARRAGE " << static_cast<double>(td) / tr << "\n";

    if (N > 0) {
        cout << "IMAGE "
             << static_cast<double>(sommeD) / sommeR << "\n";
    }

    cout << "FAUSSES_ALERTES " << faussesAlertes
         << " VRAIS_PROBLEMES " << vraisProblemes << "\n";

    return 0;
}
