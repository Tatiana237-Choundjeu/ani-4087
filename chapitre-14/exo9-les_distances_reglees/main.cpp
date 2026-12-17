#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

struct Configuration
{
    string modele;
    double min;
    double max;
    double c;
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int K;
    cin >> K;

    vector<Configuration> configurations(K);

    for (int i = 0; i < K; i++)
    {
        int r;

        cin >> configurations[i].modele
            >> configurations[i].min
            >> configurations[i].max
            >> r;

        configurations[i].c = r / 100.0;
    }

    int N;
    cin >> N;

    vector<int> distances(N);

    for (int i = 0; i < N; i++)
    {
        cin >> distances[i];
    }

    cout << fixed << setprecision(3);

    for (int i = 0; i < K; i++)
    {
        const Configuration &config = configurations[i];

        double gainMin = 1.0;
        double gainMax = 0.0;

        for (int j = 0; j < N; j++)
        {
            double dist = distances[j];
            double gain = 1.0;

            if (config.modele == "INVERSE")
            {
                if (dist < config.min)
                {
                    gain = 1.0;
                }
                else if (dist > config.max)
                {
                    gain = 0.0;
                }
                else
                {
                    gain = config.min /
                           (config.min + config.c * (dist - config.min));
                }
            }
            else if (config.modele == "LINEAIRE")
            {
                gain = 1.0 - config.c *
                       (dist - config.min) /
                       (config.max - config.min);

                gain = max(0.0, min(1.0, gain));
            }
            else if (config.modele == "EXPONENTIEL")
            {
                if (dist < config.min)
                {
                    gain = 1.0;
                }
                else
                {
                    gain = pow(dist / config.min, -config.c);
                    gain = max(0.0, min(1.0, gain));
                }
            }
            else if (config.modele == "AUCUN")
            {
                gain = 1.0;
            }

            // Arrondi du gain au millième
            gain = round(gain * 1000.0) / 1000.0;

            cout << i + 1 << " " << distances[j]
                 << " " << gain << "\n";

            // Calcul de l'écart sur les gains arrondis
            gainMin = min(gainMin, gain);
            gainMax = max(gainMax, gain);
        }

        double ecart = (N == 0) ? 0.0 : gainMax - gainMin;

        cout << i + 1 << " ECART " << ecart << "\n";
    }

    return 0;
}
