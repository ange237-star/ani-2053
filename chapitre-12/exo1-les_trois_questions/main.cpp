#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    string mot;
    int k;
    cin >> mot >> k;

    unordered_set<string> intouchables;

    for (int i = 0; i < k; i++) {
        string partie;
        cin >> partie;
        intouchables.insert(partie);
    }

    int n;
    cin >> n;

    int nombrePurs = 0;
    int nombreARevoir = 0;
    int nombreFiletsAPoser = 0;

    vector<string> composantsPrets;

    for (int i = 0; i < n; i++) {
        string nom;
        int b;
        cin >> nom >> b;

        bool utiliseGlue = false;
        bool utiliseDecoupage = false;

        for (int j = 0; j < b; j++) {
            string besoin;
            cin >> besoin;

            if (besoin == "FENETRE" || besoin == "SOURIS" ||
                besoin == "CLAVIER" || besoin == "GPU") {
                utiliseGlue = true;
            }

            if (besoin == "DISQUE" || besoin == "HORLOGE" ||
                besoin == "RESEAU") {
                utiliseDecoupage = true;
            }
        }

        int t;
        cin >> t;

        string partieAToucher = "";

        for (int j = 0; j < t; j++) {
            string partie;
            cin >> partie;

            if (partieAToucher == "" && intouchables.count(partie) > 0) {
                partieAToucher = partie;
            }
        }

        int nombreTests;
        cin >> nombreTests;

        string lieu;
        if (utiliseGlue) {
            lieu = "GLUE";
        } else if (utiliseDecoupage) {
            lieu = "DECOUPER";
        } else {
            lieu = "FICHIER_PUR";
            nombrePurs++;
        }

        string touche;
        if (partieAToucher == "") {
            touche = "INTACT";
        } else {
            touche = "REVOIR " + partieAToucher;
            nombreARevoir++;
        }

        string filet;
        if (nombreTests == 0) {
            filet = "FILET_D_ABORD";
            nombreFiletsAPoser++;
        } else {
            filet = "FILET_EXISTANT";
        }

        cout << nom << " " << lieu << " " << touche << " " << filet << "\n";

        if (touche == "INTACT" && filet == "FILET_EXISTANT") {
            composantsPrets.push_back(nom);
        }
    }

    cout << "PURS " << nombrePurs << "\n";
    cout << "A_REVOIR " << nombreARevoir << "\n";
    cout << "FILETS_A_POSER " << nombreFiletsAPoser << "\n";
    cout << "PRETS";

    if (composantsPrets.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : composantsPrets) {
            cout << " " << nom;
        }
    }

    cout << "\n";
    return 0;
}
