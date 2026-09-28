#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <iomanip>
#include "pile_TD.h"
#include "PILE_GENERIQUE.h"

using namespace std;
using namespace std::chrono;

template <typename PileT> bool expressionValide(const string& expr) {
    PileT pile;
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            pile.empiler(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (pile.estVide()) return false;
            char haut = pile.sommet();
            pile.depiler();
            if ((c == ')' && haut != '(') ||
                (c == ']' && haut != '[') ||
                (c == '}' && haut != '{')) {
                return false;
            }
        }
    }
    return pile.estVide();
}

template <typename PileT> double benchmarkSequentiel(long long N) {
    PileT pile;
    auto debut = high_resolution_clock::now();
    for (long long i = 0; i < N; ++i) pile.empiler(static_cast<int>(i));
    for (long long i = 0; i < N; ++i) pile.depiler();
    auto fin = high_resolution_clock::now();
    duration<double, milli> duree = fin - debut;
    return duree.count();
}

template <typename PileT> double benchmarkMixte(long long N, unsigned int graine) {
    PileT pile;
    mt19937 rng(graine);
    uniform_real_distribution<double> dist(0.0, 1.0);
    auto debut = high_resolution_clock::now();
    for (long long i = 0; i < N; ++i) {
        if (pile.estVide() || dist(rng) < 0.60) pile.empiler(static_cast<int>(i));
        else pile.depiler();
    }
    auto fin = high_resolution_clock::now();
    duration<double, milli> duree = fin - debut;
    return duree.count();
}

int main() {
    // ----- Partie 1 : tests des expressions -----
    string tests[] = {
        "(a+b)*[c-d]", "{[()]}", "((a+b)", "(a+b))",
        "([)]", "{[(])}", "", "x*(y+{z-[1]})"
    };
    cout << "=== Verification des expressions (via la DLL) ===\n";
    for (const string& t : tests) {
        bool a = expressionValide<PileTableau<char>>(t);
        bool b = expressionValide<PileListe<char>>(t);
        cout << left << setw(18) << ("\"" + t + "\"")
             << " Tableau: " << (a ? "valide  " : "invalide")
             << " | Liste: " << (b ? "valide  " : "invalide")
             << (a == b ? "  [OK]" : "  [DIFFERENT!]") << "\n";
    }

    // ----- Partie 2 : benchmark -----
    long long tailles[] = {10 , 100 ,1000,10000, 100000, 1000000, 5000000};
    const int REP = 3;

    cout << "\n=== Benchmark  en ms) ===\n";
    cout << left << setw(10) << "N"
         << setw(16) << "Seq. Tableau" << setw(16) << "Seq. Liste"
         << setw(16) << "Mixte Tableau" << setw(16) << "Mixte Liste" << "\n";

    for (long long N : tailles) {
        double sT = 0, sL = 0, mT = 0, mL = 0;
        for (int r = 0; r < REP; ++r) {
            sT += benchmarkSequentiel<PileTableau<int>>(N);
            sL += benchmarkSequentiel<PileListe<int>>(N);
            mT += benchmarkMixte<PileTableau<int>>(N, 42 + r);   // faute corrigee
            mL += benchmarkMixte<PileListe<int>>(N, 42 + r);
        }
        cout << left << setw(10) << N
             << setw(16) << sT / REP << setw(16) << sL / REP
             << setw(16) << mT / REP << setw(16) << mL / REP << "\n";
    }

    return 0;
}
