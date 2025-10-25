// Exercice6.cpp
#include "Exercice3.cpp"  // Pour ac_hash, stringToBits, etc.
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Fonction pour compter les bits à 1
double pourcentageBitsUn(const string& hashHex) {
    vector<int> bits;
    // Convertir hex -> bits
    for (char c : hashHex) {
        int val = 0;
        if (c >= '0' && c <= '9') val = c - '0';
        else if (c >= 'A' && c <= 'F') val = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f') val = 10 + (c - 'a');

        for (int i = 3; i >= 0; --i)
            bits.push_back((val >> i) & 1);
    }

    int nbUn = 0;
    for (int b : bits) if (b == 1) ++nbUn;

    return (double)nbUn / bits.size() * 100.0;
}

int main() {
    // 1 Générer un grand message pour avoir >= 10^5 bits
    string message = "c'est un execrice d'analyse la distribution des bits produits par ac_hash c'est a dire de conter combien de 1 sur la sortie de hache pour savoir est-ce que c'est equilibre ou non ";

    while (message.size() < 20000)  // environ 20 000 caractères = 160 000 bits
        message += "TestHash";

    // 2 Générer le hash AC_HASH
    string hash = ac_hash(message, 30, 128); // rule=30, steps=128

    // 3 Calculer le pourcentage de bits à 1
    double pourcentage = pourcentageBitsUn(hash);

    // 4 Affichage
    cout << fixed << setprecision(2);
    cout << "Hash AC_HASH généré (64 hex) : " << hash << "\n";
    cout << "Pourcentage de bits à 1 : " << pourcentage << " %\n";

    // 5 Interprétation
    cout << "Distribution : ";
    if (pourcentage >= 45 && pourcentage <= 55)
        cout << "Équilibrée (≈50 % de 1)\n";
    else
        cout << "Non équilibrée\n";

    return 0;
}
