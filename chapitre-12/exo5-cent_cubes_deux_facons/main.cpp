#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Groupe {
    string maillage;
    string materiau;
    long long nombre;
};

int main() {
    long long E, M, c;
    cin >> E >> M >> c;

    int N;
    cin >> N;

    vector<Groupe> groupes;

    for (int i = 0; i < N; i++) {
        string maillage, materiau;
        cin >> maillage >> materiau;

        bool trouve = false;

        // Chercher si le groupe existe déjà.
        for (size_t j = 0; j < groupes.size(); j++) {
            if (groupes[j].maillage == maillage &&
                groupes[j].materiau == materiau) {
                groupes[j].nombre++;
                trouve = true;
                break;
            }
        }

        // Sinon, créer un nouveau groupe.
        if (!trouve) {
            groupes.push_back({maillage, materiau, 1});
        }
    }

    long long sommeOrdres = 0;

    if (groupes.empty()) {
        cout << "AUCUN GROUPE\n";
    } else {
        for (const Groupe& groupe : groupes) {
            // Nombre de paquets, arrondi à l'entier supérieur.
            long long ordres =
                (groupe.nombre + M - 1) / M;

            sommeOrdres += ordres;

            cout << "GROUPE "
                 << groupe.maillage << " "
                 << groupe.materiau << " "
                 << groupe.nombre << " ORDRES "
                 << ordres << '\n';
        }
    }

    // Coût de la méthode un objet par ordre.
    long long ordresUnParUn = E * N;
    long long cpuUnParUn = ordresUnParUn * c;

    // Coût de la méthode instanciée.
    long long ordresInstancies = E * sommeOrdres;
    long long cpuInstancie = ordresInstancies * c;

    // Gain obtenu grâce à l'instanciation.
    long long gain = cpuUnParUn - cpuInstancie;

    cout << "UN_PAR_UN " << ordresUnParUn
         << " CPU " << cpuUnParUn << '\n';

    cout << "INSTANCIE " << ordresInstancies
         << " CPU " << cpuInstancie << '\n';

    cout << "GAIN " << gain << '\n';

    return 0;
}
