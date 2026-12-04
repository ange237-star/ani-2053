#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Membre {
    string nom;
    string premierLieuEcriture;
    bool declare = false;
    bool ecrit = false;
    bool lu = false;
};

int main() {
    unordered_map<string, Membre> membres;
    unordered_map<string, string> getters;
    unordered_set<string> gettersAppeles;

    vector<string> ordreDeclaration;

    string ligne;
    int ignores = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string lieu;
        string type;
        string nom;
        string deuxiemeNom;

        flux >> lieu >> type;

        if (type.empty()) {
            continue;
        }

        if (type == "COMMENTE") {
            ignores++;
            continue;
        }

        if (type == "DECL") {
            flux >> nom;

            Membre& membre = membres[nom];
            membre.nom = nom;

            if (!membre.declare) {
                membre.declare = true;
                ordreDeclaration.push_back(nom);
            }
        }
        else if (type == "ECRIT") {
            flux >> nom;

            Membre& membre = membres[nom];
            membre.nom = nom;

            if (!membre.ecrit) {
                membre.premierLieuEcriture = lieu;
                membre.ecrit = true;
            }
        }
        else if (type == "LU") {
            flux >> nom;

            Membre& membre = membres[nom];
            membre.nom = nom;
            membre.lu = true;
        }
        else if (type == "GETTER") {
            flux >> nom >> deuxiemeNom;

            getters[nom] = deuxiemeNom;
        }
        else if (type == "APPEL") {
            flux >> nom;

            gettersAppeles.insert(nom);
        }
    }

    int nombreMorts = 0;
    for (const string& nom : ordreDeclaration) {
        const Membre& membre = membres[nom];

        bool estLu = membre.lu;

        for (const auto& getter : getters) {
            if (getter.second == nom &&
                gettersAppeles.count(getter.first) > 0) {
                estLu = true;
                break;
            }
        }

        if (!membre.ecrit) {
            cout << nom << " JAMAIS_ECRIT\n";
        }
        else if (estLu) {
            cout << nom << " VIVANT\n";
        }
        else {
            cout << nom << " MORT "
                 << membre.premierLieuEcriture << "\n";

            nombreMorts++;
        }
    }
    cout << "MORTS " << nombreMorts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}