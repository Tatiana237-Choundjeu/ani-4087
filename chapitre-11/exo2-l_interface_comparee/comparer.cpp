#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int nombreA;
    cin >> nombreA;

    vector<string> listeA;
    unordered_set<string> ensembleA;

    for (int i = 0; i < nombreA; i++) {
        string nom;
        cin >> nom;
        listeA.push_back(nom);
        ensembleA.insert(nom);
    }

    int nombreB;
    cin >> nombreB;

    vector<string> listeB;
    unordered_set<string> ensembleB;

    for (int i = 0; i < nombreB; i++) {
        string nom;
        cin >> nom;
        listeB.push_back(nom);
        ensembleB.insert(nom);
    }

    int deux = 0;
    for (const string& nom : ensembleA) {
        if (ensembleB.count(nom) > 0) {
            deux++;
        }
    }

    vector<string> seulA;
    vector<string> seulB;

    unordered_set<string> dejaA;
    for (const string& nom : listeA) {
        if (ensembleB.count(nom) == 0 && dejaA.insert(nom).second) {
            seulA.push_back(nom);
        }
    }

    unordered_set<string> dejaB;
    for (const string& nom : listeB) {
        if (ensembleA.count(nom) == 0 && dejaB.insert(nom).second) {
            seulB.push_back(nom);
        }
    }

    int differentes = static_cast<int>(seulA.size() + seulB.size());
    int unionNoms = static_cast<int>(ensembleA.size());

    for (const string& nom : ensembleB) {
        unionNoms += ensembleA.count(nom) == 0 ? 1 : 0;
    }

    cout << "DEUX " << deux << '\n';

    for (const string& nom : seulA) {
        cout << "SEUL_A " << nom << '\n';
    }

    for (const string& nom : seulB) {
        cout << "SEUL_B " << nom << '\n';
    }

    cout << "DIFFERENTES " << differentes
         << " SUR " << unionNoms << '\n';

    return 0;
}
