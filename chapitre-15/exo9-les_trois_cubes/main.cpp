#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main()
{
    int monId;
    string mode;
    cin >> monId >> mode;

    long long ex, ey, ez;
    cin >> ex >> ey >> ez;

    int C;
    cin >> C;

    vector<string> couleurs(C);

    for (int i = 0; i < C; i++)
    {
        cin >> couleurs[i];
    }

    int N;
    cin >> N;

    unordered_map<int, string> couleursIdentifiants;

    int posesDessinees = 0;
    bool ecranUni = false;

    for (int i = 0; i < N; i++)
    {
        int id, k;
        long long hx, hy, hz;

        cin >> id >> hx >> hy >> hz >> k;

        if (mode == "FILTRE" && id == monId)
        {
            cout << id << " SOI IGNORE\n";
            continue;
        }

        if (couleursIdentifiants.find(id) == couleursIdentifiants.end())
        {
            int rang = static_cast<int>(couleursIdentifiants.size());
            couleursIdentifiants[id] = couleurs[rang % C];
        }

        string couleur = couleursIdentifiants[id];

        int rotation = ((k % 4) + 4) % 4;

        int avantX = 0;
        int avantZ = 0;
        int droiteX = 0;
        int droiteZ = 0;

        if (rotation == 0)
        {
            avantX = 0;
            avantZ = -1;
            droiteX = 1;
            droiteZ = 0;
        }
        else if (rotation == 1)
        {
            avantX = -1;
            avantZ = 0;
            droiteX = 0;
            droiteZ = -1;
        }
        else if (rotation == 2)
        {
            avantX = 0;
            avantZ = 1;
            droiteX = -1;
            droiteZ = 0;
        }
        else
        {
            avantX = 1;
            avantZ = 0;
            droiteX = 0;
            droiteZ = 1;
        }

        long long regardX = hx + 100LL * avantX;
        long long regardY = hy;
        long long regardZ = hz + 100LL * avantZ;

        cout << id << " COULEUR " << couleur
             << " REGARD " << regardX
             << " " << regardY
             << " " << regardZ << '\n';

        long long vx = ex - hx;
        long long vy = ey - hy;
        long long vz = ez - hz;

        long long G = vx * droiteX + vz * droiteZ;
        long long F = vx * avantX + vz * avantZ;

        if (G > -90 && G < 90 &&
            vy > -110 && vy < 110 &&
            F > -100 && F < 100)
        {
            ecranUni = true;
        }

        posesDessinees++;
    }

    cout << "DESSINES " << posesDessinees
         << " CUBES " << 3 * posesDessinees << '\n';

    if (ecranUni)
    {
        cout << "ECRAN UNI\n";
    }
    else
    {
        cout << "ECRAN NORMAL\n";
    }

    return 0;
}
