# Piles génériques en C++

Deux piles génériques (templates) comparées : une pile sur tableau dynamique (`pile_TD.h`) et une pile sur liste chaînée (`PILE_GENERIQUE.h`).

`main.cpp` les utilise pour vérifier le parenthésage d'une expression, puis les compare sur deux scénarios : empiler puis dépiler tout, et un mélange aléatoire (60 % d'ajouts).

## Compiler

Les fonctions des piles sont compilées dans une bibliothèque Windows séparée (projet Code::Blocks `PileDLL`). Ce dépôt contient le programme de test et les en-têtes : il faut cette bibliothèque pour créer l'exécutable.

Doha Saif, étudiante ingénieure ILISI, FST Mohammedia
