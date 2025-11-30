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
    bool valide;

public:
    CommandeDeplacer(Controleur& c, int id, int x, int y) 
        : controleur(c), pointId(id), newX(x), newY(y), oldX(0), oldY(0), valide(false) {
        if (Point* p = controleur.getPoint(pointId)) {
            oldX = p->getX();
            oldY = p->getY();
            valide = true;
        }
    }

    bool executer() override {
        if (!valide) {
            std::cout << "Point " << pointId << " introuvable." << std::endl;
            return false;
        }
        if (Point* p = controleur.getPoint(pointId)) {
            p->setPosition(newX, newY);
            return true;
        }
        std::cout << "Point " << pointId << " introuvable." << std::endl;
        return false;
    }
    
    void annuler() override {
        if (!valide) return;
        if (Point* p = controleur.getPoint(pointId)) {
            p->setPosition(oldX, oldY);
        }
    }
};


