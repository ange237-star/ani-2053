#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) { n = 0; }
    int format = 0, exportateur = 0, chargeur = 0, inexplique = 0, averifier = 0;
    long long questions = 0;
    const std::string actionsVerif[3] = {"LIRE_LA_NORME", "OUVRIR_LES_OCTETS", "LIRE_LE_CHARGEUR"};
    for (int i = 0; i < n; ++i) {
        std::string prop, r[3];
        if (!(std::cin >> prop >> r[0] >> r[1] >> r[2])) { break; }
        std::string cause = "INEXPLIQUE", action = "CHERCHER_AILLEURS";
        int q = 3;
        for (int j = 0; j < 3; ++j) {
            if (r[j] == "OUI") { continue; }
            q = j + 1;
            if (r[j] == "?") {
                cause = "A_VERIFIER";
                action = actionsVerif[j];
            } else if (j == 0) {
                cause = "FORMAT";
                action = "CHANGER_DE_FORMAT";
            } else if (j == 1) {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
            } else {
                cause = "CHARGEUR";
                action = "CORRIGER_LE_CHARGEUR";
            }
            break;
        }
        if (cause == "FORMAT") { ++format; }
        else if (cause == "EXPORTATEUR") { ++exportateur; }
        else if (cause == "CHARGEUR") { ++chargeur; }
        else if (cause == "A_VERIFIER") { ++averifier; }
        else { ++inexplique; }
        questions += q;
        std::cout << prop << " " << cause << " " << action << " " << q << "\n";
    }
    std::cout << "FORMAT " << format << "\n"
              << "EXPORTATEUR " << exportateur << "\n"
              << "CHARGEUR " << chargeur << "\n"
              << "INEXPLIQUE " << inexplique << "\n"
              << "A_VERIFIER " << averifier << "\n"
              << "QUESTIONS " << questions << "\n"
              << "CHARGEUR_HORS_DE_CAUSE " << format + exportateur << "\n";
    return 0;
}