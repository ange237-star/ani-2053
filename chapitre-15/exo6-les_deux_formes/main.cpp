#include <iostream>
#include <set>
#include <string>

int main() {
    long long cur = 0, taille = 0;
    if (!(std::cin >> cur >> taille)) { cur = 0; taille = 0; }
    int m = 0;
    if (!(std::cin >> m)) { m = 0; }
    long long totalInv = 0, totalSnap = 0;
    int plusCheres = 0;
    std::set<std::string> genres;
    for (int i = 0; i < m; ++i) {
        std::string op;
        if (!(std::cin >> op)) { break; }
        long long k = 0;
        if (op != "REORDONNER") { std::cin >> k; }
        long long inv = 0;
        if (op == "DEPLACER") { inv = 8 + 4 * k; }
        else if (op == "TOURNER") { inv = 4 + 4 * k; }
        else if (op == "REORDONNER") { inv = 8; }
        else if (op == "SUPPRIMER") { inv = k * (taille + 4); }
        else if (op == "RANGER") { inv = 12 * k; }
        else if (op == "AJOUTER") { inv = 4 * k; }
        long long snap = cur * taille;
        bool inverse = inv < snap;
        if (!inverse) { ++plusCheres; }
        genres.insert(op);
        totalInv += inv;
        totalSnap += snap;
        std::cout << op << " INVERSE " << inv << " INSTANTANE " << snap
                  << " RETENU " << (inverse ? "INVERSE" : "INSTANTANE") << "\n";
        if (op == "SUPPRIMER") { cur -= k; }
        else if (op == "AJOUTER") { cur += k; }
    }
    std::cout << "TOTAL_INVERSE " << totalInv << "\n"
              << "TOTAL_INSTANTANE " << totalSnap << "\n"
              << "INVERSES_A_ECRIRE " << genres.size() << "\n"
              << "PLUS_CHERES " << plusCheres << "\n"
              << "ELEMENTS " << cur << "\n";
    return 0;
}