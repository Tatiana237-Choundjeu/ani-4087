#include <iostream>
#include <string>

using namespace std;

int main() {
    int K;
    cin >> K;

    if (K == 0) {
        cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (int i = 1; i <= K; i++) {
        string D, V, L, R, B, G;
        cin >> D >> V >> L >> R >> B >> G;

        int chargees = 0;
        int liberees = 0;

        bool bibliothequeChargee = false;
        bool pointEntree = false;
        bool variableChargee = false;

        string source;

        if (D == "SIMULATEUR") {
            cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {

            // 1. Variable d'environnement
            if (V != "-") {
                if (V == "ABSENT") {
                    cout << i << " VARIABLE IGNOREE\n";
                } else {
                    cout << i << " VARIABLE CHARGEE\n";

                    chargees++;
                    bibliothequeChargee = true;
                    variableChargee = true;

                    if (V == "BON") {
                        pointEntree = true;
                        source = "VARIABLE";
                    } else {
                        cout << i << " SANS_ENTREE\n";
                        liberees++;
                        bibliothequeChargee = false;
                    }
                }
            }

            // 2. Loader standard
            // Il est essayé uniquement si la variable n'a rien chargé.
            if (!variableChargee && !bibliothequeChargee) {

                if (L == "ABSENT") {
                    cout << i << " LOADER ABSENT\n";
                } else if (L != "-") {
                    cout << i << " LOADER CHARGE\n";

                    chargees++;
                    bibliothequeChargee = true;

                    if (L == "BON") {
                        pointEntree = true;
                        source = "LOADER";
                    } else {
                        cout << i << " SANS_ENTREE\n";
                        liberees++;
                        bibliothequeChargee = false;
                    }
                }
            }

            // 3. Découverte directe
            if (!pointEntree) {
                cout << i << " DIRECT " << R << "\n";

                if (R == "BON" || R == "NEGO_KO") {
                    chargees++;
                    bibliothequeChargee = true;

                    if (R == "BON") {
                        pointEntree = true;
                        source = "DIRECT";
                    }
                }
            }

            // 4. Activation du backend
            if (pointEntree) {
                cout << i << " BACKEND OPENXR " << source << "\n";

                if (B == "NON") {
                    cout << i << " LIAISON ECHOUEE\n";

                    if (bibliothequeChargee) {
                        liberees++;
                        bibliothequeChargee = false;
                    }
                } else {
                    // Liaison réussie
                    pointEntree = true;
                }

                if (B == "NON") {
                    pointEntree = false;
                }

            } else {
                cout << i << " BACKEND INDISPONIBLE\n";

                if (bibliothequeChargee) {
                    liberees++;
                    bibliothequeChargee = false;
                }
            }
        }

        // 5. Niveau final
        if (pointEntree && B == "OUI" && D == "OPENXR") {
            cout << i << " NIVEAU 1 CASQUE\n";
        } else if (G == "OUI") {
            cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }

        cout << i << " CHARGEES " << chargees
             << " LIBEREES " << liberees << "\n";
    }

    return 0;
}
