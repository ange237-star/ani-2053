#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        string motDroit, droit;
        string motTemoin, temoin;
        string motGenre, genre;
        string motCorrection, motLivraison;
        string motFichiers, motCommentaire;
        string commentaire, reversible, retrait;

        int joursCorrection, joursLivraison, fichiers;

        cin >> nom
            >> motDroit >> droit
            >> motTemoin >> temoin
            >> motGenre >> genre
            >> motCorrection >> joursCorrection
            >> motLivraison >> joursLivraison
            >> motFichiers >> fichiers
            >> motCommentaire >> commentaire
            >> reversible
            >> motCommentaire >> retrait;

        string decision;
        string qualite = "";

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

        // 2. Évaluer le contournement
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET") {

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
                honnetes++;
            }

            contourner++;
        }
        else if (decision == "DESCENDRE") {
            descendre++;
        }
        else {
            chercher++;
        }

        // 3. Afficher le résultat
        cout << nom << " " << decision;

        if (qualite != "") {
            cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            cout << " ANNONCER";
        }

        cout << "\n";
    }

    // 4. Afficher les statistiques
    cout << "DESCENDRE " << descendre << "\n";
    cout << "CONTOURNER " << contourner << "\n";
    cout << "CHERCHER " << chercher << "\n";
    cout << "HONNETES " << honnetes << "\n";

    return 0;
}