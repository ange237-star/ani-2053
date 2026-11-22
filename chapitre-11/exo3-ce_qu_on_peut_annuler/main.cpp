#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> pile;        // ce que l'utilisateur peut annuler, la plus recente a la fin
    vector<int> traits;         // les traits que l'outil connait
    int numeroTrait = 0;        // numerote les traits dans l'ordre des TRAIT

    int operations = 0;         // les operations autres que ANNULE
    int annulables = 0;         // celles que l'outil sait defaire : les TRAIT
    int numeroAnnule = 0;
    int justes = 0;
    int riens = 0;
    int trahis = 0;

    string mot;
    while (cin >> mot) {
        if (mot == "ANNULE") {
            numeroAnnule = numeroAnnule + 1;

            // ce que l'utilisateur attend : la plus recente de la pile
            string attendu = "AUCUNE";
            if (pile.size() > 0) {
                attendu = pile[pile.size() - 1];
                pile.pop_back();
            }

            // ce que fait l'outil : il retire le dernier trait de sa liste
            string obtenu = "RIEN";
            if (traits.size() > 0) {
                obtenu = "TRAIT " + to_string(traits[traits.size() - 1]);
                traits.pop_back();
            }

            string verdict;
            if (attendu == "AUCUNE" && obtenu == "RIEN") {
                verdict = "JUSTE";
            } else if (obtenu == attendu) {
                verdict = "JUSTE";
            } else if (obtenu == "RIEN") {
                verdict = "RIEN";
            } else {
                verdict = "TRAHI";
            }
            if (verdict == "JUSTE") justes = justes + 1;
            if (verdict == "RIEN") riens = riens + 1;
            if (verdict == "TRAHI") trahis = trahis + 1;

            cout << "ANNULE " << numeroAnnule << " ATTENDU " << attendu
                 << " OBTENU " << obtenu << " " << verdict << "\n";

        } else {
            operations = operations + 1;

            if (mot == "TRAIT") {
                numeroTrait = numeroTrait + 1;
                traits.push_back(numeroTrait);
                pile.push_back("TRAIT " + to_string(numeroTrait));
                annulables = annulables + 1;
            } else if (mot == "EFFACE") {
                // l'outil ne sait pas defaire EFFACE : les traits sont perdus
                traits.clear();
                pile.push_back("EFFACE");
            } else if (mot == "RANGE") {
                pile.push_back("RANGE");
            } else {
                // DEPOSE, DEPLACE, SUPPRIME, MIROIR : suivis d'un nom
                string nom;
                cin >> nom;
                pile.push_back(mot + " " + nom);
            }
        }
    }

    cout << "JUSTES " << justes << "\n";
    cout << "RIENS " << riens << "\n";
    cout << "TRAHIS " << trahis << "\n";
    cout << "ANNULABLES " << annulables << " SUR " << operations << "\n";
    return 0;
}
