#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    const double PI = 3.14159265358979323846;

    int v, dz;
    cin >> v >> dz;

    int N;
    cin >> N;

    if (N == 0)
    {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double x = 0.0;
    double z = 0.0;
    double distanceTotale = 0.0;

    for (int i = 1; i <= N; i++)
    {
        int lacet, tangage, sx, sy, dt;
        cin >> lacet >> tangage >> sx >> sy >> dt;

        // Vérification de la zone morte du joystick
        if (sx * sx + sy * sy < dz * dz)
        {
            cout << i << " "
                 << llround(x) << " "
                 << llround(z) << " "
                 << "ZONE_MORTE\n";

            continue;
        }

        // Conversion des angles en radians
        double yaw = lacet * PI / 180.0;
        double pitch = tangage * PI / 180.0;

        // Calcul du vecteur avant
        double fx = -sin(yaw) * cos(pitch);
        double fz = -cos(yaw) * cos(pitch);

        // Projection du vecteur sur le plan horizontal
        double L = sqrt(fx * fx + fz * fz);

        // Vérification si le regard est vertical
        if (L <= 0.0001)
        {
            cout << i << " "
                 << llround(x) << " "
                 << llround(z) << " "
                 << "VERTICAL\n";

            continue;
        }

        // Normalisation du vecteur avant
        fx /= L;
        fz /= L;

        // Calcul du vecteur droite
        double rx = -fz;
        double rz = fx;

        // Calcul de la magnitude du joystick
        double a = sqrt(sx * sx + sy * sy) / 1000.0;

        // Conversion de la deadzone
        double m = dz / 1000.0;

        // Remappage de la zone utile du joystick
        double u = (a - m) / (1.0 - m);

        // Calcul de la distance parcourue pendant cette image
        double d = v * u * dt / 1000.0;

        // Normalisation de la direction du joystick
        double nx = sx / (1000.0 * a);
        double ny = sy / (1000.0 * a);

        // Calcul du déplacement horizontal
        double px = (fx * ny + rx * nx) * d;
        double pz = (fz * ny + rz * nx) * d;

        // Mise à jour de la position du monde
        x += px;
        z += pz;

        // Accumulation de la distance parcourue
        distanceTotale += sqrt(px * px + pz * pz);

        // Affichage du résultat pour l'image courante
        cout << i << " "
             << llround(x) << " "
             << llround(z) << " "
             << "MARCHE\n";
    }

    // Affichage de la distance totale parcourue
    cout << "DISTANCE " << llround(distanceTotale) << "\n";

    return 0;
}
