#ifndef AUTOMATE_CELLULAIRE_H
#define AUTOMATE_CELLULAIRE_H

#include <iostream>
#include <vector>
#include <bitset>
#include <string>
using namespace std;

// ==================== 1. Fonction d'initialisation ====================
vector<int> init_state(const vector<int>& initial_bits) {
    return initial_bits; // simple copie (on pourrait ajouter des vérifs)
}

// ==================== 2. Fonction d'évolution ====================
vector<int> evolve(const vector<int>& current, int rule) {
    int n = current.size();
    vector<int> next(n, 0);

    // Convertit le numéro de règle en tableau de 8 bits
    bitset<8> ruleBits(rule);  // ex: Rule 30 -> 00011110

    for (int i = 0; i < n; ++i) {
        int left   = current[(i - 1 + n) % n]; // périodique
        int center = current[i];
        int right  = current[(i + 1) % n];
        int pattern = (left << 2) | (center << 1) | right; // 0..7
        next[i] = ruleBits[pattern]; // applique la règle
    }
    return next;
}

// ==================== 3. Affichage ====================
void print_state(const vector<int>& state) {
    for (int b : state) cout << (b ? '#' : '.');
    cout << endl;
}



#endif