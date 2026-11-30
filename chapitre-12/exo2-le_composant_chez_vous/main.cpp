#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    string ligne;
    getline(cin, ligne);

    istringstream premiereLigne(ligne);
    string mot;
    long long intervalle;
    string document;

    premiereLigne >> mot >> intervalle >> mot >> document;

    long long temps = 0;
    long long ecoule = 0;
    int sauvegardes = 0;
    int echecs = 0;

    bool change = false;
    bool disqueOK = true;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream commande(ligne);
        string action;
        commande >> action;

        if (action == "TOUCH") {
            change = true;
        }
        else if (action == "TICK") {
            long long duree;
            commande >> duree;

            if (duree > 0) {
                temps += duree;
                ecoule += duree;
            }

            if (change && ecoule >= intervalle) {
                if (disqueOK) {
                    cout << temps << " SECOURS\n";
                    sauvegardes++;
                    change = false;
                    ecoule = 0;
                } else {
                    cout << temps << " ECHEC\n";
                    echecs++;
                }
            }
        }
        else if (action == "CTRL_S") {
            if (disqueOK) {
                cout << temps << " MANUELLE\n";
                change = false;
                ecoule = 0;
            } else {
                cout << temps << " MANUELLE_ECHEC\n";
                echecs++;
            }
        }
        else if (action == "DISQUE") {
            string etat;
            commande >> etat;
            disqueOK = (etat == "OK");
        }
    }

    string nomSecours;
    if (document == "-") {
        nomSecours = "planche-sans-nom.nkref.auto";
    } else {
        nomSecours = document + ".auto";
    }

    cout << "SAUVEGARDES " << sauvegardes << '\n';
    cout << "ECHECS " << echecs << '\n';
    cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << '\n';
    cout << "SECOURS_NOM " << nomSecours << '\n';

    return 0;
}
