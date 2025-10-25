#include "Exercice2.cpp" // contient ac_hash(), stringToBits(), bitsToHex(), evolve()
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;
using namespace std::chrono;


// Fonction pour mesurer le temps d’exécution et la stabilité
struct Resultats {
    int rule;
    double temps_ms;
    double avalanche;
};


vector<int> hexToBits(const string& hex) {
    vector<int> bits;
    for (char c : hex) {
        int val = 0;
        if (c >= '0' && c <= '9') val = c - '0';
        else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
        for (int i = 3; i >= 0; --i)
            bits.push_back((val >> i) & 1);
    }
    return bits;
}

//  Calcule le pourcentage de bits différents entre deux hashs
double diffBits(const string& h1, const string& h2) {
    vector<int> bits1 = hexToBits(h1);
    vector<int> bits2 = hexToBits(h2);
    int diff = 0;
    int total = min(bits1.size(), bits2.size());
    for (int i = 0; i < total; ++i)
        if (bits1[i] != bits2[i]) diff++;
    return (diff * 100.0) / total;
}


// Programme principal
int main() {
    cout << "===== Exercice 7 : Comparaison des règles d’automates =====\n\n";

    string message = "Salut  ";
    string message2 = message;
    message2[0] ^= 1; // modification d’un bit pour effet avalanche

    vector<int> rules = {30, 90, 110};
    vector<Resultats> resultats;

    for (int rule : rules) {
        cout << ">>> Test avec Rule " << rule << "...\n";

        auto start = high_resolution_clock::now();
        string hash1 = ac_hash(message, rule, 128);
        string hash2 = ac_hash(message2, rule, 128);
        auto end = high_resolution_clock::now();

        double temps = duration_cast<milliseconds>(end - start).count();
        double avalanche = diffBits(hash1, hash2);

        cout << "Hash 1 : " << hash1.substr(0, 32) << "...\n";
        cout << "Hash 2 : " << hash2.substr(0, 32) << "...\n";
        cout << "→ Temps : " << temps << " ms | Avalanche : "
             << fixed << setprecision(2) << avalanche << " %\n\n";

        resultats.push_back({rule, temps, avalanche});
    }

    // ====================== Résumé final ======================
    cout << "===== Résumé comparatif =====\n";
    cout << left << setw(10) << "Règle"
         << setw(15) << "Temps (ms)"
         << setw(25) << "Effet avalanche (%)"
         << setw(20) << "Interprétation" << "\n";
    cout << string(70, '-') << "\n";

    for (auto &r : resultats) {
        cout << left << setw(10) << r.rule
             << setw(15) << fixed << setprecision(2) << r.temps_ms
             << setw(25) << fixed << setprecision(2) << r.avalanche;

        if (r.avalanche >= 40 && r.avalanche <= 60)
            cout << "Bon équilibre\n";
        else
            cout << "Effet irrégulier\n";
    }

    cout << string(70, '-') << "\n";

    return 0;
}
