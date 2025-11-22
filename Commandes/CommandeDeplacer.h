#pragma once
#include "Commande.h"
#include "../Modele/Controleur.h"
#include <iostream>

class CommandeDeplacer : public Commande {
private:
    Controleur& controleur;
    int pointId;
    int newX, newY;
    int oldX, oldY; 

public:
    CommandeDeplacer(Controleur& c, int id, int x, int y) 
        : controleur(c), pointId(id), newX(x), newY(y), oldX(0), oldY(0) {}

    void executer() override {
        Point* p = controleur.getPoint(pointId);
        if (p) {
            oldX = p->getX();
            oldY = p->getY();
            p->setPosition(newX, newY);
        } else {
            std::cout << "Point " << pointId << " introuvable." << std::endl;
        }
    }
    
    void annuler() override {
        Point* p = controleur.getPoint(pointId);
        if (p) {
            p->setPosition(oldX, oldY);
        }
    }
};


