#include <iostream>
using namespace std;

int main() {
    long long hz, ipd, N;
    cin >> hz >> ipd >> N;

    long long x, y, z, k0, dk, vx;
    cin >> x >> y >> z >> k0 >> dk >> vx;

    if (hz <= 1) {
        hz = 72;
    }

    long long periode = 1000000000LL / hz;
    long long demi = ipd / 2;

    cout << "PERIODE " << periode << '\n';

    for (long long t = 1; t <= N; t++) {
        long long decalage = t - 1;
        long long hx = x + decalage * vx;
        long long lacet = ((k0 + decalage * dk) % 4 + 4) % 4;

        long long droiteX = 0;
        long long droiteZ = 0;

        if (lacet == 0) {
            droiteX = 1;
            droiteZ = 0;
        } else if (lacet == 1) {
            droiteX = 0;
            droiteZ = -1;
        } else if (lacet == 2) {
            droiteX = -1;
            droiteZ = 0;
        } else {
            droiteX = 0;
            droiteZ = 1;
        }

        long long gx = hx - demi * droiteX;
        long long gz = z - demi * droiteZ;
        long long dx = hx + demi * droiteX;
        long long dz = z + demi * droiteZ;

        cout << t << " G " << gx << " " << y << " " << gz
             << " D " << dx << " " << y << " " << dz
             << " I " << t * periode << '\n';
    }

    return 0;
}
