#ifndef PILE_TD_H
#define PILE_TD_H

#include <stdexcept>
#include "pile_export.h"

using namespace std;

template <typename T>
class PileTableau {
private:
    T* donnees;
    int capacite_;
    int taille_;

    void redimensionner(int nouvelleCapacite);

public:
    PileTableau(int capaciteInitiale = 4);
    ~PileTableau();
    void empiler(const T& valeur);
    void depiler();
    T& sommet();
    bool estVide() const;
    int taille_pile() const;
    int capacite_pile() const;
};

#endif // PILE_TD_H
