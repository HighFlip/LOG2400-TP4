#pragma once
#include <vector>

class Controleur;
class Point;

class StrategieSurface {
public:
    virtual ~StrategieSurface() {}
    // Retourne une liste de paires de points (segments) à tracer
    virtual std::vector<std::pair<Point*, Point*>> construire(const Controleur& controleur) = 0;
};

