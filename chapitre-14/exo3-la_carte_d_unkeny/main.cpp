#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> dossiers; // std::map trie par ordre ASCII
    int racine = 0, fichiers = 0;
    std::string chemin;

    while (std::getline(std::cin, chemin)) {
        if (!chemin.empty() && chemin.back() == '\r') chemin.pop_back();
        if (chemin.empty()) continue;

        ++fichiers;
        std::size_t pos = chemin.find('/');
        if (pos == std::string::npos) ++racine;
        else ++dossiers[chemin.substr(0, pos)];
    }

    for (const auto& d : dossiers)
        std::cout << d.first << " " << d.second << "\n";

    // Débordement : le plus gros dossier
    std::string deborde = "AUCUN";
    if (dossiers.size() >= 2) {
        std::string maxNom;
        int maxN = 0;
        bool egalite = false;
        for (const auto& d : dossiers) {
            if (d.second > maxN) {
                maxN = d.second;
                maxNom = d.first;
                egalite = false;
            } else if (d.second == maxN) {
                egalite = true;
            }
        }
        bool ok = !egalite && maxN >= 6;
        for (const auto& d : dossiers)
            if (d.first != maxNom && maxN < 3 * d.second) ok = false;
        if (ok) deborde = maxNom;
    }

    std::cout << "RACINE " << racine << "\n"
              << "DOSSIERS " << dossiers.size() << "\n"
              << "FICHIERS " << fichiers << "\n"
              << "DEBORDE " << deborde << "\n";
    return 0;
}