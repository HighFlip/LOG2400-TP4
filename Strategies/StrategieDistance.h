#pragma once
#include "StrategieSurface.h"
#include <cmath>
#include <limits>
#include <set>

class StrategieDistance : public StrategieSurface {
private:
    double dist(Point* a, Point* b) {
        return std::sqrt(std::pow(a->getX() - b->getX(), 2) + std::pow(a->getY() - b->getY(), 2));
    }

public:
    std::vector<std::pair<Point*, Point*>> construire(const std::vector<Point*>& points) override {
        std::vector<std::pair<Point*, Point*>> segments;
        if (points.empty()) return segments;

        std::set<Point*> nonVisites(points.begin(), points.end());
        
        // Départ arbitraire: le point avec le plus petit ID
        Point* courant = *nonVisites.begin(); 
        for(auto p : nonVisites) {
             if(p->getId() < courant->getId()) courant = p;
        }
        Point* depart = courant; // Sauvegarder le départ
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
        
        // Fermeture de la boucle
        if (courant != depart) {
            segments.push_back({courant, depart});
        }
        
        return segments;
    }
};
