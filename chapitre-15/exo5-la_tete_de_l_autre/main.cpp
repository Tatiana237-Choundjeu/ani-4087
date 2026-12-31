#include <iostream>
#include <string>
#include <cmath>
#include <array>

using namespace std;

struct Vecteur
{
    double x;
    double y;
    double z;
};

struct Quaternion
{
    double x;
    double y;
    double z;
    double w;
};

Vecteur produitVectoriel(const Vecteur& p, const Vecteur& q)
{
    return {
        p.y * q.z - p.z * q.y,
        p.z * q.x - p.x * q.z,
        p.x * q.y - p.y * q.x
    };
}

Vecteur tourner(const Vecteur& v, const Quaternion& q)
{
    Vecteur u = {q.x, q.y, q.z};

    Vecteur c1 = produitVectoriel(u, v);
    Vecteur c2 = produitVectoriel(u, c1);

    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

array<long long, 3> enMilliemes(const Vecteur& v)
{
    return {
        llround(v.x * 1000.0),
        llround(v.y * 1000.0),
        llround(v.z * 1000.0)
    };
}

void afficherVecteur(const array<long long, 3>& v)
{
    cout << v[0] << " " << v[1] << " " << v[2];
}

int main()
{
    string ordre;
    cin >> ordre;

    int N;
    cin >> N;

    const double PI = acos(-1.0);

    const Vecteur avant = {0.0, 0.0, -1.0};
    const Vecteur haut = {0.0, 1.0, 0.0};

    int erreurs = 0;

    for (int i = 1; i <= N; i++)
    {
        int a, b;
        cin >> a >> b;

        double ha = (a * PI / 180.0) / 2.0;
        double hb = (b * PI / 180.0) / 2.0;

        Quaternion envoye;

        envoye.x = cos(ha) * sin(hb);
        envoye.y = sin(ha) * cos(hb);
        envoye.z = -sin(ha) * sin(hb);
        envoye.w = cos(ha) * cos(hb);

        Quaternion recu;

        if (ordre == "XYZW")
        {
            recu = envoye;
        }
        else
        {
            recu.w = envoye.x;
            recu.x = envoye.y;
            recu.y = envoye.z;
            recu.z = envoye.w;
        }

        Vecteur avantEnvoye = tourner(avant, envoye);
        Vecteur hautEnvoye = tourner(haut, envoye);

        Vecteur avantRecu = tourner(avant, recu);
        Vecteur hautRecu = tourner(haut, recu);

        array<long long, 3> ae = enMilliemes(avantEnvoye);
        array<long long, 3> he = enMilliemes(hautEnvoye);

        array<long long, 3> ar = enMilliemes(avantRecu);
        array<long long, 3> hr = enMilliemes(hautRecu);

        cout << i << " ENVOYE ";
        afficherVecteur(ae);
        cout << " ";

        afficherVecteur(he);
        cout << '\n';

        bool avantIdentique = (ae == ar);
        bool hautIdentique = (he == hr);

        string verdict;

        if (avantIdentique && hautIdentique)
        {
            verdict = "JUSTE";
        }
        else if (!avantIdentique)
        {
            verdict = "FAUX";
        }
        else
        {
            verdict = "RENVERSE";
        }

        if (verdict != "JUSTE")
        {
            erreurs++;
        }

        cout << i << " RECU ";
        afficherVecteur(ar);
        cout << " ";

        afficherVecteur(hr);
        cout << " " << verdict << '\n';
    }

    cout << "ERREURS " << erreurs << " SUR " << N << '\n';

    return 0;
}
