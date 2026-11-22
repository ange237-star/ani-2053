#include <iostream>
#include <string>
#include <vector>
using namespace std;

// vrai si la liste contient la cle
bool contient(const vector<string> &liste, const string &cle) {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i] == cle) {
            return true;
        }
    }
    return false;
}

// lit une liste annoncee par un mot et un nombre : "AVANT 4" puis 4 cles
vector<string> lireListe() {
    string mot;
    int n;
    cin >> mot >> n;
    vector<string> liste;
    for (int i = 0; i < n; i++) {
        string cle;
        cin >> cle;
        liste.push_back(cle);
    }
    return liste;
}

int main() {
    vector<string> avant = lireListe();
    vector<string> corrige = lireListe();
    vector<string> apres = lireListe();

    int vraies = 0;
    int fausses = 0;
    int oubliees = 0;

    for (size_t i = 0; i < avant.size(); i++) {
        string categorie;
        if (contient(corrige, avant[i])) {
            // l'outil a change : la premiere regle passe avant les autres
            categorie = "DEVENUE_FAUSSE";
            fausses = fausses + 1;
        } else if (contient(apres, avant[i])) {
            categorie = "ENCORE_VRAIE";
            vraies = vraies + 1;
        } else {
            // le manque existe toujours, mais on ne le voit plus
            categorie = "OUBLIEE";
            oubliees = oubliees + 1;
        }
        cout << (i + 1) << " " << avant[i] << " " << categorie << "\n";
    }

    // les nouvelles : les cles de APRES qui n'etaient pas dans AVANT
    int nouvelles = 0;
    for (size_t i = 0; i < apres.size(); i++) {
        if (!contient(avant, apres[i])) {
            nouvelles = nouvelles + 1;
        }
    }

    int part = 0;
    if (vraies + oubliees > 0) {
        part = 100 * oubliees / (vraies + oubliees);
    }

    cout << "VRAIES " << vraies << "\n";
    cout << "FAUSSES " << fausses << "\n";
    cout << "OUBLIEES " << oubliees << "\n";
    cout << "NOUVELLES " << nouvelles << "\n";
    cout << "PART_OUBLIEE " << part << "\n";
    return 0;
}
