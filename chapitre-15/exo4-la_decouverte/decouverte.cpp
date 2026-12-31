#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Hote
{
    string ip;
    string code;
    long long derniereBalise;
};

int main()
{
    long long T;
    int N;

    cin >> T >> N;

    vector<Hote> hotes;

    int arrivees = 0;
    int partis = 0;

    for (int i = 0; i < N; i++)
    {
        long long t;
        string evenement;

        cin >> t >> evenement;

        // Retirer les hôtes dont l'âge dépasse le délai T.
        for (size_t j = 0; j < hotes.size();)
        {
            if (t - hotes[j].derniereBalise > T)
            {
                cout << t << " PARTI "
                     << hotes[j].ip << " "
                     << hotes[j].code << '\n';

                hotes.erase(hotes.begin() + j);
                partis++;
            }
            else
            {
                j++;
            }
        }

        if (evenement == "BALISE")
        {
            string ip;
            string code;

            cin >> ip >> code;

            bool trouve = false;

            for (Hote& hote : hotes)
            {
                if (hote.ip == ip && hote.code == code)
                {
                    hote.derniereBalise = t;
                    trouve = true;
                    break;
                }
            }

            if (!trouve)
            {
                Hote nouveau;
                nouveau.ip = ip;
                nouveau.code = code;
                nouveau.derniereBalise = t;

                hotes.push_back(nouveau);
                arrivees++;
            }
        }
        else if (evenement == "LISTE")
        {
            if (hotes.empty())
            {
                cout << t << " VIDE\n";
            }
            else
            {
                for (const Hote& hote : hotes)
                {
                    cout << t << " HOTE "
                         << hote.ip << " "
                         << hote.code << " "
                         << t - hote.derniereBalise << '\n';
                }
            }
        }
    }

    cout << "ARRIVEES " << arrivees
         << " PARTIS " << partis << '\n';

    return 0;
}
