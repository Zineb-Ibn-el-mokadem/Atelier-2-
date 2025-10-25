#include "Exercice3.cpp"   // contient ac_hash()
#include <bitset>
#include <iomanip>
#include <iostream>
using namespace std;



// Convertit une chaîne hexadécimale en vecteur de bits (0 et 1)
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

// Fonction de hachage classique (simulé SHA256)


string hybrid_hash(const string& input, uint32_t rule = 30, size_t steps = 128) {
    // 1. Convertir le texte en bits
    vector<int> state = stringToBits(input);

    // 2. Ajuster la taille à 256 bits
    const size_t HASH_SIZE = 256;
    if (state.size() < HASH_SIZE)
        state.resize(HASH_SIZE, 0);
    else if (state.size() > HASH_SIZE)
        state.resize(HASH_SIZE);

    // 3. Évolution de l'automate
    for (size_t i = 0; i < steps; ++i) {
        state = evolve(state, rule);
    }

    // 4. Convertir en hexadécimal
    string ac_hex = bitsToHex(state);

    // 5. Passer le résultat dans fastSHA256 pour obtenir un hash final
    string final_hash = fastSHA256(ac_hex);

    return final_hash;
}

int main() {
    cout << "===== Exercice 5 : Effet Avalanche de ac_hash =====\n\n";

    //  1. Saisie du message
    string msg;
    cout << "Entrez un message : ";
    getline(cin, msg);

    //  2. Création d’une version modifiée (1 bit changé)
    string msg2 = msg;
    if (!msg2.empty())
        msg2[0] ^= 1;  // inverse le 1er bit du 1er caractère

    //  3. Paramètres du hachage (règle et nombre d’étapes)
    uint32_t rule = 30;
    size_t steps = 128;

    //  4. Calcul des hashs
    string h1 = hybrid_hash(msg, rule, steps);
    string h2 = hybrid_hash(msg2, rule, steps);

    //  5. Affichage des hashs
    cout << "\n Message original     : " << msg << endl;
    cout << " Message modifié (+1b) : " << msg2 << endl;
    cout << "\nHash 1 : " << h1 << endl;
    cout << "Hash 2 : " << h2 << endl;

    //  6. Calcul du pourcentage de bits différents
    double pourcentage = diffBits(h1, h2);
    cout << fixed << setprecision(2);
    cout << "\n Pourcentage de bits différents : " << pourcentage << " %" << endl;

    //  7. Interprétation
    cout << "\nInterprétation :\n";
    if (pourcentage >= 45 && pourcentage <= 55)
        cout << " Bon effet avalanche (≈50% de bits changés)\n";
    else
        cout << " Effet avalanche faible ou irrégulier\n";

    cout << "-------------------------------------------\n";
    return 0;
}
