#include <iostream>
#include <string>
#include <vector>
using namespace std;

// un contournement observe pendant la seance
struct Contournement {
    string nom;
    int fois;          // nombre d'observations
    int premier;       // l'instant le plus tot, en secondes
    int rang;          // sa place la premiere fois qu'on le lit dans l'entree
    bool dit;          // la personne l'a-t-elle cite ?
};

// "mm:ss" devient un nombre de secondes
int enSecondes(const string &texte) {
    int minutes = stoi(texte.substr(0, 2));
    int secondes = stoi(texte.substr(3, 2));
    return minutes * 60 + secondes;
}

// vrai si a doit passer avant b : plus de fois, puis le plus tot, puis le premier lu
bool avant(const Contournement &a, const Contournement &b) {
    if (a.fois != b.fois) return a.fois > b.fois;
    if (a.premier != b.premier) return a.premier < b.premier;
    return a.rang < b.rang;
}

int main() {
    string mot;
    int n;
    cin >> mot >> n;

    vector<Contournement> liste;
    int horsSeance = 0;
    int ordre = 0;   // compte les observations lues pour donner un rang

    for (int i = 0; i < n; i++) {
        string heure, nom;
        cin >> heure >> nom;
        int secondes = enSecondes(heure);
        ordre = ordre + 1;

        // apres 20:00, l'observation ne compte nulle part, sauf dans HORS_SEANCE
        if (secondes > 20 * 60) {
            horsSeance = horsSeance + 1;
            continue;
        }

        // on cherche si ce contournement est deja dans la liste
        int place = -1;
        for (size_t j = 0; j < liste.size(); j++) {
            if (liste[j].nom == nom) {
                place = j;
            }
        }
        if (place == -1) {
            Contournement c;
            c.nom = nom;
            c.fois = 1;
            c.premier = secondes;
            c.rang = ordre;
            c.dit = false;
            liste.push_back(c);
        } else {
            liste[place].fois = liste[place].fois + 1;
            if (secondes < liste[place].premier) {
                liste[place].premier = secondes;
            }
        }
    }

    int m;
    cin >> mot >> m;
    vector<string> cites;
    for (int i = 0; i < m; i++) {
        string nom;
        cin >> nom;
        cites.push_back(nom);
        // marque le contournement comme dit, s'il a ete observe
        for (size_t j = 0; j < liste.size(); j++) {
            if (liste[j].nom == nom) {
                liste[j].dit = true;
            }
        }
    }

    // tri : on echange les voisins tant que l'ordre n'est pas bon
    for (size_t i = 0; i < liste.size(); i++) {
        for (size_t j = 0; j + 1 < liste.size() - i; j++) {
            if (avant(liste[j + 1], liste[j])) {
                Contournement temp = liste[j];
                liste[j] = liste[j + 1];
                liste[j + 1] = temp;
            }
        }
    }

    int nonDits = 0;
    int sommeNonDite = 0;
    int sommeTotale = 0;
    for (size_t i = 0; i < liste.size(); i++) {
        string etat = "NON_DIT";
        if (liste[i].dit) {
            etat = "DIT";
        } else {
            nonDits = nonDits + 1;
            sommeNonDite = sommeNonDite + liste[i].fois;
        }
        sommeTotale = sommeTotale + liste[i].fois;
        cout << liste[i].nom << " " << liste[i].fois << " " << etat << "\n";
    }

    int part = 0;
    if (sommeTotale > 0) {
        part = 100 * sommeNonDite / sommeTotale;
    }

    cout << "NON_DITS " << nonDits << "\n";
    cout << "PART_NON_DITE " << part << "\n";

    // les noms cites mais jamais observes pendant la seance, dans l'ordre des citations
    cout << "DIT_SANS_VU";
    int nbSansVu = 0;
    for (size_t i = 0; i < cites.size(); i++) {
        bool vu = false;
        for (size_t j = 0; j < liste.size(); j++) {
            if (liste[j].nom == cites[i]) {
                vu = true;
            }
        }
        if (!vu) {
            cout << " " << cites[i];
            nbSansVu = nbSansVu + 1;
        }
    }
    if (nbSansVu == 0) {
        cout << " AUCUN";
    }
    cout << "\n";
    cout << "HORS_SEANCE " << horsSeance << "\n";
    return 0;
}
