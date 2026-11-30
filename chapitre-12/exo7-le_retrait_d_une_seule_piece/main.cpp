#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Modification {
    string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
};

int main() {
    vector<Modification> modifications;
    Modification actuelle;
    bool modificationOuverte = false;
    bool fichierExistant = false;
    bool blocOuvert = false;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream lecture(ligne);
        string premierMot;
        lecture >> premierMot;

        if (premierMot == "PATCH") {
            if (modificationOuverte) {
                modifications.push_back(actuelle);
            }

            actuelle = Modification();
            lecture >> actuelle.nom;
            modificationOuverte = true;
            fichierExistant = false;
            blocOuvert = false;
        }
        else if (premierMot == "FICHIER") {
            string nomFichier;
            string typeFichier;
            lecture >> nomFichier >> typeFichier;

            fichierExistant = (typeFichier == "EXISTANT");
            blocOuvert = false;
        }
        else if (modificationOuverte) {
            size_t position = ligne.find_first_not_of(" \t");
            if (position == string::npos) {
                continue;
            }

            char signe = ligne[position];

            if (signe == '+' || signe == '-') {
                actuelle.lignes++;

                if (fichierExistant) {
                    if (!blocOuvert) {
                        actuelle.contacts++;
                        blocOuvert = true;
                    }

                    if (signe == '-') {
                        actuelle.touchees++;
                    }
                }
            }
            else if (signe == '=') {
                blocOuvert = false;
            }
        }
    }

    if (modificationOuverte) {
        modifications.push_back(actuelle);
    }

    if (modifications.empty()) {
        cout << "AUCUN\n";
        return 0;
    }

    int indicePlusSur = 0;
    int indicePlusCourt = 0;

    for (size_t i = 0; i < modifications.size(); i++) {
        const Modification& m = modifications[i];
        int risque = m.contacts + m.touchees;

        string verdict = (m.touchees == 0) ? "AJOUT" : "MODIFICATION";

        cout << m.nom
             << " LIGNES " << m.lignes
             << " CONTACTS " << m.contacts
             << " TOUCHEES " << m.touchees
             << " RISQUE " << risque
             << " VERDICT " << verdict << '\n';

        const Modification& meilleurSur = modifications[indicePlusSur];
        const Modification& meilleurCourt = modifications[indicePlusCourt];

        if (risque < meilleurSur.contacts + meilleurSur.touchees) {
            indicePlusSur = static_cast<int>(i);
        }

        if (m.lignes < meilleurCourt.lignes) {
            indicePlusCourt = static_cast<int>(i);
        }
    }

    cout << "LE_PLUS_SUR "
         << modifications[indicePlusSur].nom << '\n';
    cout << "LE_PLUS_COURT "
         << modifications[indicePlusCourt].nom << '\n';

    return 0;
}
