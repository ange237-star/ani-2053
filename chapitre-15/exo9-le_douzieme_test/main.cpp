#include <deque>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long profondeur = 1, cur = 0;
    if (!(std::cin >> profondeur >> cur)) { return 0; }
    std::deque<long long> passe;
    std::vector<long long> futur;
    long long dernier = 0;
    long long empiles = 0, fusionnes = 0, oublies = 0;
    std::string ordre;
    while (std::cin >> ordre) {
        if (ordre == "AVANT") {
            long long g = 0;
            std::cin >> g;
            if (g != 0 && g == dernier && !passe.empty()) {
                ++fusionnes;
            } else {
                dernier = g;
                passe.push_back(cur);
                ++empiles;
                futur.clear();
                while (static_cast<long long>(passe.size()) > profondeur) {
                    passe.pop_front();
                    ++oublies;
                }
            }
        } else if (ordre == "POSER") {
            std::cin >> cur;
        } else if (ordre == "FIN") {
            dernier = 0;
        } else if (ordre == "ANNULER") {
            if (passe.empty()) {
                std::cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(cur);
                cur = passe.back();
                passe.pop_back();
                dernier = 0;
                std::cout << "ANNULER " << cur << "\n";
            }
        } else if (ordre == "REFAIRE") {
            if (futur.empty()) {
                std::cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(cur);
                cur = futur.back();
                futur.pop_back();
                dernier = 0;
                std::cout << "REFAIRE " << cur << "\n";
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernier = 0;
        }
    }
    std::cout << "VALEUR " << cur << "\n"
              << "PASSES " << passe.size() << "\n"
              << "FUTURS " << futur.size() << "\n"
              << "EMPILES " << empiles << "\n"
              << "FUSIONNES " << fusionnes << "\n"
              << "OUBLIES " << oublies << "\n";
    return 0;
}