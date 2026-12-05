#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string motTexture;
    int largeur, hauteur;

    cin >> motTexture >> largeur >> hauteur;

    // Lecture de la texture originale
    vector<vector<long long>> texture(
        hauteur, vector<long long>(largeur)
    );

    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    // Traitement de chaque test
    for (int test = 0; test < k; test++) {
        string nom, flip;
        cin >> nom >> flip;

        // Lecture de l'image obtenue par le moteur
        vector<vector<long long>> obtenue(
            hauteur, vector<long long>(largeur)
        );

        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {
                cin >> obtenue[y][x];
            }
        }

        // Détermination des retournements
        bool retournerX = (flip == "X" || flip == "XY");
        bool retournerY = (flip == "Y" || flip == "XY");

        bool pixelTrouve = false;

        int pixelX = 0;
        int pixelY = 0;

        long long valeurAttendue = 0;
        int differences = 0;

        // Calcul de l'image attendue
        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {

                int sourceX = retournerX
                    ? largeur - 1 - x
                    : x;

                int sourceY = retournerY
                    ? hauteur - 1 - y
                    : y;

                long long attendu = texture[sourceY][sourceX];

                // Recherche du premier pixel qui distingue
                if (!pixelTrouve && attendu != texture[y][x]) {
                    pixelTrouve = true;
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendu;
                }
                // Comparaison avec l'image obtenue
                if (attendu != obtenue[y][x]) {
                    differences++;
                }
            }
        }
        // Affichage du résultat
        if (!pixelTrouve) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
        }
        else if (differences == 0) {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " OK\n";
        }
        else {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " ECHEC " << differences << "\n";

            echecs++;
        }
    }
    // Résumé final
    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}