#pragma once
#include "Commande.h"
#include "../Modele/Controleur.h"
#include <iostream>

class CommandeSupprimer : public Commande {
private:
    Controleur& controleur;
    int pointId;

public:
    CommandeSupprimer(Controleur& c, int id) : controleur(c), pointId(id) {}

    void executer() override {
        controleur.retirerPoint(pointId);
    }
};


