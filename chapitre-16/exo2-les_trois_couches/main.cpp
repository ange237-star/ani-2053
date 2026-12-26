#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

struct Ligne {
    std::string cmd;
    std::string a;
    std::string b;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::map<std::string, int> couche;
    std::vector<Ligne> jugements;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "COMPOSANT") {
            std::string nom;
            int c = 0;
            std::cin >> nom >> c;
            couche[nom] = c;
        } else if (cmd == "UTILISE") {
            std::string a, b;
            std::cin >> a >> b;
            jugements.push_back({"UTILISE", a, b});
        } else if (cmd == "TESTE") {
            std::string a, mot;
            std::cin >> a >> mot;
            jugements.push_back({"TESTE", a, mot});
        }
    }

    long long c1 = 0, c2 = 0, c3 = 0;
    for (const auto& kv : couche) {
        if (kv.second == 1) ++c1;
        else if (kv.second == 2) ++c2;
        else if (kv.second == 3) ++c3;
    }

    long long montees = 0, gardeFou = 0, inconnus = 0;
    std::vector<std::string> aRevoir;
    std::set<std::string> dejaVu;

    for (const Ligne& l : jugements) {
        std::string verdict;
        if (l.cmd == "UTILISE") {
            if (couche.find(l.a) == couche.end() || couche.find(l.b) == couche.end()) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (couche[l.a] < couche[l.b]) {
                verdict = "MONTEE";
                ++montees;
            } else {
                verdict = "OK";
            }
        } else {
            if (couche.find(l.a) == couche.end()) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (couche[l.a] == 1 || couche[l.a] == 2) {
                verdict = "GARDE_FOU";
                ++gardeFou;
            } else {
                verdict = "OK";
            }
        }

        if (verdict == "MONTEE" || verdict == "GARDE_FOU") {
            if (!dejaVu.count(l.a)) {
                dejaVu.insert(l.a);
                aRevoir.push_back(l.a);
            }
        }

        std::cout << l.cmd << " " << l.a << " " << l.b << " " << verdict << "\n";
    }

    std::cout << "COUCHE1 " << c1 << "\n";
    std::cout << "COUCHE2 " << c2 << "\n";
    std::cout << "COUCHE3 " << c3 << "\n";
    std::cout << "MONTEES " << montees << "\n";
    std::cout << "GARDE_FOU " << gardeFou << "\n";
    std::cout << "INCONNUS " << inconnus << "\n";

    std::cout << "A_REVOIR";
    if (aRevoir.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : aRevoir) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";

    return 0;
}
