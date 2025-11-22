#ifndef NUAGE_POINTS_H
#define NUAGE_POINTS_H

#include <vector>
#include "Point.h"

class NuagePoints {
private:
    std::vector<Point*> points;
    char texture;

public:
    NuagePoints(char texture) : texture(texture) {}

    void ajouterPoint(Point* p) {
        points.push_back(p);
    }

    const std::vector<Point*>& getPoints() const {
        return points;
    }

    char getTexture() const {
        return texture;
    }
};

#endif
