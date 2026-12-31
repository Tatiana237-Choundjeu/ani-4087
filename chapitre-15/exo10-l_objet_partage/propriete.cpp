#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Message
{
    long long arrivee;
    int id;
    string action;
};

int main()
{
    int N;
    cin >> N;

    vector<Message> messages;

    for (int i = 0; i < N; i++)
    {
        long long t, lat;
        int id;
        string action;

        cin >> t >> id >> action >> lat;

        Message message;
        message.arrivee = t + lat;
        message.id = id;
        message.action = action;

        messages.push_back(message);
    }

    stable_sort(messages.begin(), messages.end(),
        [](const Message& a, const Message& b)
        {
            return a.arrivee < b.arrivee;
        });

    int proprietaire = 0;
    int accordes = 0;
    int refuses = 0;
    int ignores = 0;

    for (const Message& message : messages)
    {
        string resultat;

        if (message.action == "PRENDRE")
        {
            if (proprietaire == 0)
            {
                proprietaire = message.id;
                resultat = "ACCORDE";
                accordes++;
            }
            else
            {
                resultat = "REFUSE";
                refuses++;
            }
        }
        else if (message.action == "LACHER")
        {
            if (proprietaire == message.id)
            {
                proprietaire = 0;
                resultat = "RENDU";
            }
            else
            {
                resultat = "IGNORE";
                ignores++;
            }
        }

        cout << message.arrivee << " "
             << message.id << " "
             << message.action << " "
             << resultat << '\n';
    }

    cout << "ACCORDES " << accordes
         << " REFUSES " << refuses
         << " IGNORES " << ignores << '\n';

    cout << "PROPRIETAIRE " << proprietaire << '\n';

    return 0;
}
