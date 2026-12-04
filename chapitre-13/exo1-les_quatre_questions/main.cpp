#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Defaut {
    string nom;
    string arrive;
    string lu;
    string ailleurs;
    string temoin;
};

int main() {

    string mot;
    long long c1, c2, c3, c4;

    cin >> mot >> c1 >> c2 >> c3 >> c4;

    
    int n;
    cin >> n;

    vector<Defaut> defauts(n);

    for (int i = 0; i < n; i++) {
        string motArrive, motLu, motAilleurs, motTemoin;

        cin >> defauts[i].nom;
        cin >> motArrive >> defauts[i].arrive;
        cin >> motLu >> defauts[i].lu;
        cin >> motAilleurs >> defauts[i].ailleurs;
        cin >> motTemoin >> defauts[i].temoin;
    }

    int chezVous = 0;
    int enDessous = 0;
    long long totalMinutes = 0;

    vector<string> plusUneHeure;

    
    for (int i = 0; i < n; i++) {
        int questions = 1;
        long long minutes = c1;

        string etage;

        
        if (defauts[i].arrive == "NON") {
            etage = "CHEZ_VOUS";
        }
        else {
           
            questions++;
            minutes += c2;

            if (defauts[i].lu == "NON") {
                etage = "EN_DESSOUS";
            }
            else {
                
                questions++;
                minutes += c3;

                if (defauts[i].ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                }
                else {
                 
                    questions++;
                    minutes += c4;

                    if (defauts[i].temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    }
                    else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        // Comptage des defauts selon leur etage
        if (etage == "CHEZ_VOUS") {
            chezVous++;
        }
        else {
            enDessous++;
        }

        // Calcul du temps total
        totalMinutes += minutes;

        if (minutes > 60) {
            plusUneHeure.push_back(defauts[i].nom);
        }

        // Affichage du resultat du defaut
        cout << defauts[i].nom << " "
             << etage << " "
             << questions << " "
             << minutes << "\n";
    }

    // Affichage du bilan final
    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << totalMinutes << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {
        cout << " AUCUN";
    }
    else {
        for (int i = 0; i < (int)plusUneHeure.size(); i++) {
            cout << " " << plusUneHeure[i];
        }
    }

    cout << "\n";

    return 0;
}