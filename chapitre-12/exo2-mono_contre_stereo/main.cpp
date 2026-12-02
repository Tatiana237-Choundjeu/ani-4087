#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Tache {
    string nom;
    long long cout;
    char dependance;
};

int main() {
    int N;
    cin >> N;

    vector<Tache> taches(N);

    long long mono = 0;
    long long stereo = 0;

    for (int i = 0; i < N; i++) {
        cin >> taches[i].nom
            >> taches[i].cout
            >> taches[i].dependance;

        // Chaque tâche compte une fois en mono.
        mono += taches[i].cout;

        // En stéréo, seules les tâches V sont doublées.
        if (taches[i].dependance == 'V') {
            stereo += 2 * taches[i].cout;
        } else {
            stereo += taches[i].cout;
        }
    }

    // Rapport entre le coût stéréo et le coût mono.
    cout << "MONO " << mono << '\n';
    cout << "STEREO " << stereo << '\n';

    if (mono == 0) {
        cout << "RAPPORT AUCUN\n";
    } else {
        long long rapport = stereo * 100 / mono;
        cout << "RAPPORT " << rapport << '\n';
    }

    // Coût d'une stéréo naïve : tout est doublé.
    long long naif = 2 * mono;
    cout << "NAIF " << naif << '\n';

    // Économie réalisée grâce à une bonne organisation.
    long long economie = naif - stereo;
    cout << "ECONOMIE " << economie << '\n';

    // Afficher les noms des tâches qui doublent.
    cout << "DOUBLENT";

    bool aucune = true;

    for (int i = 0; i < N; i++) {
        if (taches[i].dependance == 'V') {
            cout << " " << taches[i].nom;
            aucune = false;
        }
    }

    if (aucune) {
        cout << " AUCUN";
    }

    cout << '\n';

    return 0;
}
