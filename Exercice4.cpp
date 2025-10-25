#include "Exercice3.cpp"
#include <iomanip> // pour setw()
// Structure pour stocker les résultats
struct Resultats {
    string nomHash;
    long long tempsTotal;
    double tempsMoyen;
    double nonceMoyen;
};

// Fonction de test de performance
Resultats testHashPerformance(HashMode mode, int difficulty) {
    int nbBlocks = 10;
    vector<Block> blockchain;

    vector<string> genesisTx = {"Genesis"};
    string genesisMerkle = calculateMerkleRoot(genesisTx, mode);
    Block genesis(0, string(64, '0'), genesisMerkle, mode);
    blockchain.push_back(genesis);

    uint64_t totalNonce = 0;
    long long totalTime = 0;

    cout << "\n Test du mode : " << (mode == FAST_SHA ? "SHA256" : "AC_HASH") << "\n";

    for (int i = 1; i <= nbBlocks; ++i) {
        vector<string> txs = {"Tx " + to_string(i)};
        string merkle = calculateMerkleRoot(txs, mode);
        Block newBlock(i, blockchain.back().hash, merkle, mode);

        auto start = high_resolution_clock::now();
        newBlock.mineBlock(difficulty);
        auto end = high_resolution_clock::now();

        uint64_t n = newBlock.nonce;
        long long time_ms = duration_cast<milliseconds>(end - start).count();
        totalTime += time_ms;
        totalNonce += n;

        blockchain.push_back(newBlock);
        cout << "Bloc " << i << " -> " << time_ms << " ms | Nonce : " << n << "\n";
    }

    long long tempsMoyen = totalTime / nbBlocks;
    double nonceMoy = (double)totalNonce / nbBlocks;

    cout << "\n Résumé (" << (mode == FAST_SHA ? "SHA256" : "AC_HASH") << "):\n";
    cout << "Temps total : " << totalTime << " ms\n";
    cout << "Temps moyen : " << tempsMoyen << " ms/bloc\n";
    cout << "Nonce moyen : " << nonceMoy << "\n";
    cout << "-------------------------------------\n";

    return {mode == FAST_SHA ? "SHA256" : "AC_HASH", totalTime, (double)tempsMoyen, nonceMoy};
}

// Main
int main() {
    int difficulty = 2;
    cout << "===== Comparaison AC_HASH vs SHA256 =====\n";

    // Exécuter les deux tests
    Resultats r1 = testHashPerformance(FAST_SHA, difficulty);
    Resultats r2 = testHashPerformance(AC_HASH_MODE, difficulty);

    // Tableau comparatif final
    cout << "\n\n===== Tableau comparatif des performances =====\n";
    cout << left << setw(12) << "Méthode"
         << setw(20) << "Temps total (ms)"
         << setw(20) << "Temps moyen/bloc (ms)"
         << setw(20) << "Nonce moyen" << "\n";
    cout << string(72, '-') << "\n";

    cout << left << setw(12) << r1.nomHash
         << setw(20) << r1.tempsTotal
         << setw(20) << fixed << setprecision(2) << r1.tempsMoyen
         << setw(20) << fixed << setprecision(2) << r1.nonceMoyen << "\n";

    cout << left << setw(12) << r2.nomHash
         << setw(20) << r2.tempsTotal
         << setw(20) << fixed << setprecision(2) << r2.tempsMoyen
         << setw(20) << fixed << setprecision(2) << r2.nonceMoyen << "\n";

    cout << string(72, '-') << "\n";

    return 0;
}
