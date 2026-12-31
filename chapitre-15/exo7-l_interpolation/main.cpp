#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

struct Pose
{
    int t;
    int x;
    int l;
};

double moduloPositif(double valeur, double diviseur)
{
    return fmod(fmod(valeur, diviseur) + diviseur, diviseur);
}

double normaliserLacet(double lacet)
{
    return moduloPositif(lacet, 360.0);
}

int main()
{
    int N;
    cin >> N;

    vector<Pose> poses(N);

    for (int i = 0; i < N; i++)
    {
        cin >> poses[i].t >> poses[i].x >> poses[i].l;
    }

    int M;
    cin >> M;

    vector<int> instants(M);

    for (int i = 0; i < M; i++)
    {
        cin >> instants[i];
    }

    double sautMaxBrut = 0.0;
    double sautMaxLisse = 0.0;

    double precedentBrut = 0.0;
    double precedentLisse = 0.0;

    for (int i = 0; i < M; i++)
    {
        int u = instants[i];

        int indice = 0;

        for (int j = 0; j < N; j++)
        {
            if (poses[j].t <= u)
            {
                indice = j;
            }
            else
            {
                break;
            }
        }

        double xBrut = poses[indice].x;
        double xLisse;
        double lLisse;

        if (u <= poses[0].t)
        {
            xLisse = poses[0].x;
            lLisse = poses[0].l;
        }
        else if (u >= poses[N - 1].t)
        {
            xLisse = poses[N - 1].x;
            lLisse = poses[N - 1].l;
        }
        else
        {
            int j = 0;

            while (j < N - 1 && poses[j + 1].t <= u)
            {
                j++;
            }

            const Pose &A = poses[j];
            const Pose &B = poses[j + 1];

            double f = static_cast<double>(u - A.t) / (B.t - A.t);

            xLisse = A.x + f * (B.x - A.x);

            double ecart = moduloPositif(B.l - A.l + 540.0, 360.0) - 180.0;

            lLisse = normaliserLacet(A.l + f * ecart);
        }

        double sautBrut = 0.0;
        double sautLisse = 0.0;

        if (i > 0)
        {
            sautBrut = abs(xBrut - precedentBrut);
            sautLisse = abs(xLisse - precedentLisse);

            sautMaxBrut = max(sautMaxBrut, sautBrut);
            sautMaxLisse = max(sautMaxLisse, sautLisse);
        }

        cout << defaultfloat
             << u
             << " BRUT " << poses[indice].x << " " << poses[indice].l
             << " LISSE " << fixed << setprecision(1)
             << xLisse << " " << lLisse << '\n';

        precedentBrut = xBrut;
        precedentLisse = xLisse;
    }

    cout << "SAUT_MAX BRUT " << fixed << setprecision(1)
         << sautMaxBrut
         << " LISSE " << sautMaxLisse << '\n';

    return 0;
}
