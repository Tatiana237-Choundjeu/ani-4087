#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

using namespace std;

// Convertit quatre octets Big Endian en entier non signé.
uint64_t decoder(const vector<uint32_t>& octets, int debut) {
    uint64_t valeur = 0;

    for (int i = 0; i < 4; ++i) {
        valeur = (valeur << 8) | octets[debut + i];
    }

    return valeur;
}

int main() {
    uint64_t monId;
    cin >> monId;

    int N;
    cin >> N;

    uint64_t recus = 0;
    uint64_t soi = 0;
    uint64_t invalides = 0;

    for (int i = 1; i <= N; ++i) {
        int n;
        cin >> n;

        vector<uint32_t> octets;

        for (int j = 0; j < n; ++j) {
            string hexadecimal;
            cin >> hexadecimal;

            uint32_t valeur = static_cast<uint32_t>(
                stoul(hexadecimal, nullptr, 16)
            );

            octets.push_back(valeur);
        }

        if (n != 8) {
            cout << i << " INVALIDE\n";
            ++invalides;
        } else {
            uint64_t identifiant = decoder(octets, 0);
            uint64_t compteur = decoder(octets, 4);

            if (identifiant == monId) {
                cout << i << " SOI\n";
                ++soi;
            } else {
                cout << i << " " << identifiant
                     << " " << compteur << '\n';
                ++recus;
            }
        }
    }

    cout << "RECUS " << recus
         << " SOI " << soi
         << " INVALIDES " << invalides << '\n';

    return 0;
}
