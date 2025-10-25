
#include "Exercice2.cpp"   // contient ac_hash(), stringToBits(), bitsToHex(), evolve()
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
using namespace chrono;

// convertit hex -> vecteur de bits (0/1)
static vector<int> hexToBits(const string& hex) {
    vector<int> bits; bits.reserve(hex.size()*4);
    for (char c : hex) {
        int val = 0;
        if (c >= '0' && c <= '9') val = c - '0';
        else if (c >= 'A' && c <= 'F') val = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f') val = 10 + (c - 'a');
        else continue;
        for (int i = 3; i >= 0; --i) bits.push_back((val >> i) & 1);
    }
    return bits;
}

// % bits différents entre deux hashes hex
static double percentBitDiff(const string& h1, const string& h2) {
    vector<int> b1 = hexToBits(h1), b2 = hexToBits(h2);
    size_t n = min(b1.size(), b2.size());
    if (n == 0) return 0.0;
    size_t diff = 0;
    for (size_t i = 0; i < n; ++i) if (b1[i] != b2[i]) ++diff;
    return (double)diff * 100.0 / (double)n;
}

// % de bits à 1 dans un hash hex
static double percentOnes(const string& hex) {
    vector<int> b = hexToBits(hex);
    if (b.empty()) return 0.0;
    size_t ones = 0;
    for (int bit : b) if (bit) ++ones;
    return (double)ones * 100.0 / (double)b.size();
}

// Structure résultat par test
struct Row {
    int rule;
    string message_id;
    string hash;
    double time_ms;
    double avalanche_pct;
    double ones_pct;
};

// Petite fonction utilitaire pour tronquer affichage hash
string hashPreview(const string& h, int n = 24) {
    if ((int)h.size() <= n) return h;
    return h.substr(0, n) + "...";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(3);

    // ---- paramètres ----
    vector<int> rules = {30, 90, 110};
    size_t steps = 128;
    // messages courts (10) 
    vector<string> messages = {
        "Hello world!",
        "Blockchain",
        "TrafficCore",
        "Test123",
        "Message A",
        "Message B",
        "Quick brown fox",
        "Lorem ipsum",
        "Seed 12345",
        "Final test"
    };

    vector<Row> rows;

    // boucle sur règles et messages
    for (int rule : rules) {
        for (size_t i = 0; i < messages.size(); ++i) {
            const string& msg = messages[i];
            string msg2 = msg;
            if (!msg2.empty()) msg2[0] ^= 1; else msg2 = "\x01"; // flip 1 bit

            // mesure temps et hash
            auto t0 = high_resolution_clock::now();
            string h1 = ac_hash(msg, rule, steps);
            auto t1 = high_resolution_clock::now();
            // calc hash for flipped message (for avalanche)
            string h2 = ac_hash(msg2, rule, steps);
            auto t2 = high_resolution_clock::now();

            double time_ms = (double)duration_cast<microseconds>(t1 - t0).count() / 1000.0;
            double avalanche = percentBitDiff(h1, h2);
            double ones = percentOnes(h1);

            // stocker
            Row r;
            r.rule = rule;
            r.message_id = "msg" + to_string(i);
            r.hash = h1;
            r.time_ms = time_ms;
            r.avalanche_pct = avalanche;
            r.ones_pct = ones;
            rows.push_back(r);

            // console log ligne courte
            cout << "rule=" << setw(3) << rule
                 << " msg=" << setw(6) << r.message_id
                 << " time=" << setw(6) << time_ms << " ms"
                 << " aval=" << setw(6) << setprecision(2) << avalanche << "%"
                 << " ones=" << setw(6) << setprecision(2) << ones << "%\n";
            cout << setprecision(3);
        }
    }

    // ---- écrire CSV ----
    ofstream csv("results.csv");
    if (!csv) {
        cerr << "Erreur : impossible d'ouvrir results.csv en écriture\n";
        return 1;
    }
    csv << "rule,message_id,hash,time_ms,avalanche_pct,ones_pct\n";
    for (auto &r : rows) {
        csv << r.rule << ',' << r.message_id << ',' << r.hash << ','
            << r.time_ms << ',' << r.avalanche_pct << ',' << r.ones_pct << "\n";
    }
    csv.close();

    // ---- écrire Markdown friendly ----
    ofstream md("results1.md");
    if (!md) {
        cerr << "Erreur : impossible d'ouvrir results.md en écriture\n";
        return 1;
    }
    md << "| rule | message_id | hash (preview) | time_ms | avalanche(%) | ones(%) |\n";
    md << "|------:|:-----------:|:---------------|--------:|------------:|--------:|\n";
    for (auto &r : rows) {
        md << "| " << r.rule
           << " | " << r.message_id
           << " | `" << hashPreview(r.hash, 32) << "`"
           << " | " << setprecision(3) << r.time_ms
           << " | " << setprecision(2) << r.avalanche_pct
           << " | " << setprecision(2) << r.ones_pct
           << " |\n";
    }
    md.close();

    // ---- afficher tableau résumé lisible ----
    cout << "\n\n========== TABLEAU RÉCAPITULATIF ==========\n";
    cout << left << setw(6) << "Rule"
         << setw(10) << "Msg"
         << setw(34) << "Hash(preview)"
         << setw(10) << "Time(ms)"
         << setw(12) << "Aval(%)"
         << setw(10) << "Ones(%)" << "\n";
    cout << string(82, '-') << "\n";
    for (auto &r : rows) {
        cout << left << setw(6) << r.rule
             << setw(10) << r.message_id
             << setw(34) << hashPreview(r.hash, 32)
             << setw(10) << setprecision(3) << r.time_ms
             << setw(12) << setprecision(2) << r.avalanche_pct
             << setw(10) << setprecision(2) << r.ones_pct << "\n";
    }
    cout << string(82, '-') << "\n";

    cout << "\nFichiers écrits : results.csv , results.md\n";
    cout << "Tu peux insérer results.md directement dans ton rapport (tableau Markdown).\n";

    return 0;
}
