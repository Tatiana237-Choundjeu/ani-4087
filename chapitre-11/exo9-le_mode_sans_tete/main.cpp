#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    long long hz;
    cin >> hz;

    if (hz <= 1) {
        hz = 72;
    }

    long long periode = 1000000000LL / hz;

    string mode;
    cin >> mode;

    long long lacet = 0;
    long long tangage = 0;
    long long x = 0;
    long long y = 1700;
    long long z = 0;

    if (mode == "FIXE") {
        cin >> lacet >> tangage >> x >> y >> z;
    }

    int T;
    cin >> T;

    vector<long long> horlogeA(T);
    vector<long long> horlogeB(T);

    for (int i = 0; i < T; i++) {
        cin >> horlogeA[i];
    }

    for (int i = 0; i < T; i++) {
        cin >> horlogeB[i];
    }

    cout << "PERIODE " << periode << '\n';
    cout << "POSE " << lacet << " " << tangage << " "
         << x << " " << y << " " << z << '\n';

    int premiereBrutDifferent = 0;
    int premiereRelatifDifferent = 0;

    for (int i = 0; i < T; i++) {
        long long preditA = horlogeA[i] + periode;
        long long preditB = horlogeB[i] + periode;

        long long brut = preditB - preditA;

        long long relatif =
            (preditB - (horlogeB[0] + periode))
            - (preditA - (horlogeA[0] + periode));

        long long scripte = static_cast<long long>(i + 1) * periode;

        cout << i + 1 << " BRUT " << brut
             << " RELATIF " << relatif
             << " SCRIPTE " << scripte << '\n';

        if (brut != 0 && premiereBrutDifferent == 0) {
            premiereBrutDifferent = i + 1;
        }

        if (relatif != 0 && premiereRelatifDifferent == 0) {
            premiereRelatifDifferent = i + 1;
        }
    }

    if (premiereBrutDifferent == 0) {
        cout << "BRUT IDENTIQUE\n";
    } else {
        cout << "BRUT DIFFERENT " << premiereBrutDifferent << '\n';
    }

    if (premiereRelatifDifferent == 0) {
        cout << "RELATIF IDENTIQUE\n";
    } else {
        cout << "RELATIF DIFFERENT " << premiereRelatifDifferent << '\n';
    }

    return 0;
}
