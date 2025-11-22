#pragma once
#include <vector>
#include "../Modele/Point.h"

class StrategieSurface {
public:
    virtual ~StrategieSurface() {}
    // Retourne une liste de paires de points (segments) à tracer
    virtual std::vector<std::pair<Point*, Point*>> construire(const std::vector<Point*>& points) = 0;
};

