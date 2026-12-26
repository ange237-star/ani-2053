#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>

struct Besoin {
    std::string nom;
    std::string moment;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Besoin> besoins;
    std::set<std::string> dossier;
    std::set<std::string> livres;
    std::vector<std::string> actions;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        if (ligne.find_first_not_of(" \t") == std::string::npos) continue;
        std::istringstream iss(ligne);
        std::string cmd;
        iss >> cmd;
        if (cmd == "BESOIN") {
            std::string nom, moment;
            iss >> nom >> moment;
            besoins.push_back({nom, moment});
        } else if (cmd == "LIVRE") {
            std::string nom;
            iss >> nom;
            dossier.insert(nom);
            livres.insert(nom);
        } else if (cmd == "SEANCE") {
            std::string a;
            while (iss >> a) actions.push_back(a);
        }
    }

    std::vector<std::string> essais;
    long long essaisCount = 0, ajoutes = 0;

    while (true) {
        ++essaisCount;
        std::vector<std::string> moments;
        moments.push_back("LANCEMENT");
        for (const std::string& a : actions) moments.push_back(a);

        std::string manqueNom, manqueMoment;
        bool trouve = false;
        for (const std::string& m : moments) {
            for (const Besoin& b : besoins) {
                if (b.moment == m && !dossier.count(b.nom)) {
                    manqueNom = b.nom;
                    manqueMoment = m;
                    trouve = true;
                    break;
                }
            }
            if (trouve) break;
        }

        if (!trouve) {
            essais.push_back("ESSAI " + std::to_string(essaisCount) + " OK");
            break;
        } else {
            essais.push_back("ESSAI " + std::to_string(essaisCount) + " " + manqueMoment + " MANQUE " + manqueNom);
            dossier.insert(manqueNom);
            ++ajoutes;
        }
    }

    std::set<std::string> momentsTestes;
    momentsTestes.insert("LANCEMENT");
    for (const std::string& a : actions) momentsTestes.insert(a);

    std::vector<std::string> risques;
    std::set<std::string> risquesVus;
    for (const Besoin& b : besoins) {
        if (!momentsTestes.count(b.moment) && !livres.count(b.nom) && !risquesVus.count(b.nom)) {
            risquesVus.insert(b.nom);
            risques.push_back(b.nom);
        }
    }

    for (const std::string& s : essais) std::cout << s << "\n";
    std::cout << "ESSAIS " << essaisCount << "\n";
    std::cout << "AJOUTES " << ajoutes << "\n";
    std::cout << "RISQUES";
    if (risques.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& r : risques) std::cout << " " << r;
    }
    std::cout << "\n";

    return 0;
}
