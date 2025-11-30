#pragma once
#include "StrategieSurface.h"
#include "../Modele/Controleur.h"
#include "../Modele/NuagePoints.h"
#include <algorithm>
#include <vector>

class StrategieOrdreID : public StrategieSurface {
public:
    std::vector<std::pair<Point*, Point*>> construire(const Controleur& controleur) override {
        std::vector<std::pair<Point*, Point*>> segments;
        for (auto* nuage : controleur.getNuages()) {
            std::vector<Point*> tries;
            nuage->collecterPoints(tries);
            if (tries.size() < 2) continue;
        
        std::sort(tries.begin(), tries.end(), [](Point* a, Point* b) {
            return a->getId() < b->getId();
        });

        for (size_t i = 0; i < tries.size() - 1; ++i) {
            segments.push_back({tries[i], tries[i + 1]});
        }
        segments.push_back({tries.back(), tries.front()});
        }
        
        return segments;
    }
};
