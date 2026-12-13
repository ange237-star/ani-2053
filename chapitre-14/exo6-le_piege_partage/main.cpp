#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Correction {
    std::string endroit;
    long long appelants;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    std::vector<std::string> ordre;                       // étiquettes, 1re apparition
    std::map<std::string, std::set<std::string>> apps;    // étiquette -> applications
    std::map<std::string, int> nbCommentaires;            // étiquette -> lignes

    for (int i = 0; i < n; ++i) {
        std::string app, lieu, etiquette;
        if (!(std::cin >> app >> lieu >> etiquette)) break;
        if (nbCommentaires.find(etiquette) == nbCommentaires.end())
            ordre.push_back(etiquette);
        ++nbCommentaires[etiquette];
        apps[etiquette].insert(app);
    }

    int m = 0;
    if (!(std::cin >> m)) m = 0;

    std::map<std::string, std::vector<Correction>> corrections;
    for (int i = 0; i < m; ++i) {
        std::string etiquette, endroit;
        long long appelants = 0;
        if (!(std::cin >> etiquette >> endroit >> appelants)) break;
        corrections[etiquette].push_back({endroit, appelants});
    }

    int bibliotheque = 0, locaux = 0;
    long long evites = 0, casseTotal = 0;

    for (const auto& etiquette : ordre) {
        int k = static_cast<int>(apps[etiquette].size());
        if (k < 2) {
            std::cout << etiquette << " LOCAL " << k << "\n";
            ++locaux;
            continue;
        }
        ++bibliotheque;
        evites += nbCommentaires[etiquette];

        const auto it = corrections.find(etiquette);
        if (it == corrections.end() || it->second.empty()) {
            std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER AUCUN\n";
            continue;
        }
        const Correction* meilleure = &it->second[0];
        for (const auto& c : it->second)
            if (c.appelants < meilleure->appelants) meilleure = &c; // strict : garde la 1re à égalité
        casseTotal += meilleure->appelants;
        std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER "
                  << meilleure->endroit << " CASSE " << meilleure->appelants << "\n";
    }

    std::cout << "BIBLIOTHEQUE " << bibliotheque << "\n"
              << "LOCAUX " << locaux << "\n"
              << "COMMENTAIRES_EVITES " << evites << "\n"
              << "CASSE_TOTAL " << casseTotal << "\n";
    return 0;
}#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Correction {
    std::string endroit;
    long long appelants;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    std::vector<std::string> ordre;                       // étiquettes, 1re apparition
    std::map<std::string, std::set<std::string>> apps;    // étiquette -> applications
    std::map<std::string, int> nbCommentaires;            // étiquette -> lignes

    for (int i = 0; i < n; ++i) {
        std::string app, lieu, etiquette;
        if (!(std::cin >> app >> lieu >> etiquette)) break;
        if (nbCommentaires.find(etiquette) == nbCommentaires.end())
            ordre.push_back(etiquette);
        ++nbCommentaires[etiquette];
        apps[etiquette].insert(app);
    }

    int m = 0;
    if (!(std::cin >> m)) m = 0;

    std::map<std::string, std::vector<Correction>> corrections;
    for (int i = 0; i < m; ++i) {
        std::string etiquette, endroit;
        long long appelants = 0;
        if (!(std::cin >> etiquette >> endroit >> appelants)) break;
        corrections[etiquette].push_back({endroit, appelants});
    }

    int bibliotheque = 0, locaux = 0;
    long long evites = 0, casseTotal = 0;

    for (const auto& etiquette : ordre) {
        int k = static_cast<int>(apps[etiquette].size());
        if (k < 2) {
            std::cout << etiquette << " LOCAL " << k << "\n";
            ++locaux;
            continue;
        }
        ++bibliotheque;
        evites += nbCommentaires[etiquette];

        const auto it = corrections.find(etiquette);
        if (it == corrections.end() || it->second.empty()) {
            std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER AUCUN\n";
            continue;
        }
        const Correction* meilleure = &it->second[0];
        for (const auto& c : it->second)
            if (c.appelants < meilleure->appelants) meilleure = &c; // strict : garde la 1re à égalité
        casseTotal += meilleure->appelants;
        std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER "
                  << meilleure->endroit << " CASSE " << meilleure->appelants << "\n";
    }

    std::cout << "BIBLIOTHEQUE " << bibliotheque << "\n"
              << "LOCAUX " << locaux << "\n"
              << "COMMENTAIRES_EVITES " << evites << "\n"
              << "CASSE_TOTAL " << casseTotal << "\n";
    return 0;
}