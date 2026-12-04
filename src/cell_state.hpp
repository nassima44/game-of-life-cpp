#pragma once

// Etat d'une cellule : vivante ou morte.
//
// CellState est la classe mère. Elle pose la question IsAlive() mais n'y répond pas
// (méthode virtuelle pure, avec "= 0"), c'est donc une classe abstraite : on ne peut
// pas créer d'objet CellState directement, puisqu'un état est forcément soit vivant,
// soit mort.
//
// Ce sont les deux classes filles qui répondent :
//   - AliveState répond true
//   - DeadState répond false
class CellState
{
public:
    // destructeur virtuel : nécessaire dans une classe mère qui a des méthodes virtuelles
    virtual ~CellState() = default;

    // est-ce que la cellule est vivante ?
    virtual bool IsAlive() const = 0;
};

// état "vivant", hérite de CellState
class AliveState : public CellState
{
public:
    // override : on remplace la méthode de la classe mère par notre propre réponse
    bool IsAlive() const override;
};

// état "mort", hérite de CellState
class DeadState : public CellState
{
public:
    bool IsAlive() const override;
};

// On crée un seul objet de chaque état pour tout le programme (dans cell_state.cpp).
// Toutes les cellules vivantes pointent vers ALIVE, toutes les mortes vers DEAD :
// pas besoin de créer un objet état par cellule.
// "extern" veut dire que ces objets existent, mais qu'ils sont créés dans le .cpp.
extern const AliveState ALIVE;
extern const DeadState DEAD;
