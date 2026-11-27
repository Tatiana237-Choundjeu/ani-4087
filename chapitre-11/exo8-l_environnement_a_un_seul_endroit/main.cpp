#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>

using namespace std;

int lireNombre(const string& texte, size_t& position, bool& trouve) {
    while (position < texte.size() &&
           isspace(static_cast<unsigned char>(texte[position]))) {
        position++;
    }

    size_t debut = position;

    if (position < texte.size() &&
        (texte[position] == '+' || texte[position] == '-')) {
        position++;
    }

    size_t debutChiffres = position;

    while (position < texte.size() &&
           isdigit(static_cast<unsigned char>(texte[position]))) {
        position++;
    }

    if (position == debutChiffres) {
        trouve = false;
        return 0;
    }

    trouve = true;

    try {
        return stoi(texte.substr(debut, position - debut));
    } catch (...) {
        return texte[debut] == '-' ? -2147483647 - 1 : 2147483647;
    }
}

int main() {
    string backend, demi, profondeur, liste;
    string loader;
    int hz, latence;

    cin >> backend >> hz >> demi >> profondeur >> liste >> latence;
    cin.ignore();

    getline(cin, loader);

    string poseType;
    cin >> poseType;

    int pose[5] = {0, 0, 0, 0, 0};

    if (poseType == "FIXE") {
        for (int i = 0; i < 5; i++) {
            cin >> pose[i];
        }
    }

    int M;
    cin >> M;
    cin.ignore();

    int appliquees = 0;
    int ignorees = 0;

    for (int i = 0; i < M; i++) {
        string ligne;
        getline(cin, ligne);

        size_t egal = ligne.find('=');

        if (egal == string::npos) {
            ignorees++;
            continue;
        }

        string nom = ligne.substr(0, egal);
        string valeur = ligne.substr(egal + 1);

        if (valeur.empty()) {
            ignorees++;
            continue;
        }

        bool applique = false;

        if (nom == "NK_XR_BACKEND") {
            if (valeur == "openxr") {
                backend = "OPENXR";
                applique = true;
            }
        }

        else if (nom == "NK_XR_HZ") {
            size_t position = 0;
            bool trouve = false;
            hz = lireNombre(valeur, position, trouve);
            applique = true;
        }

        else if (nom == "NK_XR_SIM_LATENCY_MS") {
            size_t position = 0;
            bool trouve = false;
            latence = lireNombre(valeur, position, trouve);
            applique = true;
        }

        else if (nom == "NK_XR_HALF_RATE" ||
                 nom == "NK_XR_DEPTH_LAYER" ||
                 nom == "NK_XR_LIST_EXT") {

            string resultat = "OUI";

            if (valeur[0] == '0' || valeur == "false") {
                resultat = "NON";
            }

            if (nom == "NK_XR_HALF_RATE") {
                demi = resultat;
            } else if (nom == "NK_XR_DEPTH_LAYER") {
                profondeur = resultat;
            } else {
                liste = resultat;
            }

            applique = true;
        }

        else if (nom == "NK_XR_OPENXR_LOADER") {
            loader = valeur;
            applique = true;
        }

        else if (nom == "NK_XR_SIM_POSE") {
            int valeurs[5];
            int nombre = 0;
            size_t position = 0;
            bool trouve = true;

            while (nombre < 5) {
                int n = lireNombre(valeur, position, trouve);

                if (!trouve) {
                    break;
                }

                valeurs[nombre++] = n;

                while (position < valeur.size() &&
                       (valeur[position] == ',' ||
                        isspace(static_cast<unsigned char>(valeur[position])))) {
                    position++;
                }
            }

            if (nombre == 5) {
                for (int j = 0; j < 5; j++) {
                    pose[j] = valeurs[j];
                }

                poseType = "FIXE";
                applique = true;
            }
        }

        if (applique) {
            appliquees++;
        } else {
            ignorees++;
        }
    }

    cout << "BACKEND " << backend << "\n";
    cout << "HZ " << hz << "\n";
    cout << "DEMI " << demi << "\n";
    cout << "PROFONDEUR " << profondeur << "\n";
    cout << "LISTE " << liste << "\n";
    cout << "LOADER " << loader << "\n";
    cout << "LATENCE " << latence << "\n";

    if (poseType == "LIBRE") {
        cout << "POSE LIBRE\n";
    } else {
        cout << "POSE FIXE";

        for (int i = 0; i < 5; i++) {
            cout << " " << pose[i];
        }

        cout << "\n";
    }

    cout << "APPLIQUEES " << appliquees << "\n";
    cout << "IGNOREES " << ignorees << "\n";

    return 0;
}
