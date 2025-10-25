#include "Exercice3.cpp"


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "===== Blockchain multi-blocs =====\n";
    cout << "1-SHA256 classique\n";
    cout << "2-AC_HASH (automate cellulaire)\n";
    cout << "Choix : " << flush;
    int choix;
    cin >> choix;
    HashMode mode = (choix == 2) ? AC_HASH_MODE : FAST_SHA;

    vector<Block> blockchain;

    // Bloc Genesis
    vector<string> genesisTx = {
        "Genesis: Zineb->Merieme:10 BTC",
        "Genesis: Hamza->Sara:5 BTC"
    };
    string genesisMerkle = calculateMerkleRoot(genesisTx, mode);
    Block genesis(0, string(64, '0'), genesisMerkle, mode);
    blockchain.push_back(genesis);

    cout << "\nBloc genesis créé :\n";
    printBlockInfo(blockchain[0]);

    // Minage de plusieurs blocs
    int nbBlocks = 5;       // nombre de blocs à ajouter
    int difficulty = 2;     
    for (int i = 1; i <= nbBlocks; ++i) {
        // Création de transactions dynamiques
        vector<string> txs = {
            "Alice->Bob:" + to_string(i*1) + " BTC",
            "Charlie->Dave:" + to_string(i*2) + " BTC",
            "Eve->Frank:" + to_string(i*3) + " BTC"
        };

        string merkle = calculateMerkleRoot(txs, mode);
        Block newBlock(static_cast<int>(blockchain.size()), blockchain.back().hash, merkle, mode);

        auto t0 = chrono::high_resolution_clock::now();
        newBlock.mineBlock(difficulty);
        auto t1 = chrono::high_resolution_clock::now();
        long long ms = chrono::duration_cast<chrono::milliseconds>(t1 - t0).count();

        cout << "Bloc " << i << " miné en " << ms << " ms\n";
        printBlockInfo(newBlock);

        blockchain.push_back(newBlock);
    }

    // Vérification de la blockchain
    cout << "\n===== Vérification de la blockchain =====\n";
    bool valid = true;
    for (size_t i = 1; i < blockchain.size(); ++i) {
        if (blockchain[i].prevHash != blockchain[i - 1].hash) valid = false;
    }
    cout << (valid ? "✔ Blockchain valide\n" : "✖ Blockchain invalide\n");

    return 0;
}

