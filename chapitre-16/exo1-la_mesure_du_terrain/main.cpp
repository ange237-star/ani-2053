#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    std::vector<std::string> noms;
    std::vector<std::string> lieux;
    std::vector<long long> lignes;
    std::map<std::string, int> indexDe;
    std::vector<std::string> ordreLieux;
    std::map<std::string, bool> lieuVu;

    for (int i = 0; i < n; ++i) {
        std::string nom, lieu;
        long long l = 0;
        std::cin >> nom >> lieu >> l;
        indexDe[nom] = static_cast<int>(noms.size());
        noms.push_back(nom);
        lieux.push_back(lieu);
        lignes.push_back(l);
        if (!lieuVu[lieu]) {
            lieuVu[lieu] = true;
            ordreLieux.push_back(lieu);
        }
    }

    int m = 0;
    std::cin >> m;
    std::vector<std::vector<int>> adj(noms.size());
    std::vector<bool> inclus(noms.size(), false);
    std::map<std::pair<int, int>, bool> deja;

    for (int i = 0; i < m; ++i) {
        std::string a, b;
        std::cin >> a >> b;
        int ia = indexDe[a];
        int ib = indexDe[b];
        if (!deja[{ia, ib}]) {
            deja[{ia, ib}] = true;
            adj[ia].push_back(ib);
        }
        inclus[ib] = true;
    }

    std::vector<int> pointsEntree;
    for (size_t i = 0; i < noms.size(); ++i) {
        if (!inclus[i]) pointsEntree.push_back(static_cast<int>(i));
    }

    std::vector<long long> avec(noms.size(), 0);
    for (int e : pointsEntree) {
        std::vector<bool> visite(noms.size(), false);
        std::vector<int> pile;
        pile.push_back(e);
        visite[e] = true;
        long long total = 0;
        while (!pile.empty()) {
            int u = pile.back();
            pile.pop_back();
            total += lignes[u];
            for (int v : adj[u]) {
                if (!visite[v]) {
                    visite[v] = true;
                    pile.push_back(v);
                }
            }
        }
        avec[e] = total;
        std::cout << noms[e] << " SEUL " << lignes[e] << " AVEC " << total << "\n";
    }

    long long totalGeneral = 0;
    std::map<std::string, long long> sommeLieu;
    for (size_t i = 0; i < noms.size(); ++i) {
        totalGeneral += lignes[i];
        sommeLieu[lieux[i]] += lignes[i];
    }
    for (const std::string& lieu : ordreLieux) {
        std::cout << "LIEU " << lieu << " " << sommeLieu[lieu] << "\n";
    }

    long long totalEntrees = 0;
    for (int e : pointsEntree) totalEntrees += lignes[e];
    long long cachees = totalGeneral - totalEntrees;

    std::string commencer = "AUCUN";
    long long meilleurAvec = -1;
    long long part = 0;
    for (int e : pointsEntree) {
        if (avec[e] > meilleurAvec) {
            meilleurAvec = avec[e];
            commencer = noms[e];
            if (totalGeneral > 0) {
                part = (100 * avec[e]) / totalGeneral;
            } else {
                part = 0;
            }
        }
    }

    std::cout << "TOTAL " << totalGeneral << "\n";
    std::cout << "ENTREES " << totalEntrees << "\n";
    std::cout << "CACHEES " << cachees << "\n";
    std::cout << "COMMENCER_PAR " << commencer << "\n";
    std::cout << "PART " << part << "\n";

    return 0;
}
