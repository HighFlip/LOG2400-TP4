#pragma once
#include "Commande.h"
#include "../Modele/Controleur.h"
#include "../Modele/NuagePoints.h"
#include <vector>
#include <iostream>

class CommandeFusionner : public Commande {
private:
    Controleur& controleur;
    std::vector<int> idsPoints;
    char texture;

public:
    CommandeFusionner(Controleur& c, const std::vector<int>& ids, char tex) 
        : controleur(c), idsPoints(ids), texture(tex) {}

    void executer() override {
        NuagePoints* nuage = controleur.creerNuage(texture);
        for (int id : idsPoints) {
            Point* p = controleur.getPoint(id);
            if (p) {
                nuage->ajouterPoint(p);
            } else {
                std::cout << "Attention: Point " << id << " introuvable, ignore." << std::endl;
            }
        }
    }
};


