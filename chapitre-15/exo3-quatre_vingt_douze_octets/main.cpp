#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct TypeInfo
{
    long long taille;
    long long alignement;
};

TypeInfo obtenirType(const string& type)
{
    if (type == "U8" || type == "BOOL")
        return {1, 1};

    if (type == "U16")
        return {2, 2};

    if (type == "U32" || type == "F32")
        return {4, 4};

    if (type == "F64")
        return {8, 8};

    if (type == "VEC3")
        return {12, 4};

    if (type == "QUAT")
        return {16, 4};

    if (type == "POSE")
        return {28, 4};

    return {0, 1};
}

long long aligner(long long position, long long alignement)
{
    return ((position + alignement - 1) / alignement) * alignement;
}

int main()
{
    int K;
    cin >> K;

    vector<string> types(K);

    long long position = 0;
    long long brut = 0;
    long long alignementMax = 1;

    for (int i = 0; i < K; i++)
    {
        cin >> types[i];

        TypeInfo info = obtenirType(types[i]);

        position = aligner(position, info.alignement);

        cout << i + 1 << " " << types[i]
             << " " << position << '\n';

        position += info.taille;
        brut += info.taille;

        if (info.alignement > alignementMax)
        {
            alignementMax = info.alignement;
        }
    }

    long long structure = 0;

    if (K > 0)
    {
        structure = aligner(position, alignementMax);
    }

    long long datagramme = structure + 28;

    cout << "BRUT " << brut << '\n';
    cout << "STRUCTURE " << structure << '\n';
    cout << "DATAGRAMME " << datagramme << '\n';

    int L;
    cin >> L;

    for (int i = 0; i < L; i++)
    {
        long long P, H;
        cin >> P >> H;

        long long octets = structure * P * H;

        long long dixiemes = (octets * 10 + 512) / 1024;

        cout << P << " " << H << " "
             << octets << " "
             << dixiemes / 10 << "." << dixiemes % 10 << '\n';
    }

    return 0;
}
