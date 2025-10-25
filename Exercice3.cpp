
#ifndef EXERCICE3_H
#define EXERCICE3_H

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <cstdint>

#include "Exercice2.cpp"  

using namespace std;
using namespace std::chrono;


// Modes de hachage disponibles

enum HashMode { FAST_SHA, AC_HASH_MODE };

// Fonction de hachage classique (simulé SHA256)

string fastSHA256(const string& data) {
    const uint64_t FNV_OFFSET = 1469598103934665603ULL;
    const uint64_t FNV_PRIME  = 1099511628211ULL;

    uint64_t h1 = FNV_OFFSET;
    uint64_t h2 = FNV_OFFSET ^ 0xCAFEBABEDEADBEEFULL;

    for (unsigned char c : data) {
        h1 ^= c;
        h1 *= FNV_PRIME;
        h1 ^= (h1 >> 12);

        h2 ^= (uint64_t)c + 0x9e3779b97f4a7c15ULL + (h2 << 6) + (h2 >> 2);
    }

    ostringstream ss;
    ss << hex << setfill('0')
       << setw(16) << (h1 ^ (h2 >> 7))
       << setw(16) << (h2 ^ (h1 << 3))
       << setw(16) << (~h1)
       << setw(16) << (~h2);

    string out = ss.str();
    if (out.size() < 64) out.append(64 - out.size(), '0');
    return out.substr(0, 64);
}


// Fonction pour calculer la racine de Merkle
string calculateMerkleRoot(vector<string> txs, HashMode mode) {
    if (txs.empty()) return string(64, '0');

    while (txs.size() > 1) {
        vector<string> next;
        next.reserve((txs.size() + 1) / 2);
        for (size_t i = 0; i < txs.size(); i += 2) {
            string left = txs[i];
            string right = (i + 1 < txs.size()) ? txs[i + 1] : left;
            string combined = left + right;

            if (mode == AC_HASH_MODE)
                next.push_back(ac_hash(combined, 30, 128));  
            else
                next.push_back(fastSHA256(combined));
        }
        txs.swap(next);
    }
    return txs.front();
}


// Classe Block

class Block {
public:
    int id;
    time_t timestamp;
    string prevHash;
    string merkleRoot;
    uint64_t nonce;
    string hash;
    HashMode mode;

    Block(int id_, const string& prevHash_, const string& merkleRoot_, HashMode m)
        : id(id_), timestamp(time(nullptr)), prevHash(prevHash_),
          merkleRoot(merkleRoot_), nonce(0), mode(m) {
        calculateHash();
    }

    void calculateHash() {
        // Placer nonce AU DÉBUT pour affecter les premiers bits directement
        string data = to_string(nonce) + to_string(id) + to_string(timestamp) + prevHash + merkleRoot;
        if (mode == AC_HASH_MODE)
            hash = ac_hash(data, 30, 128);  
        else
            hash = fastSHA256(data);
    }

    void mineBlock(int difficulty) {
        string target(difficulty, '0');
        uint64_t max_nonce = 1000000;  // Limite pour éviter boucle infinie (ajustable)
        uint64_t tries = 0;
        do {
            ++nonce;
            calculateHash();
            ++tries;
            if (tries % 1000 == 0) {  // Feedback toutes les 1000 itérations
                cout << "Minage en cours... Tries: " << tries << ", Hash courant: " << hash.substr(0, difficulty + 5) << "...\n";
            }
            if (nonce >= max_nonce) {
                cout << "Limite de nonce atteinte (" << max_nonce << "). Utilisation du hash courant.\n";
                break;
            }
        } while (hash.compare(0, difficulty, target) != 0);
    }
};


// Fonction d'affichage

void printBlockInfo(const Block& b) {
    cout << "Bloc ID: " << b.id << "\n";
    cout << "  Timestamp  : " << b.timestamp << "\n";
    cout << "  PrevHash   : " << b.prevHash.substr(0, 20) << "...\n";
    cout << "  MerkleRoot : " << b.merkleRoot.substr(0, 20) << "...\n";
    cout << "  Nonce      : " << b.nonce << "\n";
    cout << "  Hash       : " << b.hash.substr(0, 32) << "...\n";
    cout << "-------------------------------------------\n";
}

#endif
