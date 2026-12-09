#include <iostream>
using namespace std;

int main()
{
    long long vmax, F, Pf, Po, hz;
    int N;

    cin >> vmax >> F >> Pf >> Po >> hz >> N;

    long long fermeture = 0;
    long long maximum = 0;
    int imagesAssombries = 0;

    for (int i = 1; i <= N; i++)
    {
        long long vitesse;
        cin >> vitesse;

        // Limiter la vitesse à vmax
        if (vitesse > vmax)
            vitesse = vmax;

        // Calculer la cible proportionnelle à la vitesse
        long long cible = (F * vitesse) / vmax;

        // Adapter progressivement le vignettage
        if (cible > fermeture)
        {
            fermeture += Pf;

            if (fermeture > cible)
                fermeture = cible;
        }
        else if (cible < fermeture)
        {
            fermeture -= Po;

            if (fermeture < cible)
                fermeture = cible;
        }

        // Mettre à jour les statistiques
        if (fermeture > maximum)
            maximum = fermeture;

        if (fermeture > 0)
            imagesAssombries++;

        cout << i << " " << cible << " " << fermeture << "\n";
    }

    // Nombre d'images nécessaires pour une fermeture complète
    long long imagesFermeture = (F + Pf - 1) / Pf;

    // Nombre d'images nécessaires pour une ouverture complète
    long long imagesOuverture = (F + Po - 1) / Po;

    // Durées en millisecondes
    long long tempsFermeture = (imagesFermeture * 1000) / hz;
    long long tempsOuverture = (imagesOuverture * 1000) / hz;

    // Affichage du bilan
    cout << "FERMETURE " << imagesFermeture
         << " IMAGES " << tempsFermeture << " MS\n";

    cout << "OUVERTURE " << imagesOuverture
         << " IMAGES " << tempsOuverture << " MS\n";

    cout << "MAX " << maximum
         << " IMAGES_ASSOMBRIES " << imagesAssombries << "\n";

    return 0;
}
