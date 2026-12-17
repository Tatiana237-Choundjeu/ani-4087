#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double cx, cy, zp, W, H;

    cin >> cx >> cy >> zp >> W >> H;

    int PX, PY;
    cin >> PX >> PY;

    int R;
    cin >> R;

    int touches = 0;

    for (int i = 1; i <= R; i++)
    {
        double ox, oy, oz;
        double dx, dy, dz;

        cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // 1. La main est derriere le panneau ou dans son plan
        if (oz <= zp)
        {
            cout << i << " DOS\n";
        }
        // 2. Le rayon est parallele au panneau
        else if (dz == 0)
        {
            cout << i << " PARALLELE\n";
        }
        // 3. Le rayon s'eloigne du panneau
        else if (dz > 0)
        {
            cout << i << " OPPOSE\n";
        }
        else
        {
            // Calcul du parametre d'intersection
            double t = (zp - oz) / dz;

            // Coordonnees du point d'intersection
            double x = ox + t * dx;
            double y = oy + t * dy;

            // Coordonnees normalisees sur le panneau
            double u = (x - (cx - W / 2.0)) / W;
            double v = ((cy + H / 2.0) - y) / H;

            // Verification que le point est dans le panneau
            if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0)
            {
                cout << i << " HORS\n";
            }
            else
            {
                // Conversion en coordonnees de pixels
                int col = static_cast<int>(u * PX);
                int lig = static_cast<int>(v * PY);

                cout << i << " PIXEL "
                     << col << " " << lig << "\n";

                touches++;
            }
        }
    }

    cout << "TOUCHES " << touches
         << " SUR " << R << "\n";

    return 0;
}
