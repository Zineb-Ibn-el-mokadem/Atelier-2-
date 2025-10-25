#ifndef EXERCICE2_H
#define EXERCICE2_H


#include <iostream>
#include <vector>
#include <bitset>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;


#include "Exercice1.cpp"


// Conversion du texte en bits (2.2)

vector<int> stringToBits(const string& s) {
    vector<int> bits;
    bits.reserve(s.size() * 8);
    for (unsigned char c : s) {
        for (int i = 7; i >= 0; --i)
            bits.push_back((c >> i) & 1);
    }
    return bits;
}

// Conversion de bits → hexadécimal

string bitsToHex(const vector<int>& bits) {
    stringstream ss;
    for (size_t i = 0; i < bits.size(); i += 4) {
        int val = 0;
        for (int j = 0; j < 4 && i + j < bits.size(); ++j)
            val = (val << 1) | bits[i + j];
        ss << hex << uppercase << val;
    }
    return ss.str();
}

// Fonction de hachage basée sur l'automate (2.1 / 2.3)

string ac_hash(const string& input, uint32_t rule, size_t steps) {
    // Convertir texte -> bits
    vector<int> state = stringToBits(input);

    // Ajuster la taille à 256 bits
    const size_t HASH_SIZE = 256;
    if (state.size() < HASH_SIZE)
        state.resize(HASH_SIZE, 0);
    else if (state.size() > HASH_SIZE)
        state.resize(HASH_SIZE);

    // Évolution de l'automate
    for (size_t i = 0; i < steps; ++i) {
        state = evolve(state, rule);
    }

    // Conversion en chaîne hexadécimale
    return bitsToHex(state);
}

#endif
