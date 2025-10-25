#include "Exercice1.cpp"



// ==================== 4. Test principal ====================
int main() {
    // Exemple : 11 cellules, un seul "1" au centre
    vector<int> initial(11, 0);
    initial[5] = 1;

    int rule = 30; 
    int steps = 10;

    cout << "Automate cellulaire 1D — Rule " << rule << endl;
    vector<int> state = init_state(initial);

    print_state(state);
    for (int t = 0; t < steps; ++t) {
        state = evolve(state, rule);
        print_state(state);
    }

    return 0;
}