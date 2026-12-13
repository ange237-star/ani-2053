#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int c1, c2, c3, c4;
    int n;

    // Lecture des coûts des quatre questions
    string mot;
    cin >> mot >> c1 >> c2 >> c3 >> c4;

    // Lecture du nombre de défauts
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    vector<string> plusUneHeure;

    // Analyse de chaque défaut
    for (int i = 0; i < n; i++) {
        string nom;
        string arrive, lu, ailleurs, temoin;

        cin >> nom;
        cin >> mot >> arrive;
        cin >> mot >> lu;
        cin >> mot >> ailleurs;
        cin >> mot >> temoin;

        int questions = 0;
        int minutes = 0;
        string etage;

        // Question 1 : la valeur arrive-t-elle en bas ?
        questions++;
        minutes += c1;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        }
        else {
            // Question 2 : quelqu'un lit-il cette valeur ?
            questions++;
            minutes += c2;

            if (lu == "NON") {
                etage = "EN_DESSOUS";
            }
            else {
                // Question 3 : est-ce que cela marche ailleurs ?
                questions++;
                minutes += c3;

                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                }
                else {
                    // Question 4 : le programme témoin reproduit-il le défaut ?
                    questions++;
                    minutes += c4;

                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    }
                    else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        // Affichage du résultat pour ce défaut
        cout << nom << " " << etage << " "
             << questions << " " << minutes << '\n';

        // Mise à jour des statistiques
        if (etage == "CHEZ_VOUS") {
            chezVous++;
        }
        else {
            enDessous++;
        }

        totalMinutes += minutes;

        // Un défaut est retenu si son coût dépasse strictement 60 minutes
        if (minutes > 60) {
            plusUneHeure.push_back(nom);
        }
    }

    // Affichage du bilan
    cout << "CHEZ_VOUS " << chezVous << '\n';
    cout << "EN_DESSOUS " << enDessous << '\n';
    cout << "MINUTES " << totalMinutes << '\n';

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : plusUneHeure) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}