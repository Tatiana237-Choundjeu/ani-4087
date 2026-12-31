#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int main()
{
    int B, D, W;
    cin >> B >> D >> W;

    int t1, x1, t2, x2;
    cin >> t1 >> x1 >> t2 >> x2;

    int M;
    cin >> M;

    vector<int> instants(M);

    for (int i = 0; i < M; i++)
    {
        cin >> instants[i];
    }

    double vitesse = static_cast<double>(x2 - x1) / (t2 - t1);

    int dehorsSans = 0;
    int dehorsAvec = 0;

    for (int u : instants)
    {
        int silence = u - t2;

        double positionSans = x2 + vitesse * silence;

        long long xSans = llround(positionSans);

        string etatSans = (abs(xSans) > W) ? "DEHORS" : "DEDANS";

        if (etatSans == "DEHORS")
        {
            dehorsSans++;
        }

        cout << u << " SANS " << xSans << " " << etatSans;

        if (silence > D)
        {
            cout << " AVEC ABSENT";
        }
        else
        {
            double tempsBorne = min(static_cast<double>(silence),
                                    static_cast<double>(B));

            double positionAvec = x2 + vitesse * tempsBorne;

            long long xAvec = llround(positionAvec);

            string etatAvec = (abs(xAvec) > W) ? "DEHORS" : "DEDANS";

            if (etatAvec == "DEHORS")
            {
                dehorsAvec++;
            }

            cout << " AVEC " << xAvec << " " << etatAvec;
        }

        cout << '\n';
    }

    cout << "DEHORS SANS " << dehorsSans
         << " AVEC " << dehorsAvec << '\n';

    return 0;
}
