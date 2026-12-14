#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Ligne {
    long long minute;
    std::string action;
};

int main() {
    std::vector<Ligne> lignes;
    long long minute = 0;
    std::string action;
    while (std::cin >> minute >> action) {
        lignes.push_back({minute, action});
        if (action == "FIN") { break; }
    }

    const std::vector<std::string> pas = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
    std::map<std::string, long long> duree;
    std::map<std::string, int> premiere;

    bool carteVue = false;
    long long minuteCarte = 0;
    for (const auto& l : lignes) {
        if (l.action == "CARTE" && !carteVue) {
            carteVue = true;
            minuteCarte = l.minute;
        }
    }

    long long sourceAvantCarte = 0;
    for (std::size_t i = 0; i + 1 < lignes.size(); ++i) {
        const long long d = lignes[i + 1].minute - lignes[i].minute;
        const std::string& a = lignes[i].action;
        duree[a] += d;
        if (premiere.find(a) == premiere.end()) { premiere[a] = static_cast<int>(i); }
        if (a == "SOURCE" && (!carteVue || lignes[i].minute < minuteCarte)) { sourceAvantCarte += d; }
    }

    int livrables = 0;
    for (const auto& p : pas) {
        if (premiere.find(p) != premiere.end()) { ++livrables; }
    }

    long long temps = 0;
    if (!lignes.empty() && lignes.back().action == "FIN") { temps = lignes.back().minute - lignes.front().minute; }

    bool ordreOk = livrables == 4;
    if (ordreOk) {
        ordreOk = premiere["MESURE"] < premiere["CARTE"] && premiere["CARTE"] < premiere["LISTE"]
                  && premiere["LISTE"] < premiere["PROPOSITION"];
    }

    std::string verdict = "METHODE_TENUE";
    if (livrables < 4) { verdict = "INCOMPLET"; }
    else if (!ordreOk) { verdict = "DESORDRE"; }
    else if (sourceAvantCarte > 0) { verdict = "SOURCE_TROP_TOT"; }
    else if (temps > 120) { verdict = "HORS_TEMPS"; }

    std::cout << "MESURE " << duree["MESURE"] << "\n"
              << "CARTE " << duree["CARTE"] << "\n"
              << "LISTE " << duree["LISTE"] << "\n"
              << "PROPOSITION " << duree["PROPOSITION"] << "\n"
              << "SOURCE " << duree["SOURCE"] << "\n"
              << "SOURCE_AVANT_CARTE " << sourceAvantCarte << "\n"
              << "LIVRABLES " << livrables << "\n"
              << "TEMPS " << temps << "\n"
              << "VERDICT " << verdict << "\n";
    return 0;
}