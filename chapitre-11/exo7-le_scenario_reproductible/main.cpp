#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

// une action ou une capture qui peut avoir lieu
struct Evenement {
    long long tour;      // le tour de la boucle ou elle a lieu
    int classe;          // 0 : action, 1 : capture (les captures passent apres)
    int rang;            // ordre des actions dans un tour : PAN, ZOOM, DROP, CLICK, MOVE, PACK, GRID
    int ordre;           // ordre d'ecriture, pour garder l'ordre des DROP et des CLICK
    string texte;        // ce qu'on affiche apres "TOUR t "
};

// coupe un texte a chaque separateur (les champs vides sont gardes)
vector<string> couper(const string &s, char separateur) {
    vector<string> morceaux;
    string courant = "";
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == separateur) {
            morceaux.push_back(courant);
            courant = "";
        } else {
            courant = courant + s[i];
        }
    }
    morceaux.push_back(courant);
    return morceaux;
}

// lit un entier ; faux si le texte n'est pas un entier
bool lireEntier(const string &s, long long &valeur) {
    if (s.empty()) {
        return false;
    }
    char *fin;
    valeur = strtoll(s.c_str(), &fin, 10);
    return *fin == '\0';
}

bool plusPetit(const Evenement &a, const Evenement &b) {
    if (a.tour != b.tour) return a.tour < b.tour;
    if (a.classe != b.classe) return a.classe < b.classe;
    if (a.rang != b.rang) return a.rang < b.rang;
    return a.ordre < b.ordre;
}

// ce qui est garde : (n, texte, rang), en attendant de savoir ce qui a lieu
struct Garde {
    long long n;
    string texte;
    int rang;
    bool capture;
};

int main() {
    vector<Garde> gardes;
    long long sortie = 0;      // 0 : pas de sortie
    int ignores = 0;
    int nbShot = 0, nbClick = 0, nbDrop = 0;   // au plus 8 de chaque

    string ligne;
    while (getline(cin, ligne)) {
        // on enleve un eventuel retour chariot
        while (!ligne.empty() && (ligne[ligne.size() - 1] == '\r' || ligne[ligne.size() - 1] == '\n')) {
            ligne.erase(ligne.size() - 1);
        }
        if (ligne.empty()) {
            continue;
        }
        size_t egal = ligne.find('=');
        if (egal == string::npos) {
            ignores = ignores + 1;
            continue;
        }
        string nom = ligne.substr(0, egal);
        string valeur = ligne.substr(egal + 1);

        if (nom == "NK_AGENT_EXIT") {
            long long n;
            if (lireEntier(valeur, n)) {
                sortie = n;
            } else {
                ignores = ignores + 1;
            }

        } else if (nom == "NK_AGENT_PAN" || nom == "NK_AGENT_MOVE" || nom == "NK_AGENT_ZOOM" ||
                   nom == "NK_AGENT_GRID" || nom == "NK_AGENT_PACK") {
            vector<string> champs = couper(valeur, ':');
            size_t besoin = 3;
            int rang = 0;
            if (nom == "NK_AGENT_PAN") { besoin = 3; rang = 0; }
            if (nom == "NK_AGENT_ZOOM") { besoin = 4; rang = 1; }
            if (nom == "NK_AGENT_MOVE") { besoin = 3; rang = 4; }
            if (nom == "NK_AGENT_PACK") { besoin = 1; rang = 5; }
            if (nom == "NK_AGENT_GRID") { besoin = 2; rang = 6; }
            long long n;
            if (champs.size() < besoin || !lireEntier(champs[0], n)) {
                ignores = ignores + 1;
                continue;
            }
            string texte;
            if (nom == "NK_AGENT_PAN") texte = "PAN " + champs[1] + " " + champs[2];
            if (nom == "NK_AGENT_ZOOM") texte = "ZOOM " + champs[1] + " " + champs[2] + " " + champs[3];
            if (nom == "NK_AGENT_MOVE") texte = "MOVE " + champs[1] + " " + champs[2];
            if (nom == "NK_AGENT_PACK") texte = "RANGE";
            if (nom == "NK_AGENT_GRID") texte = "GRILLE " + champs[1];
            Garde g;
            g.n = n; g.texte = texte; g.rang = rang; g.capture = false;
            gardes.push_back(g);

        } else if (nom == "NK_AGENT_DROP") {
            vector<string> elements = couper(valeur, ';');
            for (size_t e = 0; e < elements.size(); e++) {
                const string &el = elements[e];
                // le chemin est tout ce qui suit le troisieme deux-points
                size_t p1 = el.find(':');
                size_t p2 = (p1 == string::npos) ? string::npos : el.find(':', p1 + 1);
                size_t p3 = (p2 == string::npos) ? string::npos : el.find(':', p2 + 1);
                long long n;
                if (p3 == string::npos || !lireEntier(el.substr(0, p1), n)) {
                    ignores = ignores + 1;
                    continue;
                }
                if (nbDrop >= 8) {
                    ignores = ignores + 1;
                    continue;
                }
                nbDrop = nbDrop + 1;
                string px = el.substr(p1 + 1, p2 - p1 - 1);
                string py = el.substr(p2 + 1, p3 - p2 - 1);
                string chemin = el.substr(p3 + 1);
                Garde g;
                g.n = n; g.texte = "DEPOT " + chemin + " " + px + " " + py; g.rang = 2; g.capture = false;
                gardes.push_back(g);
            }

        } else if (nom == "NK_AGENT_CLICK") {
            vector<string> elements = couper(valeur, ';');
            for (size_t e = 0; e < elements.size(); e++) {
                vector<string> champs = couper(elements[e], ':');
                long long n;
                if (champs.size() < 3 || !lireEntier(champs[0], n)) {
                    ignores = ignores + 1;
                    continue;
                }
                if (nbClick >= 8) {
                    ignores = ignores + 1;
                    continue;
                }
                nbClick = nbClick + 1;
                Garde g;
                g.n = n; g.texte = "CLIC " + champs[1] + " " + champs[2]; g.rang = 3; g.capture = false;
                gardes.push_back(g);
            }

        } else if (nom == "NK_AGENT_SHOT") {
            vector<string> elements = couper(valeur, ',');
            for (size_t e = 0; e < elements.size(); e++) {
                long long n;
                if (!lireEntier(elements[e], n)) {
                    ignores = ignores + 1;
                    continue;
                }
                if (nbShot >= 8) {
                    ignores = ignores + 1;
                    continue;
                }
                nbShot = nbShot + 1;
                Garde g;
                g.n = n; g.texte = "CAPTURE"; g.rang = 0; g.capture = true;
                gardes.push_back(g);
            }

        } else {
            // un nom inconnu : la ligne est ignoree
            ignores = ignores + 1;
        }
    }

    // ce qui a lieu : une action au tour n (n > 0, avant la sortie),
    // une capture au tour n - 1 (n > 0, jusqu'a la sortie comprise)
    vector<Evenement> evenements;
    for (size_t i = 0; i < gardes.size(); i++) {
        const Garde &g = gardes[i];
        Evenement ev;
        ev.rang = g.rang;
        ev.ordre = (int)i;
        ev.texte = g.texte;
        if (!g.capture) {
            if (g.n > 0 && (sortie <= 0 || g.n < sortie)) {
                ev.tour = g.n;
                ev.classe = 0;
                evenements.push_back(ev);
            }
        } else {
            if (g.n > 0 && (sortie <= 0 || g.n <= sortie)) {
                ev.tour = g.n - 1;
                ev.classe = 1;
                evenements.push_back(ev);
            }
        }
    }
    sort(evenements.begin(), evenements.end(), plusPetit);

    for (size_t i = 0; i < evenements.size(); i++) {
        cout << "TOUR " << evenements[i].tour << " " << evenements[i].texte << "\n";
    }

    if (sortie > 0) {
        cout << "ARRET " << (sortie - 1) << "\n";
    } else {
        cout << "SANS_ARRET\n";
    }
    cout << "JAMAIS " << (gardes.size() - evenements.size()) << "\n";
    cout << "IGNORES " << ignores << "\n";
    return 0;
}
