#pragma once
#include "Commande.h"
#include "../Modele/Controleur.h"
#include "../Modele/NuagePoints.h"
#include <vector>
#include <iostream>

class CommandeFusionner : public Commande {
private:
    Controleur& controleur;
    std::vector<int> idsSelection;
    char texture;

public:
    CommandeFusionner(Controleur& c, const std::vector<int>& ids, char tex) 
        : controleur(c), idsSelection(ids), texture(tex) {}

    bool executer() override {
        if (idsSelection.empty()) {
            std::cout << "Aucun ID fourni.\n";
            return false;
        }
        std::vector<Point*> points;
        std::vector<NuagePoints*> nuages;

        for (int id : idsSelection) {
            if (Point* p = controleur.getPoint(id)) {
                points.push_back(p);
                continue;
            }
            if (NuagePoints* n = controleur.getNuage(id)) {
                nuages.push_back(n);
                continue;
            }
            std::cout << "ID " << id << " introuvable, ignore.\n";
        }
        if (points.empty() && nuages.empty()) {
            std::cout << "Aucun element valide pour fusion.\n";
            return false;
        }

        controleur.creerNuage(texture, points, nuages);
        return true;
    }

    void annuler() override {}
};


