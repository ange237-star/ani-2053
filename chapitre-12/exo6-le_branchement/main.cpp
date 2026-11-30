#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Evenement {
    long long seconde;
    string action;
};

int main() {
    string ligne;

    getline(cin, ligne);
    string mode;
    {
        istringstream lecture(ligne);
        string mot;
        lecture >> mot >> mode;
    }

    getline(cin, ligne);
    long long intervalle = 0;
    {
        istringstream lecture(ligne);
        string mot;
        lecture >> mot >> intervalle;
    }

    getline(cin, ligne);
    string document;
    {
        istringstream lecture(ligne);
        string mot;
        lecture >> mot >> document;
    }

    vector<Evenement> evenements;
    long long fin = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream lecture(ligne);
        Evenement evenement;
        lecture >> evenement.seconde >> evenement.action;

        if (evenement.action.empty()) {
            continue;
        }

        evenements.push_back(evenement);
        if (evenement.action == "FIN") {
            fin = evenement.seconde;
            break;
        }
    }

    string cheminCourant = document;
    long long changements = 0;
    long long changementsDocument = 0;
    long long ecoule = 0;
    bool etoile = false;
    bool change = false;

    size_t indice = 0;

    for (long long seconde = 0; seconde <= fin; seconde++) {
        bool termine = false;

        while (indice < evenements.size() &&
               evenements[indice].seconde == seconde) {
            string action = evenements[indice].action;
            indice++;

            if (action == "FIN") {
                termine = true;
                break;
            }

            if (action == "CHANGE") {
                changements++;
                change = true;
                etoile = true;
            }
            else if (action == "CTRL_S") {
                cout << seconde << " MANUEL "
                     << cheminCourant << " " << changements << '\n';

                if (cheminCourant == document) {
                    changementsDocument = changements;
                }

                etoile = false;
                change = false;
                ecoule = 0;
            }
        }

        if (termine) {
            break;
        }

        if (seconde >= 1) {
            ecoule++;

            if (change && ecoule >= intervalle) {
                string cheminSecours = cheminCourant + ".auto";
                cout << seconde << " AUTO "
                     << cheminSecours << " " << changements << '\n';

                change = false;
                ecoule = 0;

                if (mode == "NAIF") {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }
            }
        }
    }

    cout << "FIN " << fin << '\n';
    cout << "CHEMIN_COURANT " << cheminCourant << '\n';
    cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
    cout << "DOCUMENT " << changementsDocument
         << " SUR " << changements << '\n';
    cout << "HORS_DOCUMENT "
         << changements - changementsDocument << '\n';

    return 0;
}
