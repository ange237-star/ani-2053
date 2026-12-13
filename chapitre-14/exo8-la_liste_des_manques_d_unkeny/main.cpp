#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) { n = 0; }
    std::string reste;
    std::getline(std::cin, reste);

    std::vector<std::string> maintenant, decouper, enPassant, jamais;
    int offerts = 0, dettes = 0, ecartes = 0;

    for (int i = 0; i < n; ++i) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) { break; }
        if (!ligne.empty() && ligne.back() == '\r') { ligne.pop_back(); }
        std::istringstream in(ligne);
        std::string genre;
        if (!(in >> genre)) { --i; continue; }

        if (genre == "QUESTION") {
            std::string nom, reponse, valeur, cout;
            in >> nom >> reponse >> valeur >> cout;
            if (reponse == "OUI") {
                ++offerts;
            } else if (valeur == "FORTE") {
                if (cout == "FAIBLE") { maintenant.push_back(nom); }
                else { decouper.push_back(nom); }
            } else {
                if (cout == "FAIBLE") { enPassant.push_back(nom); }
                else { jamais.push_back(nom); }
            }
        } else if (genre == "DETTE") {
            ++dettes;
        } else {
            ++ecartes;
        }
    }

    for (const auto& nom : maintenant) { std::cout << nom << " MAINTENANT\n"; }
    for (const auto& nom : decouper) { std::cout << nom << " DECOUPER\n"; }
    for (const auto& nom : enPassant) { std::cout << nom << " EN_PASSANT\n"; }
    for (const auto& nom : jamais) { std::cout << nom << " JAMAIS\n"; }

    int manques = static_cast<int>(maintenant.size() + decouper.size()
                                   + enPassant.size() + jamais.size());
    std::string liste;
    if (manques == 0) { liste = "VIDE"; }
    else if (manques >= 3 && jamais.empty()) { liste = "SANS_REFUS"; }
    else { liste = "DECIDEE"; }

    std::cout << "OFFERTS " << offerts << "\n"
              << "MANQUES " << manques << "\n"
              << "DETTES " << dettes << "\n"
              << "ECARTES " << ecartes << "\n"
              << "LISTE " << liste << "\n";
    return 0;
}