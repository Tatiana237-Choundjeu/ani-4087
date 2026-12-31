#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

struct Point {
    long long x;
    long long z;
};

struct Mur {
    Point debut;
    Point fin;
};

// Arrondit au multiple le plus proche.
// En cas d'égalité, arrondit en s'éloignant de zéro.
long long aimanter(long long valeur, long long pas) {
    long long quotient = valeur / pas;
    long long reste = valeur % pas;

    long long valeurAbsolue = (reste < 0) ? -reste : reste;

    if (valeurAbsolue >= (pas + 1) / 2) {
        if (valeur > 0) {
            ++quotient;
        } else if (valeur < 0) {
            --quotient;
        }
    }

    return quotient * pas;
}

int main() {
    long long pas;
    int n;

    cin >> pas >> n;

    vector<Mur> murs(n);

    for (int i = 0; i < n; ++i) {
        string mode;
        long long x1, z1, x2, z2;

        cin >> mode >> x1 >> z1 >> x2 >> z2;

        if (mode == "AIMANTE") {
            x1 = aimanter(x1, pas);
            z1 = aimanter(z1, pas);
            x2 = aimanter(x2, pas);
            z2 = aimanter(z2, pas);
        }

        murs[i].debut = {x1, z1};
        murs[i].fin = {x2, z2};

        cout << i + 1 << " "
             << x1 << " "
             << z1 << " "
             << x2 << " "
             << z2 << "\n";
    }

    int joints = 0;
    long long fenteMax = 0;

    for (int i = 0; i < n; ++i) {
        int suivant = (i + 1) % n;

        long long ex = murs[i].fin.x - murs[suivant].debut.x;
        long long ez = murs[i].fin.z - murs[suivant].debut.z;

        if (ex == 0 && ez == 0) {
            ++joints;
        }

        long double distance = sqrtl(
            static_cast<long double>(ex) * ex
            + static_cast<long double>(ez) * ez
        );

        long long fente = static_cast<long long>(floorl(distance));

        if (fente > fenteMax) {
            fenteMax = fente;
        }
    }

    cout << "JOINTS " << joints << " SUR " << n << "\n";
    cout << "FENTE_MAX " << fenteMax << "\n";

    return 0;
}
