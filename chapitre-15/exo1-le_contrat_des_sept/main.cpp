#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) { n = 0; }
    std::map<std::string, std::string> contrat;
    for (int i = 0; i < n; ++i) {
        std::string f, p, e;
        if (!(std::cin >> f >> p >> e)) { break; }
        contrat[f + " " + p] = e;
    }
    int m = 0;
    if (!(std::cin >> m)) { m = 0; }
    int portees = 0, definitives = 0, revisables = 0, muettes = 0;
    std::vector<std::string> aDoc;
    std::set<std::string> vus;
    for (int i = 0; i < m; ++i) {
        std::string f, p;
        if (!(std::cin >> f >> p)) { break; }
        auto it = contrat.find(f + " " + p);
        std::string verdict;
        if (it == contrat.end()) {
            verdict = "MUET";
            ++muettes;
            if (vus.insert(f).second) { aDoc.push_back(f); }
        } else if (it->second == "LU") {
            verdict = "PORTE";
            ++portees;
        } else if (it->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        } else {
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }
        std::cout << f << " " << p << " " << verdict << "\n";
    }
    std::cout << "PORTEES " << portees << "\n"
              << "DEFINITIVES " << definitives << "\n"
              << "REVISABLES " << revisables << "\n"
              << "MUETTES " << muettes << "\n"
              << "A_DOCUMENTER";
    if (aDoc.empty()) { std::cout << " AUCUN"; }
    for (const auto& f : aDoc) { std::cout << " " << f; }
    std::cout << "\n";
    return 0;
}