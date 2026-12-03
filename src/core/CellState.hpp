#pragma once

// Classe abstraite : l'état d'une cellule (vivante ou morte).
// On ne peut pas créer d'objet CellState directement, seulement ses classes filles.
class CellState
{
public:
    virtual ~CellState() = default;

    // Méthode virtuelle pure : chaque classe fille DOIT la redéfinir.
    virtual bool isAlive() const = 0;
};

// État "vivant".
// Il n'existe qu'un seul objet AliveState pour tout le programme :
// toutes les cellules vivantes pointent vers lui (pas de new/delete à chaque itération).
class AliveState : public CellState
{
public:
    bool isAlive() const override;
    static const AliveState& instance();

private:
    AliveState() = default; // privé : on passe obligatoirement par instance()
};

// État "mort", sur le même principe.
class DeadState : public CellState
{
public:
    bool isAlive() const override;
    static const DeadState& instance();

private:
    DeadState() = default;
};
