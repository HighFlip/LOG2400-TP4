#pragma once
#pragma once
#include <string>
#include <vector>
#include "../Modele/Controleur.h"
#include "../Strategies/StrategieSurface.h"

const int LARGEUR = 30;
const int HAUTEUR = 20;

// Fonction pour parser la ligne de commande initiale et remplir le controleur
void chargerPointsInitiaux(Controleur& controleur, const std::string& ligne);

class AfficheurBase {
public:
    virtual ~AfficheurBase() = default;
    void afficher(const Controleur& controleur, StrategieSurface* strategie);

protected:
    using Grille = std::vector<std::vector<std::string>>;

    virtual std::string contenuCase(const Point* point, const Controleur& controleur) const = 0;

    void tracerLigne(Grille& grille, int x0, int y0, int x1, int y1) const;
    void tracerSurfaces(Grille& grille, const Controleur& controleur, StrategieSurface* strategie) const;
    void placerPoints(Grille& grille, const Controleur& controleur) const;
    void imprimer(const Grille& grille) const;
};

class AfficheurTexture : public AfficheurBase {
protected:
    std::string contenuCase(const Point* point, const Controleur& controleur) const override;
};

class AfficheurID : public AfficheurBase {
protected:
    std::string contenuCase(const Point* point, const Controleur& controleur) const override;
};
