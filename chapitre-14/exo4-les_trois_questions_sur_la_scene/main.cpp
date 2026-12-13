#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> membres, promesses;
    std::set<std::string> membresVus, promesVues, appelants, apps;
    bool moteur = false;
    long long corps = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        std::istringstream in(ligne);
        std::string genre;
        if (!(in >> genre)) continue;

        if (genre == "MEMBRE") {
            std::string nom;
            in >> nom;
            if (membresVus.insert(nom).second) membres.push_back(nom);
        } else if (genre == "METHODE") {
            std::string nom, acces;
            in >> nom >> acces;
            if (acces == "PUBLIQUE" && promesVues.insert(nom).second)
                promesses.push_back(nom);
        } else if (genre == "CORPS") {
            std::string nom;
            long long n = 0;
            in >> nom >> n;
            corps += n;
        } else if (genre == "APPEL") {
            std::string chemin;
            in >> chemin;
            appelants.insert(chemin);
            if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) {
                moteur = true;
            } else if (chemin.rfind("Applications/", 0) == 0) {
                std::string reste = chemin.substr(13);
                apps.insert(reste.substr(0, reste.find('/')));
            }
        }
    }

    std::string verdictAppel;
    if (appelants.empty()) verdictAppel = "PERSONNE";
    else if (moteur) verdictAppel = "MOTEUR";
    else if (apps.size() == 1) verdictAppel = "UNE_APPLICATION " + *apps.begin();
    else verdictAppel = "APPLICATIONS " + std::to_string(apps.size());

    std::cout << "POSSEDE " << membres.size();
    for (const auto& m : membres) std::cout << " " << m;
    std::cout << "\n";

    std::cout << "APPELE_PAR " << verdictAppel << "\n";
    std::cout << "APPELANTS " << appelants.size() << "\n";

    std::cout << "PROMET " << promesses.size();
    for (const auto& p : promesses) std::cout << " " << p;
    std::cout << "\n";

    std::cout << "CORPS_EVITES " << corps << "\n";
    std::cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";
    return 0;
}