#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

bool lireEntierPositif(const string& texte, unsigned long long& valeur) {
    if (texte.empty()) {
        return false;
    }

    try {
        size_t position = 0;
        unsigned long long nombre = stoull(texte, &position);

        if (position != texte.size() || nombre == 0) {
            return false;
        }

        valeur = nombre;
        return true;
    } catch (...) {
        return false;
    }
}

bool lireNombre(const string& texte, double& valeur) {
    if (texte.empty()) {
        return false;
    }

    char* fin = nullptr;
    valeur = strtod(texte.c_str(), &fin);

    return fin != texte.c_str()
        && *fin == '\0'
        && isfinite(valeur);
}

int main() {
    string ligne;

    if (!getline(cin, ligne)) {
        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    istringstream entete(ligne);

    string mot, nom, version, prochainTexte, extra;
    unsigned long long prochain;

    if (!(entete >> mot >> nom >> version >> prochainTexte)
        || (entete >> extra)
        || mot != "lieu"
        || !lireEntierPositif(prochainTexte, prochain)) {
        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    if (version != "1") {
        cout << "REFUS VERSION\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    set<unsigned long long> identifiants;
    unsigned long long plusGrandId = 0;

    int charges = 0;
    int ignores = 0;
    int corriges = 0;
    int numeroLigne = 1;

    while (getline(cin, ligne)) {
        ++numeroLigne;

        istringstream lecture(ligne);
        vector<string> mots;
        string motLu;

        while (lecture >> motLu) {
            mots.push_back(motLu);
        }

        string raison;

        unsigned long long id = 0;
        double valeurs[10];

        if (mots.size() != 13 || mots[0] != "element") {
            raison = "TRONQUEE";
        } else if (!lireEntierPositif(mots[1], id)) {
            raison = "TRONQUEE";
        } else {
            bool nombresValides = true;

            for (int i = 0; i < 10; ++i) {
                if (!lireNombre(mots[i + 3], valeurs[i])) {
                    nombresValides = false;
                    break;
                }
            }

            if (!nombresValides) {
                raison = "TRONQUEE";
            } else if (mots[2] != "cube"
                       && mots[2] != "plan"
                       && mots[2] != "sphere") {
                raison = "FORME";
            } else if (identifiants.count(id) != 0) {
                raison = "DOUBLON";
            } else if (valeurs[7] <= 0
                       || valeurs[8] <= 0
                       || valeurs[9] <= 0) {
                raison = "TAILLE";
            } else {
                double norme = sqrt(
                    valeurs[3] * valeurs[3]
                    + valeurs[4] * valeurs[4]
                    + valeurs[5] * valeurs[5]
                    + valeurs[6] * valeurs[6]
                );

                if (norme < 0.000001) {
                    raison = "ORIENTATION";
                } else {
                    identifiants.insert(id);
                    ++charges;

                    if (id > plusGrandId) {
                        plusGrandId = id;
                    }

                    if (fabs(norme - 1.0) > 0.001) {
                        cout << numeroLigne << " CORRIGEE";

                        cout << fixed << setprecision(4);

                        for (int i = 3; i <= 6; ++i) {
                            cout << " " << valeurs[i] / norme;
                        }

                        cout << defaultfloat << "\n";
                        ++corriges;
                    } else {
                        cout << numeroLigne << " OK\n";
                    }
                }
            }
        }

        if (!raison.empty()) {
            cout << numeroLigne << " IGNOREE " << raison << "\n";
            ++ignores;
        }
    }

    unsigned long long prochainId = prochain;

    if (plusGrandId < numeric_limits<unsigned long long>::max()
        && plusGrandId + 1 > prochainId) {
        prochainId = plusGrandId + 1;
    }

    cout << "CHARGES " << charges
         << " IGNORES " << ignores
         << " CORRIGES " << corriges << "\n";

    cout << "PROCHAIN " << prochainId << "\n";

    return 0;
}
