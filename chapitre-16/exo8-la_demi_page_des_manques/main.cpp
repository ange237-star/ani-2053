#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <cstdint>

static std::vector<std::string> decouperMots(const std::string& ligne) {
    std::vector<uint32_t> cps;
    for (size_t i = 0; i < ligne.size();) {
        unsigned char c = static_cast<unsigned char>(ligne[i]);
        uint32_t cp = 0;
        size_t taille = 1;
        if (c < 0x80) { cp = c; taille = 1; }
        else if ((c & 0xE0) == 0xC0 && i + 1 < ligne.size()) {
            cp = ((c & 0x1F) << 6) | (static_cast<unsigned char>(ligne[i + 1]) & 0x3F);
            taille = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < ligne.size()) {
            cp = ((c & 0x0F) << 12) | ((static_cast<unsigned char>(ligne[i + 1]) & 0x3F) << 6)
                 | (static_cast<unsigned char>(ligne[i + 2]) & 0x3F);
            taille = 3;
        } else if ((c & 0xF8) == 0xF0 && i + 3 < ligne.size()) {
            cp = ((c & 0x07) << 18) | ((static_cast<unsigned char>(ligne[i + 1]) & 0x3F) << 12)
                 | ((static_cast<unsigned char>(ligne[i + 2]) & 0x3F) << 6)
                 | (static_cast<unsigned char>(ligne[i + 3]) & 0x3F);
            taille = 4;
        } else {
            cp = c;
            taille = 1;
        }
        cps.push_back(cp);
        i += taille;
    }

    auto encoder = [](uint32_t cp, std::string& out) {
        if (cp < 0x80) {
            out.push_back(static_cast<char>(cp));
        } else if (cp < 0x800) {
            out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else {
            out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    };

    auto estLettreChiffre = [](uint32_t cp) {
        if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || (cp >= '0' && cp <= '9')) return true;
        if (cp >= 0x00C0 && cp <= 0x00FF && cp != 0x00D7 && cp != 0x00F7) return true;
        if (cp == 0x0152 || cp == 0x0153 || cp == 0x0178) return true;
        return false;
    };

    std::vector<std::string> mots;
    std::string courant;
    for (uint32_t cp : cps) {
        if (estLettreChiffre(cp)) {
            if (cp >= 'A' && cp <= 'Z') cp += 32;
            else if (cp >= 0x00C0 && cp <= 0x00DE && cp != 0x00D7) cp += 32;
            else if (cp == 0x0178) cp = 0x00FF;
            else if (cp == 0x0152) cp = 0x0153;
            encoder(cp, courant);
        } else {
            if (!courant.empty()) {
                mots.push_back(courant);
                courant.clear();
            }
        }
    }
    if (!courant.empty()) mots.push_back(courant);
    return mots;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const std::set<std::string> excuses = {
        "désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"
    };
    const std::set<std::string> promesses = {
        "bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"
    };
    const std::set<std::string> jargon = {
        "texture", "sérialiser", "sérialisation", "importer", "instance",
        "compiler", "pointeur", "mémoire", "bibliothèque", "shader"
    };

    std::string ligne;
    long long num = 0, nbExcuses = 0, nbPromesses = 0, nbJargon = 0;

    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        if (ligne.find_first_not_of(" \t") == std::string::npos) continue;

        ++num;
        bool e = false, p = false, j = false;
        for (const std::string& mot : decouperMots(ligne)) {
            if (excuses.count(mot)) e = true;
            bool annee = (mot.size() == 4 && mot[0] == '2' && mot[1] == '0' &&
                          mot[2] >= '0' && mot[2] <= '9' && mot[3] >= '0' && mot[3] <= '9');
            if (promesses.count(mot) || annee) p = true;
            if (jargon.count(mot)) j = true;
        }

        if (e) ++nbExcuses;
        if (p) ++nbPromesses;
        if (j) ++nbJargon;

        std::cout << num;
        if (!e && !p && !j) {
            std::cout << " OK";
        } else {
            if (e) std::cout << " EXCUSE";
            if (p) std::cout << " PROMESSE";
            if (j) std::cout << " JARGON";
        }
        std::cout << "\n";
    }

    bool longOk = (num <= 20);
    std::string verdict;
    if (num == 0) verdict = "VIDE";
    else if (nbExcuses == 0 && nbPromesses == 0 && nbJargon == 0 && longOk) verdict = "HONNETE";
    else verdict = "A_RECRIRE";

    std::cout << "LIGNES " << num << "\n";
    std::cout << "EXCUSES " << nbExcuses << "\n";
    std::cout << "PROMESSES " << nbPromesses << "\n";
    std::cout << "JARGONS " << nbJargon << "\n";
    std::cout << "LONGUEUR " << (longOk ? "OK" : "TROP_LONG") << "\n";
    std::cout << "VERDICT " << verdict << "\n";

    return 0;
}
