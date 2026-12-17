#include <iostream>

int main() {
    long long taille = 0, profondeur = 0, budget = 0;
    if (!(std::cin >> taille >> profondeur >> budget)) { return 0; }
    const long long mio = 1048576;
    long long n = 0, planches = 0;
    while (std::cin >> n) {
        ++planches;
        long long cout = taille * n * profondeur;
        long long centi = (cout * 200 + mio) / (2 * mio);
        std::cout << n << " COUT " << cout << " MIO " << centi / 100 << "."
                  << (centi % 100 < 10 ? "0" : "") << centi % 100
                  << " VERDICT " << (cout <= budget ? "INSTANTANE" : "INVERSE") << "\n";
    }
    long long parElement = taille * profondeur;
    std::cout << "PLANCHES " << planches << "\n"
              << "PAR_ELEMENT " << parElement << "\n"
              << "SEUIL " << budget / parElement << "\n";
    return 0;
}