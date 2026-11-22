#include <iostream>
#include <string>
using namespace std;

// ecrit un nombre de secondes en minutes:secondes, avec deux chiffres pour les secondes
string minutesSecondes(long long secondes) {
    long long minutes = secondes / 60;
    long long reste = secondes % 60;
    string texte = to_string(minutes) + ":";
    if (reste < 10) {
        texte = texte + "0";
    }
    texte = texte + to_string(reste);
    return texte;
}

int main() {
    bool enCours = false;       // y a-t-il une tache en cours ?
    string nom = "";
    long long debut = 0;
    long long minimum = 0;
    long long parJour = 0;
    long long gestes = 0;
    long long attente = 0;

    long long totalSecondes = 0;

    long long t;
    string commande;
    while (cin >> t >> commande) {
        if (commande == "DEBUT") {
            cin >> nom >> minimum >> parJour;
            enCours = true;
            debut = t;
            gestes = 0;
            attente = 0;

        } else if (commande == "FIN") {
            string nomFin;
            cin >> nomFin;
            if (enCours) {
                long long enTrop = 0;
                if (gestes > minimum) {
                    enTrop = gestes - minimum;
                }
                long long duree = t - debut;
                // le cout sur une journee : attente * parJour millisecondes, en secondes entieres
                long long secondes = attente * parJour / 1000;
                totalSecondes = totalSecondes + secondes;
                cout << nom << " GESTES " << gestes << " EN_TROP " << enTrop
                     << " DUREE " << duree << " ATTENTE " << attente
                     << " JOUR " << minutesSecondes(secondes) << "\n";
                enCours = false;
            }

        } else if (commande == "CLIC" || commande == "MOLETTE" || commande == "GLISSE") {
            if (enCours) {
                gestes = gestes + 1;
            }

        } else if (commande == "TOUCHE") {
            string touche;
            cin >> touche;
            if (enCours) {
                gestes = gestes + 1;
            }

        } else if (commande == "ATTENTE") {
            long long d;
            cin >> d;
            // une attente n'est pas un geste
            if (enCours) {
                attente = attente + d;
            }
        }
    }

    // une tache sans FIN est inachevee
    if (enCours) {
        cout << nom << " INACHEVEE\n";
    }
    cout << "TOTAL_JOUR " << minutesSecondes(totalSecondes) << "\n";
    return 0;
}
