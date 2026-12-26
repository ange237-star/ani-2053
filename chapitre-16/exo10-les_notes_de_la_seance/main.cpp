#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Correction {
    std::string nom;
    int valeur;
    int cout;
    long long place;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n = 0, h = 0, q = 0, c = 0, x = 0, a = 0, u = 0;
    std::string premiereAnnulation = "AUCUNE";
    std::vector<std::string> plusGrave;
    std::map<std::string, Correction> corrections;
    long long placeCompteur = 0;

    std::string heure, genre, nom;
    int secondes = 0, valeur = 0, coutMin = 0;
    while (std::cin >> heure >> genre >> secondes >> valeur >> coutMin >> nom) {
        if (genre == "HESITATION" && secondes < 3) continue;

        ++n;
        if (genre == "HESITATION") ++h;
        else if (genre == "QUESTION") ++q;
        else if (genre == "CONTOURNEMENT") ++c;
        else if (genre == "NON_ESSAYE") ++x;
        else if (genre == "ABANDON") {
            ++a;
            plusGrave.push_back(nom);
        } else if (genre == "ANNULATION") {
            ++u;
            if (premiereAnnulation == "AUCUNE") premiereAnnulation = heure;
        }

        auto it = corrections.find(nom);
        if (it == corrections.end()) {
            corrections[nom] = {nom, valeur, coutMin, placeCompteur++};
        } else {
            if (valeur > it->second.valeur) it->second.valeur = valeur;
        }
    }

    std::vector<Correction> jourMeme, ensuite;
    std::vector<const Correction*> parPlace;
    for (const auto& kv : corrections) parPlace.push_back(&kv.second);
    std::sort(parPlace.begin(), parPlace.end(), [](const Correction* p1, const Correction* p2) {
        return p1->place < p2->place;
    });

    for (const Correction* corr : parPlace) {
        if (corr->cout <= 5) jourMeme.push_back(*corr);
        else ensuite.push_back(*corr);
    }

    std::sort(ensuite.begin(), ensuite.end(), [](const Correction& c1, const Correction& c2) {
        if (c1.valeur != c2.valeur) return c1.valeur > c2.valeur;
        if (c1.cout != c2.cout) return c1.cout < c2.cout;
        return c1.place < c2.place;
    });

    auto afficherListe = [](const std::vector<std::string>& noms) {
        if (noms.empty()) std::cout << " AUCUN";
        else for (const std::string& s : noms) std::cout << " " << s;
        std::cout << "\n";
    };

    std::cout << "NOTES " << n << "\n";
    std::cout << "HESITATIONS " << h << "\n";
    std::cout << "QUESTIONS " << q << "\n";
    std::cout << "CONTOURNEMENTS " << c << "\n";
    std::cout << "NON_ESSAYES " << x << "\n";
    std::cout << "ABANDONS " << a << "\n";
    std::cout << "ANNULATIONS " << u << "\n";
    std::cout << "PREMIERE_ANNULATION " << premiereAnnulation << "\n";

    std::cout << "LE_PLUS_GRAVE";
    afficherListe(plusGrave);

    std::vector<std::string> jn, en;
    for (const Correction& corr : jourMeme) jn.push_back(corr.nom);
    for (const Correction& corr : ensuite) en.push_back(corr.nom);

    std::cout << "JOUR_MEME";
    afficherListe(jn);
    std::cout << "ENSUITE";
    afficherListe(en);

    return 0;
}
