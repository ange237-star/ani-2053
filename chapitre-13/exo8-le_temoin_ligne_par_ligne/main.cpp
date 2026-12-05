#include <iostream>
#include <string>

using namespace std;

// Calcule la position d'un point avec la caméra
void projeter(long long x, long long y,
              long long cx, long long cy,
              long long zoom,
              long long largeur, long long hauteur,
              long long &px, long long &py) {

    px = (x - cx) * zoom + largeur / 2;
    py = (y - cy) * zoom + hauteur / 2;
}

int main() {
    string motFenetre;
    long long largeur, hauteur;

    cin >> motFenetre >> largeur >> hauteur;

    string motVue, motZoom;
    long long cx, cy, zoom;

    cin >> motVue >> cx >> cy >> motZoom >> zoom;

    int n;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++) {
        string nom, genre;
        long long x, y;

        cin >> nom >> genre >> x >> y;

        long long avantX, avantY;
        long long apresX, apresY;
        long long vouluX, vouluY;

        long long projX, projY;

        // Cas 1 : position dans le monde
        if (genre == "MONDE") {

            // Avant : le moteur ignore la caméra
            avantX = x;
            avantY = y;

            // Après : le moteur applique la caméra
            projeter(x, y, cx, cy, zoom,
                     largeur, hauteur, projX, projY);

            apresX = projX;
            apresY = projY;

            // Position souhaitée
            vouluX = projX;
            vouluY = projY;
        }

        // Cas 2 : position déjà calculée par l'appelant
        else if (genre == "MAIN") {

            // L'appelant a déjà appliqué la projection
            projeter(x, y, cx, cy, zoom,
                     largeur, hauteur, projX, projY);

            // Avant : le moteur utilise directement le pixel reçu
            avantX = projX;
            avantY = projY;

            // Après : le moteur applique une deuxième projection
            projeter(projX, projY, cx, cy, zoom,
                     largeur, hauteur, apresX, apresY);

            // Position souhaitée : une seule projection
            vouluX = projX;
            vouluY = projY;
        }

        // Cas 3 : position fixe sur l'écran
        else {

            // Avant : le moteur conserve la position
            avantX = x;
            avantY = y;

            // Après : le moteur applique aussi la caméra
            projeter(x, y, cx, cy, zoom,
                     largeur, hauteur, apresX, apresY);

            // Position souhaitée : position fixe
            vouluX = x;
            vouluY = y;
        }

        // Vérification des positions
        bool correctAvant =
            (avantX == vouluX && avantY == vouluY);

        bool correctApres =
            (apresX == vouluX && apresY == vouluY);

        string statut;

        if (correctAvant && correctApres) {
            statut = "INTACT";
            intacts++;
        }
        else if (!correctAvant && correctApres) {
            statut = "REPARE";
            repares++;
        }
        else {
            statut = "CASSE";
            casses++;
        }

        // Affichage du résultat de l'objet
        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << "\n";
    }

    // Résumé final
    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";

    return 0;
}