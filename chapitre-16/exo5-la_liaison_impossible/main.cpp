#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

struct Lien {
    std::string a;
    std::string sortie;
    std::string b;
    std::string entree;
    bool fautif;
};

static bool cheminExiste(const std::map<std::pair<std::string, std::string>, Lien>& liens,
                         const std::string& depart, const std::string& arrivee) {
    std::map<std::string, std::vector<std::string>> adj;
    for (const auto& kv : liens) {
        adj[kv.second.a].push_back(kv.second.b);
    }
    std::set<std::string> visite;
    std::vector<std::string> pile;
    pile.push_back(depart);
    visite.insert(depart);
    while (!pile.empty()) {
        std::string u = pile.back();
        pile.pop_back();
        if (u == arrivee) return true;
        auto it = adj.find(u);
        if (it != adj.end()) {
            for (const std::string& v : it->second) {
                if (!visite.count(v)) {
                    visite.insert(v);
                    pile.push_back(v);
                }
            }
        }
    }
    return false;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string politique;
    if (!(std::cin >> politique)) return 0;

    std::set<std::string> noeuds;
    std::vector<std::string> ordreNoeuds;
    std::map<std::string, std::map<std::string, std::string>> entrees, sorties;
    std::set<std::pair<std::string, std::string>> conversions;
    std::map<std::pair<std::string, std::string>, Lien> liens;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "NOEUD") {
            std::string nom;
            std::cin >> nom;
            if (!noeuds.count(nom)) {
                noeuds.insert(nom);
                ordreNoeuds.push_back(nom);
            }
        } else if (cmd == "ENTREE") {
            std::string noeud, prise, type;
            std::cin >> noeud >> prise >> type;
            entrees[noeud][prise] = type;
        } else if (cmd == "SORTIE") {
            std::string noeud, prise, type;
            std::cin >> noeud >> prise >> type;
            sorties[noeud][prise] = type;
        } else if (cmd == "CONVERSION") {
            std::string de, vers;
            std::cin >> de >> vers;
            conversions.insert({de, vers});
        } else if (cmd == "LIER") {
            std::string a, sortie, b, entree;
            std::cin >> a >> sortie >> b >> entree;
            std::string resultat;

            if (!noeuds.count(a) || !noeuds.count(b)) {
                resultat = "REFUSE NOEUD_INCONNU";
            } else if (a == b) {
                resultat = "REFUSE MEME_NOEUD";
            } else {
                bool estSortieA = sorties[a].count(sortie) > 0;
                bool estEntreeB = entrees[b].count(entree) > 0;
                if (!estSortieA || !estEntreeB) {
                    bool inverse = (entrees[a].count(sortie) > 0) || (sorties[b].count(entree) > 0);
                    if (inverse) resultat = "REFUSE SENS";
                    else resultat = "REFUSE PRISE_INCONNUE";
                } else {
                    std::string typeS = sorties[a][sortie];
                    std::string typeE = entrees[b][entree];
                    bool compatible = (typeS == typeE) || conversions.count({typeS, typeE}) > 0;
                    if (!compatible && politique == "EMPECHER") {
                        resultat = "REFUSE TYPE";
                    } else if (cheminExiste(liens, b, a)) {
                        resultat = "REFUSE BOUCLE";
                    } else {
                        bool remplace = liens.count({b, entree}) > 0;
                        Lien l{a, sortie, b, entree, !compatible};
                        liens[{b, entree}] = l;
                        std::string base = (!compatible && politique == "SIGNALER") ? "ROUGE" : "ACCEPTE";
                        if (remplace) base += " REMPLACE";
                        resultat = base;
                    }
                }
            }
            std::cout << "LIER " << a << " " << sortie << " " << b << " " << entree << " " << resultat << "\n";
        }
    }

    long long nbLiens = static_cast<long long>(liens.size());
    long long nbFautifs = 0;
    for (const auto& kv : liens) {
        if (kv.second.fautif) ++nbFautifs;
    }
    long long nbSignales = (politique == "SIGNALER") ? nbFautifs : 0;

    std::map<std::string, std::set<std::string>> sources;
    for (const auto& kv : liens) {
        sources[kv.second.b].insert(kv.second.a);
    }

    std::vector<std::string> ordre;
    std::set<std::string> ecrits;
    while (ordre.size() < ordreNoeuds.size()) {
        bool progres = false;
        for (const std::string& n : ordreNoeuds) {
            if (ecrits.count(n)) continue;
            bool ok = true;
            for (const std::string& s : sources[n]) {
                if (!ecrits.count(s)) { ok = false; break; }
            }
            if (ok) {
                ecrits.insert(n);
                ordre.push_back(n);
                progres = true;
            }
        }
        if (!progres) break;
    }

    std::cout << "LIENS " << nbLiens << "\n";
    std::cout << "FAUTIFS " << nbFautifs << "\n";
    std::cout << "SIGNALES " << nbSignales << "\n";
    std::cout << "ORDRE";
    if (ordre.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& n : ordre) std::cout << " " << n;
    }
    std::cout << "\n";
    std::cout << "EXECUTION " << (nbFautifs > 0 ? "ECHEC" : "OK") << "\n";

    return 0;
}
