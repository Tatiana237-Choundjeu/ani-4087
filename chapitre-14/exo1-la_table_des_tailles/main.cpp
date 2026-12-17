#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    int L, C;
    cin >> L >> C;

    int N;
    cin >> N;

    const double PI = acos(-1.0);
    const double D = static_cast<double>(L) / C;

    const double angleMinimal = 20.0 / D;
    const double demiAngleRad = (angleMinimal / 2.0) * PI / 180.0;

    int lisibles = 0;

    cout << fixed << setprecision(1);

    for (int i = 0; i < N; i++)
    {
        int h, d;
        cin >> h >> d;

        // Angle occupé par la lettre, converti en degrés.
        double angleRad = 2.0 * atan(
            static_cast<double>(h) / (2.0 * d)
        );

        double angleDeg = angleRad * 180.0 / PI;

        // Nombre de pixels couverts.
        double p = angleDeg * D;

        // Hauteur minimale pour couvrir 20 pixels.
        double mExact = 2.0 * d * tan(demiAngleRad);
        int m = static_cast<int>(ceil(mExact));

        string verdict;

        if (p < 12.0)
        {
            verdict = "ILLISIBLE";
        }
        else if (p < 20.0)
        {
            verdict = "PENIBLE";
        }
        else
        {
            verdict = "LISIBLE";
            lisibles++;
        }

        cout << h << " " << d << " " << p << " "
             << verdict << " " << m << "\n";
    }

    cout << "LISIBLES " << lisibles << " SUR " << N << "\n";

    return 0;
}
