#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    int nombreDescendre = 0;
    int nombreContourner = 0;
    int nombreChercher = 0;
    int nombreHonnetes = 0;

    for (int i = 0; i < n; ++i) {
        string nom;
        string mot;
        string droit;
        string temoin;
        string genre;
        string commentaire;
        string reversible;
        string retrait;

        int joursCorrection;
        int joursLivraison;
        int fichiers;

        // Lecture des informations
        cin >> nom;

        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> joursCorrection;
        cin >> mot >> joursLivraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;
        string qualite;

        // 1. Déterminer la décision
        if (droit == "NON") {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON") {
            decision = "CHERCHER";
        }
        else if (joursCorrection > joursLivraison) {
            decision = "CONTOURNER_ET_TICKET";
        }
        else {
            decision = "DESCENDRE";
        }

        // 2. Mettre à jour les compteurs
        if (decision == "DESCENDRE") {
            nombreDescendre++;
        }
        else if (decision == "CHERCHER") {
            nombreChercher++;
        }
        else {
            nombreContourner++;

            // 3. Évaluer la qualité du contournement
            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            }
            else {
                qualite = "HONNETE";
                nombreHonnetes++;
            }
        }

        // 4. Afficher le résultat du défaut
        cout << nom << " " << decision;

        if (!qualite.empty()) {
            cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            cout << " ANNONCER";
        }

        cout << '\n';
    }

    // 5. Afficher les statistiques finales
    cout << "DESCENDRE " << nombreDescendre << '\n';
    cout << "CONTOURNER " << nombreContourner << '\n';
    cout << "CHERCHER " << nombreChercher << '\n';
    cout << "HONNETES " << nombreHonnetes << '\n';

    return 0;
}