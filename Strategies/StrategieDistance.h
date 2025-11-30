#pragma once
#include "StrategieSurface.h"
#include "../Modele/Controleur.h"
#include "../Modele/NuagePoints.h"
#include <cmath>
#include <limits>
#include <set>
#include <vector>

class StrategieDistance : public StrategieSurface {
private:
    double dist(Point* a, Point* b) {
        return std::sqrt(std::pow(a->getX() - b->getX(), 2) + std::pow(a->getY() - b->getY(), 2));
    }

public:
    std::vector<std::pair<Point*, Point*>> construire(const Controleur& controleur) override {
        std::vector<std::pair<Point*, Point*>> segments;
        for (auto* nuage : controleur.getNuages()) {
            std::vector<Point*> collectes;
            nuage->collecterPoints(collectes);
            if (collectes.empty()) continue;

            std::set<Point*> nonVisites(collectes.begin(), collectes.end());
        
        Point* courant = *nonVisites.begin(); 
        for(auto p : nonVisites) {
             if(p->getId() < courant->getId()) courant = p;
        }
            Point* depart = courant;
        nonVisites.erase(courant);

        while (!nonVisites.empty()) {
            Point* plusProche = nullptr;
            double minD = std::numeric_limits<double>::max();

            for (Point* p : nonVisites) {
                double d = dist(courant, p);
                if (d < minD) {
                    minD = d;
                    plusProche = p;
                } else if (d == minD) {
                    if (plusProche && p->getId() < plusProche->getId()) {
                        plusProche = p;
                    }
                }
            }

            if (plusProche) {
                segments.push_back({courant, plusProche});
                courant = plusProche;
                nonVisites.erase(plusProche);
            } else {
                break; 
            }
        }
        
        if (courant != depart) {
            segments.push_back({courant, depart});
            }
        }
        
        return segments;
    }
};
