#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Ligne {
    string auteur;
    string texte;
    vector<int> dependances;
    bool gardee = true;
};

int main() {
    string premiereLigne;
    getline(cin, premiereLigne);

    stringstream lectureDefaut(premiereLigne);

    string motDefaut;
    int r;

    lectureDefaut >> motDefaut >> r;

    vector<int> defaut(r);

    for (int i = 0; i < r; i++) {
        lectureDefaut >> defaut[i];
    }

    int n;
    cin >> n;
    cin.ignore();

    vector<Ligne> lignes(n + 1);

    for (int i = 1; i <= n; i++) {
        string contenu;
        getline(cin, contenu);

        stringstream lecture(contenu);

        int numero;
        int d;

        lecture >> numero >> lignes[i].auteur >> d;

        for (int j = 0; j < d; j++) {
            int dependance;
            lecture >> dependance;
            lignes[i].dependances.push_back(dependance);
        }

        getline(lecture, lignes[i].texte);

        if (!lignes[i].texte.empty() &&
            lignes[i].texte[0] == ' ') {
            lignes[i].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;

    vector<int> decisives;

    for (int k = n; k >= 1; k--) {
        essais++;

        lignes[k].gardee = false;

        bool compilationPossible = true;

        for (int i = 1; i <= n; i++) {
            if (!lignes[i].gardee) {
                continue;
            }

            for (int dep : lignes[i].dependances) {
                if (!lignes[dep].gardee) {
                    compilationPossible = false;
                    break;
                }
            }

            if (!compilationPossible) {
                break;
            }
        }

        if (!compilationPossible) {
            lignes[k].gardee = true;
            refus++;
            continue;
        }

        bool defautPresent = true;

        for (int numero : defaut) {
            if (!lignes[numero].gardee) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            lignes[k].gardee = true;
            decisives.push_back(k);
        }
    }

    sort(decisives.begin(), decisives.end());

    int nombreGardees = 0;

    for (int i = 1; i <= n; i++) {
        if (lignes[i].gardee) {
            cout << i << " " << lignes[i].texte << "\n";
            nombreGardees++;
        }
    }

    cout << "LIGNES " << nombreGardees << "\n";
    cout << "ESSAIS " << essais << "\n";
    cout << "REFUS " << refus << "\n";

    cout << "DECISIVES";

    for (int numero : decisives) {
        cout << " " << numero;
    }

    cout << "\n";

    int plusPetite = -1;

    for (int numero : decisives) {
        if (lignes[numero].auteur == "APP") {
            plusPetite = numero;
            break;
        }
    }

    if (plusPetite != -1) {
        cout << "VERDICT REGARDEZ_LIGNE "
             << plusPetite << "\n";
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}