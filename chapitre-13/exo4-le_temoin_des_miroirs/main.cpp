#include <iostream>
#include <string>

using namespace std;

int main() {
    string motMoteur;
    string correction;

    cin >> motMoteur >> correction;

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    // Traitement de chaque sprite
    for (int i = 0; i < n; i++) {
        string nom;

        long long x, y, w, h;
        int fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        long long attenduU0 = x;
        long long attenduV0 = y;
        long long attenduU1 = x + w;
        long long attenduV1 = y + h;

        if (fx == 1) {
            attenduU0 = x + w;
            attenduU1 = x;
        }

        if (fy == 1) {
            attenduV0 = y + h;
            attenduV1 = y;
        }

        long long u0 = x;
        long long v0 = y;
        long long u1 = x + w;
        long long v1 = y + h;

        if (correction == "AVEC_CORRECTION") {
            u0 = attenduU0;
            v0 = attenduV0;
            u1 = attenduU1;
            v1 = attenduV1;
        }

        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else if (u0 == attenduU0 &&
                 v0 == attenduV0 &&
                 u1 == attenduU1 &&
                 v1 == attenduV1) {
            verdict = "OK";
        }
        else {
            verdict = "ECHEC";
            echecs++;
        }
        // Affichage du resultat du sprite
        cout << nom << " "
             << u0 << " "
             << v0 << " "
             << u1 << " "
             << v1 << " "
             << verdict << "\n";
    }

    // Bilan final
    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";

    if (echecs > 0) {
        cout << "DEFAUT_PROUVE OUI\n";
    }
    else {
        cout << "DEFAUT_PROUVE NON\n";
    }

    return 0;
}