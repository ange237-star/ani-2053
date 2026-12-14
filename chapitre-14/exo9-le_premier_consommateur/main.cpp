#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::set<std::string> offres;
    std::vector<std::string> ordre;
    std::map<std::string, int> calculs;
    int appels = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') { ligne.pop_back(); }
        std::istringstream in(ligne);
        std::string a, b, c;
        if (!(in >> a)) { continue; }

        if (a == "OFFRE") {
            in >> b;
            offres.insert(b);
        } else {
            in >> b >> c;
            if (b == "CALCULE") {
                if (calculs.find(c) == calculs.end()) { ordre.push_back(c); }
                ++calculs[c];
            } else if (b == "APPELLE") {
                ++appels;
            }
        }
    }

    int manques = 0, doublons = 0, meilleur = 0;
    std::string premier = "AUCUN";

    for (const auto& nom : ordre) {
        int k = calculs[nom];
        if (offres.count(nom) > 0) {
            std::cout << nom << " DOUBLON " << k << "\n";
            ++doublons;
        } else {
            std::cout << nom << " MANQUE " << k << "\n";
            ++manques;
            if (k > meilleur) {
                meilleur = k;
                premier = nom;
            }
        }
    }

    std::cout << "APPELS " << appels << "\n"
              << "MANQUES " << manques << "\n"
              << "DOUBLONS " << doublons << "\n"
              << "PREMIER_MANQUE " << premier << "\n";
    return 0;
}