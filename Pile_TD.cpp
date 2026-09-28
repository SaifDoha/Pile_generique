#include "pile_TD.h"

template <typename T> PileTableau<T>::PileTableau(int capaciteInitiale)
: donnees(new T[capaciteInitiale]),
      capacite_(capaciteInitiale),
      taille_(0) {}

template <typename T>
PileTableau<T>::~PileTableau() {
    delete[] donnees;
}

template <typename T>
void PileTableau<T>::redimensionner(int nouvelleCapacite) {
    T* nouvellesDonnees = new T[nouvelleCapacite];
    for (int i = 0; i < taille_; ++i) {
        nouvellesDonnees[i] = donnees[i];
    }
    delete[] donnees;
    donnees = nouvellesDonnees;
    capacite_ = nouvelleCapacite;
}

template <typename T>
void PileTableau<T>::empiler(const T& valeur) {
    if (taille_ == capacite_) {
        redimensionner(capacite_ * 2);
    }
    donnees[taille_++] = valeur;
}

template <typename T>
void PileTableau<T>::depiler() {
    if (estVide()) {
        throw underflow_error("Pile vide");
    }
    --taille_;
}

template <typename T>
T& PileTableau<T>::sommet() {
    if (estVide()) {
        throw underflow_error("Pile vide");
    }
    return donnees[taille_ - 1];
}

template <typename T>
bool PileTableau<T>::estVide() const {
    return taille_ == 0;
}

template <typename T>
int PileTableau<T>::taille_pile() const {
    return taille_;
}

template <typename T>
int PileTableau<T>::capacite_pile() const {
    return capacite_;
}

template class PileTableau<int>;
template class PileTableau<char>;
