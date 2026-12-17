#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    long long binaires = 0, textes = 0, sommets = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') { ligne.pop_back(); }
        std::istringstream in(ligne);
        std::string genre;
        if (!(in >> genre)) { continue; }
        if (genre == "FICHIER") {
            std::string nom;
            long long taille = 0, n = 0;
            in >> nom >> taille >> n;
            if (taille >= 84 && taille == 84 + 50 * n) {
                ++binaires;
                sommets += 3 * n;
                std::cout << nom << " BINAIRE " << n << " TRIANGLES " << 3 * n << " SOMMETS\n";
            } else {
                ++textes;
                std::cout << nom << " TEXTE\n";
            }
        } else if (genre == "EXPORT") {
            std::string nom;
            long long t = 0;
            in >> nom >> t;
            std::cout << nom << " TAILLE " << 84 + 50 * t << "\n";
        } else if (genre == "SOURCE") {
            std::vector<std::string> garde, perdu;
            std::string p;
            while (in >> p) {
                if (p == "POSITION" || p == "NORMALE") { garde.push_back(p); }
                else { perdu.push_back(p); }
            }
            std::cout << "GARDE";
            if (garde.empty()) { std::cout << " AUCUNE"; }
            for (const auto& x : garde) { std::cout << " " << x; }
            std::cout << "\nPERDU";
            if (perdu.empty()) { std::cout << " AUCUNE"; }
            for (const auto& x : perdu) { std::cout << " " << x; }
            std::cout << "\n";
        }
    }
    std::cout << "BINAIRES " << binaires << "\n"
              << "TEXTES " << textes << "\n"
              << "SOMMETS " << sommets << "\n";
    return 0;
}