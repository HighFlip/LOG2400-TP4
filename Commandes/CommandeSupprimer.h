#pragma once
#include "Commande.h"
#include "../Modele/Controleur.h"
#include <iostream>
#include <vector>

class CommandeSupprimer : public Commande {
private:
    Controleur& controleur;
    int pointId;
    Point* pointSupprime = nullptr;
    std::vector<int> nuagesContenant;
    bool dansControleur = false;

public:
    CommandeSupprimer(Controleur& c, int id) : controleur(c), pointId(id) {}

    ~CommandeSupprimer() override {
        if (pointSupprime && !dansControleur) {
            delete pointSupprime;
        }
    }

    bool executer() override {
        if (!pointSupprime) {
            std::vector<int> ids;
            Point* point = controleur.detacherPoint(pointId, ids);
            if (!point) {
                std::cout << "Point " << pointId << " introuvable." << std::endl;
                return false;
            }
            pointSupprime = point;
            nuagesContenant = ids;
            dansControleur = false;
            return true;
        } else {
            controleur.detacherPoint(pointSupprime, nuagesContenant);
            dansControleur = false;
            return true;
    }
    }

    void annuler() override {
        if (!pointSupprime) return;
        controleur.reintegrerPoint(pointSupprime, nuagesContenant);
        dansControleur = true;
    }
};
