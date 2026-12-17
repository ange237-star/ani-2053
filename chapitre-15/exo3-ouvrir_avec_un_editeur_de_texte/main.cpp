#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    long long v = 0, vt = 0, vn = 0, faces = 0, triangles = 0;
    bool uvUtilisees = false;
    std::vector<std::string> objets;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') { ligne.pop_back(); }
        std::istringstream in(ligne);
        std::string mot;
        if (!(in >> mot)) { continue; }
        if (mot == "v") { ++v; }
        else if (mot == "vt") { ++vt; }
        else if (mot == "vn") { ++vn; }
        else if (mot == "o") {
            std::string nom;
            in >> nom;
            objets.push_back(nom);
        } else if (mot == "f") {
            ++faces;
            long long k = 0;
            std::string coin;
            while (in >> coin) {
                ++k;
                std::size_t p1 = coin.find('/');
                if (p1 != std::string::npos) {
                    std::size_t p2 = coin.find('/', p1 + 1);
                    std::string b = (p2 == std::string::npos) ? coin.substr(p1 + 1) : coin.substr(p1 + 1, p2 - p1 - 1);
                    if (!b.empty()) { uvUtilisees = true; }
                }
            }
            if (k >= 3) { triangles += k - 2; }
        }
    }
    std::cout << "SOMMETS " << v << "\n"
              << "UV " << vt << "\n"
              << "NORMALES " << vn << "\n"
              << "FACES " << faces << "\n"
              << "TRIANGLES " << triangles << "\n"
              << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << "\n"
              << "OBJETS " << objets.size();
    for (const auto& nom : objets) { std::cout << " " << nom; }
    std::cout << "\n";
    return 0;
}