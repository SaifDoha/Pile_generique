#ifndef PILE_GENERIQUE_H
#define PILE_GENERIQUE_H
#include <stdexcept>
#include "pile_export.h"

using namespace std;

template <typename T>
class PileListe {
private:
    struct Noeud {
        T valeur;
        Noeud* suivant;
        Noeud(const T& v, Noeud* s) : valeur(v), suivant(s) {}
    };
    Noeud* tete;
    int taille_;

public:
    PileListe();
    ~PileListe();
    void empiler(const T& valeur);
    void depiler();
    T& sommet();
    bool estVide() const;
    int taille() const;
};

#endif // PILE_GENERIQUE_H
