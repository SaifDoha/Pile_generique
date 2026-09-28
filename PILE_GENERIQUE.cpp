#include "PILE_GENERIQUE.h"

template <typename T> PileListe<T>::PileListe() : tete(nullptr), taille_(0) {}

template <typename T> PileListe<T>::~PileListe() {
    while (tete) {
        Noeud* tmp = tete;
        tete = tete->suivant;
        delete tmp;
    }
}

template <typename T>
void PileListe<T>::empiler(const T& valeur) {
    tete = new Noeud(valeur, tete);
    ++taille_;
}

template <typename T>
void PileListe<T>::depiler() {
    if (estVide()) {
        throw underflow_error("Pile vide (liste)");
    }
    Noeud* tmp = tete;
    tete = tete->suivant;
    delete tmp;
    --taille_;
}

template <typename T>
T& PileListe<T>::sommet() {
    if (estVide()) {
        throw underflow_error("Pile vide (liste)");
    }
    return tete->valeur;
}

template <typename T>
bool PileListe<T>::estVide() const {
    return tete == nullptr;
}

template <typename T>
int PileListe<T>::taille() const {
    return taille_;
}

template class PileListe<int>;
template class PileListe<char>;
