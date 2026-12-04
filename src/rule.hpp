#pragma once

// Règle d'évolution des cellules.
//
// Rule est une classe abstraite : elle pose la question ShouldBeAlive() sans y répondre.
// Chaque classe fille donne sa propre règle. Pour tester d'autres règles, on crée une
// nouvelle classe fille et on la donne à la simulation, sans modifier le reste du code.
class Rule
{
public:
    virtual ~Rule() = default;

    // La cellule doit-elle être vivante à l'itération suivante ?
    // alive      : la cellule est-elle vivante maintenant
    // neighbours : nombre de voisines vivantes (de 0 à 8)
    virtual bool ShouldBeAlive(bool alive, int neighbours) const = 0;
};
