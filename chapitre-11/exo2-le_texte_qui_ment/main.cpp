#include <iostream>
#include <string>
#include <vector>
using namespace std;

// vrai si la liste contient le mot
bool contient(const vector<string> &liste, const string &mot) {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i] == mot) {
            return true;
        }
    }
    return false;
}

int main() {
    int h;
    cin >> h;

    vector<string> hashs;                // le hash de chaque commit
    vector<vector<string> > etats;       // les fonctions presentes apres chaque commit
    vector<string> presentes;            // les fonctions presentes a l'instant

    for (int i = 0; i < h; i++) {
        string hash, action;
        int k;
        cin >> hash >> action >> k;
        for (int j = 0; j < k; j++) {
            string f;
            cin >> f;
            if (action == "AJOUTE") {
                // ajouter une fonction deja presente ne change rien
                if (!contient(presentes, f)) {
                    presentes.push_back(f);
                }
            } else {
                // retirer une fonction absente ne change rien
                for (size_t p = 0; p < presentes.size(); p++) {
                    if (presentes[p] == f) {
                        presentes.erase(presentes.begin() + p);
                        break;
                    }
                }
            }
        }
        hashs.push_back(hash);
        etats.push_back(presentes);
    }

    int a;
    cin >> a;
    int mensonges = 0;

    for (int k = 1; k <= a; k++) {
        string hash, etat, fonction;
        cin >> hash >> etat >> fonction;

        // le commit ou l'annonce a ete ecrite
        int ecrit = 0;
        for (int i = 0; i < h; i++) {
            if (hashs[i] == hash) {
                ecrit = i;
            }
        }

        // l'annonce est vraie au commit i ?
        // A_VENIR est vraie si la fonction est absente, DISPONIBLE si elle est presente
        int dernier = h - 1;
        bool vraieAuDernier;
        if (etat == "A_VENIR") {
            vraieAuDernier = !contient(etats[dernier], fonction);
        } else {
            vraieAuDernier = contient(etats[dernier], fonction);
        }

        if (vraieAuDernier) {
            cout << "ANNONCE " << k << " VRAI\n";
        } else {
            // on remonte tant que l'annonce est fausse,
            // sans jamais depasser le commit ou elle a ete ecrite
            int depuis = dernier;
            while (depuis > ecrit) {
                bool vraiePrecedent;
                if (etat == "A_VENIR") {
                    vraiePrecedent = !contient(etats[depuis - 1], fonction);
                } else {
                    vraiePrecedent = contient(etats[depuis - 1], fonction);
                }
                if (vraiePrecedent) {
                    break;
                }
                depuis = depuis - 1;
            }
            cout << "ANNONCE " << k << " MENT " << hashs[depuis] << "\n";
            mensonges = mensonges + 1;
        }
    }

    cout << "MENSONGES " << mensonges << "\n";
    return 0;
}
