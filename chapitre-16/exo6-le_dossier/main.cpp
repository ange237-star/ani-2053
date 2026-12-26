#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

static bool seTerminePar(const std::string& s, const std::string& fin) {
    return s.size() >= fin.size() && s.compare(s.size() - fin.size(), fin.size(), fin) == 0;
}

static std::string enMinuscules(std::string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

static bool sousDossierSrc(const std::string& chemin) {
    size_t pos = 0;
    while (pos < chemin.size()) {
        size_t slash = chemin.find('/', pos);
        if (slash == std::string::npos) break;
        if (chemin.substr(pos, slash - pos) == "src") return true;
        pos = slash + 1;
    }
    return false;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    std::vector<std::string> chemins;
    std::map<std::string, long long> lignesDe;

    for (int i = 0; i < n; ++i) {
        std::string c;
        long long l = 0;
        std::cin >> c >> l;
        chemins.push_back(c);
        lignesDe[c] = l;
    }

    int m = 0;
    std::cin >> m;
    std::vector<std::string> besoins;
    for (int i = 0; i < m; ++i) {
        std::string b;
        std::cin >> b;
        besoins.push_back(b);
    }

    std::string progNom;
    bool progTrouve = false;
    for (const std::string& c : chemins) {
        if (c.find('/') == std::string::npos && seTerminePar(c, ".exe")) {
            progNom = c;
            progTrouve = true;
            break;
        }
    }

    bool progOk = false;
    if (!progTrouve) {
        std::cout << "PROGRAMME MANQUE\n";
    } else {
        bool douteux = (progNom == "a.exe") || (enMinuscules(progNom).find("debug") != std::string::npos);
        if (douteux) {
            std::cout << "PROGRAMME DOUTEUX " << progNom << "\n";
        } else {
            progOk = true;
            std::cout << "PROGRAMME OK " << progNom << "\n";
        }
    }

    std::vector<std::string> absents;
    for (const std::string& b : besoins) {
        if (lignesDe.find(b) == lignesDe.end()) absents.push_back(b);
    }
    if (absents.empty()) {
        std::cout << "BESOINS OK\n";
    } else {
        std::cout << "BESOINS MANQUE";
        for (const std::string& a : absents) std::cout << " " << a;
        std::cout << "\n";
    }

    bool exempleOk = false;
    for (const std::string& c : chemins) {
        const std::string prefixe = "exemples/";
        if (c.size() > prefixe.size() && c.compare(0, prefixe.size(), prefixe) == 0) {
            exempleOk = true;
            break;
        }
    }
    std::cout << "EXEMPLE " << (exempleOk ? "OK" : "MANQUE") << "\n";

    std::string modeEtat = "MANQUE";
    if (lignesDe.count("LISEZMOI.txt")) {
        long long l = lignesDe["LISEZMOI.txt"];
        if (l <= 0) modeEtat = "MANQUE";
        else if (l > 11) modeEtat = "TROP_LONG";
        else modeEtat = "OK";
    }
    std::cout << "MODE_D_EMPLOI " << modeEtat << "\n";

    bool manquesOk = lignesDe.count("MANQUES.txt") && lignesDe["MANQUES.txt"] >= 1;
    bool contactOk = lignesDe.count("CONTACT.txt") && lignesDe["CONTACT.txt"] >= 1;
    std::cout << "MANQUES " << (manquesOk ? "OK" : "MANQUE") << "\n";
    std::cout << "CONTACT " << (contactOk ? "OK" : "MANQUE") << "\n";

    std::vector<std::string> sources;
    for (const std::string& c : chemins) {
        bool ext = seTerminePar(c, ".cpp") || seTerminePar(c, ".h") ||
                   seTerminePar(c, ".hpp") || seTerminePar(c, ".inl");
        if (ext || sousDossierSrc(c)) sources.push_back(c);
    }

    std::cout << "SOURCES " << sources.size() << "\n";
    std::cout << "A_RETIRER";
    if (sources.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& s : sources) std::cout << " " << s;
    }
    std::cout << "\n";

    bool livrable = progOk && absents.empty() && exempleOk &&
                    (modeEtat == "OK") && manquesOk && contactOk && sources.empty();
    std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << "\n";

    return 0;
}
