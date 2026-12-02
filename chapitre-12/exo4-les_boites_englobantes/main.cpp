#include <iostream>
#include <algorithm>

using namespace std;

struct Point {
    long long x;
    long long z;
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

struct Vue {
    long long cx;
    long long cz;
    int k;
};

Point transformer(Point p, const Vue& vue) {
    p.x -= vue.cx;
    p.z -= vue.cz;

    switch (vue.k) {
        case 0:
            break;

        case 1:
            swap(p.x, p.z);
            p.z = -p.z;
            break;

        case 2:
            p.x = -p.x;
            p.z = -p.z;
            break;

        case 3:
            swap(p.x, p.z);
            p.x = -p.x;
            break;
    }

    return p;
}

bool eliminer(const Objet& objet, const Vue& vue,
              long long F, bool boiteJuste) {
    long long centreX = boiteJuste ? objet.x : 0;
    long long centreZ = boiteJuste ? objet.z : 0;

    Point coins[4] = {
        {centreX - objet.hx, centreZ - objet.hz},
        {centreX - objet.hx, centreZ + objet.hz},
        {centreX + objet.hx, centreZ - objet.hz},
        {centreX + objet.hx, centreZ + objet.hz}
    };

    bool droite = true;
    bool gauche = true;
    bool fond = true;

    for (int i = 0; i < 4; i++) {
        Point p = transformer(coins[i], vue);

        if (p.x + p.z <= 0) {
            droite = false;
        }

        if (p.z - p.x <= 0) {
            gauche = false;
        }

        if (p.z >= -F) {
            fond = false;
        }
    }

    return droite || gauche || fond;
}

int main() {
    long long F;
    int V;

    cin >> F >> V;

    if (V == 0) {
        cout << "AUCUNE VUE\n";
        return 0;
    }

    Vue vues[1000];

    for (int i = 0; i < V; i++) {
        cin >> vues[i].cx
            >> vues[i].cz
            >> vues[i].k;
    }

    int N;
    cin >> N;

    Objet objets[1000];

    for (int i = 0; i < N; i++) {
        cin >> objets[i].x
            >> objets[i].z
            >> objets[i].hx
            >> objets[i].hz;
    }

    for (int i = 0; i < V; i++) {
        int eliminesJustes = 0;
        int eliminesOublies = 0;

        for (int j = 0; j < N; j++) {
            if (eliminer(objets[j], vues[i], F, true)) {
                eliminesJustes++;
            }

            if (eliminer(objets[j], vues[i], F, false)) {
                eliminesOublies++;
            }
        }

        cout << "VUE " << i + 1
             << " JUSTE ELIMINES " << eliminesJustes
             << " DESSINES " << N - eliminesJustes << '\n';

        cout << "VUE " << i + 1
             << " OUBLI ELIMINES " << eliminesOublies
             << " DESSINES " << N - eliminesOublies << '\n';
    }

    return 0;
}
