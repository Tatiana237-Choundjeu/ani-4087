#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

using ll = long long;

struct Point
{
    ll x, z;
};

struct Mur
{
    Point a, b;
};

// Calcul du produit vectoriel
ll orientation(Point a, Point b, Point c)
{
    return (b.x - a.x) * (c.z - a.z)
         - (b.z - a.z) * (c.x - a.x);
}

// Vérifie si un point appartient à un segment
bool surSegment(Point a, Point b, Point p)
{
    return orientation(a, b, p) == 0
        && p.x >= min(a.x, b.x)
        && p.x <= max(a.x, b.x)
        && p.z >= min(a.z, b.z)
        && p.z <= max(a.z, b.z);
}

// Vérifie si deux segments se coupent
bool intersection(Point a, Point b, Point c, Point d)
{
    ll o1 = orientation(a, b, c);
    ll o2 = orientation(a, b, d);
    ll o3 = orientation(c, d, a);
    ll o4 = orientation(c, d, b);

    // Gestion des points alignés et des extrémités
    if (o1 == 0 && surSegment(a, b, c)) return true;
    if (o2 == 0 && surSegment(a, b, d)) return true;
    if (o3 == 0 && surSegment(c, d, a)) return true;
    if (o4 == 0 && surSegment(c, d, b)) return true;

    // Intersection classique
    bool cond1 = (o1 > 0 && o2 < 0) || (o1 < 0 && o2 > 0);
    bool cond2 = (o3 > 0 && o4 < 0) || (o3 < 0 && o4 > 0);

    return cond1 && cond2;
}

// Vérifie si un rayon rencontre au moins un mur
bool rayonBloque(Point auditeur, Point cible,
                 const vector<Mur>& murs)
{
    for (const Mur& mur : murs)
    {
        if (intersection(auditeur, cible, mur.a, mur.b))
        {
            return true;
        }
    }

    return false;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll e, sx, sz;
    cin >> e >> sx >> sz;

    int W;
    cin >> W;

    vector<Mur> murs(W);

    for (int i = 0; i < W; i++)
    {
        cin >> murs[i].a.x >> murs[i].a.z
            >> murs[i].b.x >> murs[i].b.z;
    }

    int N;
    cin >> N;

    Point cibles[3] = {
        {sx, sz},
        {sx + e, sz},
        {sx, sz + e}
    };

    int precedentV1 = -1;
    int precedentV3 = -1;

    int saut1 = 0;
    int saut3 = 0;

    for (int i = 1; i <= N; i++)
    {
        Point auditeur;
        cin >> auditeur.x >> auditeur.z;

        int b1 = 0;
        int b3 = 0;

        // Tester les trois rayons
        for (int j = 0; j < 3; j++)
        {
            bool bloque = rayonBloque(
                auditeur,
                cibles[j],
                murs
            );

            if (bloque)
            {
                b3++;

                if (j == 0)
                {
                    b1 = 1;
                }
            }
        }

        // Calcul avec un rayon
        int v1 = 1000 - 700 * b1;
        int c1 = 1000 - 900 * b1;

        // Calcul avec trois rayons
        int attenuation = (700 * b3 + 1) / 3;

        int v3 = 1000 - attenuation;
        int c3 = 1000 - 300 * b3;

        // Calcul des sauts entre deux positions
        if (precedentV1 != -1)
        {
            saut1 = max(saut1, abs(v1 - precedentV1));
            saut3 = max(saut3, abs(v3 - precedentV3));
        }

        precedentV1 = v1;
        precedentV3 = v3;

        // Affichage du résultat
        cout << i
             << " UN " << b1
             << " " << v1
             << " " << c1
             << " TROIS " << b3
             << " " << v3
             << " " << c3
             << "\n";
    }

    cout << "SAUT_MAX UN " << saut1
         << " TROIS " << saut3 << "\n";

    return 0;
}
