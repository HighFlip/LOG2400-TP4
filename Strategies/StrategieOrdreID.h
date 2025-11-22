#pragma once
#include "StrategieSurface.h"
#include <algorithm>

class StrategieOrdreID : public StrategieSurface {
public:
    std::vector<std::pair<Point*, Point*>> construire(const std::vector<Point*>& points) override {
        std::vector<std::pair<Point*, Point*>> segments;
        if (points.size() < 2) return segments;

        std::vector<Point*> tries = points;
        
        std::sort(tries.begin(), tries.end(), [](Point* a, Point* b) {
            return a->getId() < b->getId();
        });

        for (size_t i = 0; i < tries.size() - 1; ++i) {
            segments.push_back({tries[i], tries[i + 1]});
        }
        
        // Fermeture de la forme
        segments.push_back({tries.back(), tries.front()});
        
        return segments;
    }
};
