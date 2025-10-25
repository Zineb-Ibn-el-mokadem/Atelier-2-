#include "Exercice2.cpp"



int main() {
    string input1 ;
    string input2 ;
    int rule = 30;
    size_t steps = 20;

    cout << "Entrez  la premiere  texte à hacher : ";
    getline(cin, input1);

    cout << "Entrez  la deuxieme  texte à hacher : ";
    getline(cin, input2);


    cout << "=== Test de la fonction ac_hash ===\n";
    cout << "Règle : " << rule << " | Steps : " << steps << "\n\n";

    string hash1 = ac_hash(input1, rule, steps);
    string hash2 = ac_hash(input2, rule, steps);

    cout << "Input 1 : " << input1 << "\nHash 1  : " << hash1 << "\n\n";
    cout << "Input 2 : " << input2 << "\nHash 2  : " << hash2 << "\n\n";

    if (hash1 != hash2)
        cout << " Les deux entrées donnent des sorties différentes (bon effet avalanche).\n";
    else
        cout << " Les deux hashes sont identiques — problème de mélange.\n";

    return 0;
}