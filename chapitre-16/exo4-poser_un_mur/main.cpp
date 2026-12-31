#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cmath>

using namespace std;

struct Mur {
    int id;
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

int main() {
    int n;
    cin >> n;

    if (n == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    map<int, Mur> lieu;

    vector<Mur> faites;
    vector<Mur> defaites;

    int prochainId = 1;
    int boutonAvant = 0;

    long long premierX = 0;
    long long premierZ = 0;

    long long courantX = 0;
    long long courantZ = 0;

    for (int i = 1; i <= n; ++i) {
        string commande;
        cin >> commande;

        string phase;

        if (commande == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = faites.back();
                faites.pop_back();

                lieu.erase(mur.id);
                defaites.push_back(mur);

                phase = "ANNULE";
            }
        } else if (commande == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = defaites.back();
                defaites.pop_back();

                lieu[mur.id] = mur;
                faites.push_back(mur);

                phase = "REFAIT";
            }
        } else {
            int bouton;
            long long x, z;

            bouton = stoi(commande);
            cin >> x >> z;

            if (bouton == 1 && boutonAvant == 0) {
                premierX = x;
                premierZ = z;

                courantX = x;
                courantZ = z;

                phase = "DEBUT";
            } else if (bouton == 1 && boutonAvant == 1) {
                courantX = x;
                courantZ = z;

                phase = "APERCU";
            } else if (bouton == 0 && boutonAvant == 1) {
                long double dx =
                    static_cast<long double>(courantX) - premierX;

                long double dz =
                    static_cast<long double>(courantZ) - premierZ;

                long double distanceCarree = dx * dx + dz * dz;

                if (distanceCarree < 100.0L) {
                    phase = "TROP_COURT";
                } else {
                    Mur mur;

                    mur.id = prochainId++;
                    mur.x1 = premierX;
                    mur.z1 = premierZ;
                    mur.x2 = courantX;
                    mur.z2 = courantZ;

                    lieu[mur.id] = mur;
                    faites.push_back(mur);

                    defaites.clear();

                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }

            boutonAvant = bouton;
        }

        cout << i << " " << phase << " "
             << lieu.size() << " "
             << faites.size() << " "
             << defaites.size() << "\n";
    }

    if (lieu.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const auto& paire : lieu) {
            const Mur& mur = paire.second;

            cout << "MUR " << mur.id << " "
                 << mur.x1 << " "
                 << mur.z1 << " "
                 << mur.x2 << " "
                 << mur.z2 << "\n";
        }
    }

    return 0;
}
