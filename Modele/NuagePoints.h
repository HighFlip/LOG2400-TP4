#ifndef NUAGE_POINTS_H
#define NUAGE_POINTS_H

#include <vector>
#include <algorithm>
#include "Point.h"

class NuagePoints {
private:
    int id;
    char texture;
    std::vector<Point*> points;
    std::vector<NuagePoints*> enfants;

    void appliquerTextureAuxPoints(NuagePoints* enfant) {
        std::vector<Point*> collectes;
        enfant->collecterPoints(collectes);
        for (auto* p : collectes) {
            p->ajouterTexture(texture);
        }
    }

public:
    NuagePoints(int id, char texture) : id(id), texture(texture) {}

    int getId() const { return id; }

    void ajouterPoint(Point* p) {
        if (!p) return;
        points.push_back(p);
        p->ajouterTexture(texture);
    }

    void ajouterNuage(NuagePoints* nuage) {
        if (!nuage) return;
        enfants.push_back(nuage);
        appliquerTextureAuxPoints(nuage);
    }

    const std::vector<Point*>& getPoints() const {
        return points;
    }

    const std::vector<NuagePoints*>& getEnfants() const {
        return enfants;
    }

    char getTexture() const {
        return texture;
    }

    void collecterPoints(std::vector<Point*>& resultat) const {
        resultat.insert(resultat.end(), points.begin(), points.end());
        for (auto* enfant : enfants) {
            enfant->collecterPoints(resultat);
        }
    }

    void listerElements(std::vector<int>& pointsIds, std::vector<int>& nuagesIds) const {
        for (auto* p : points) {
            pointsIds.push_back(p->getId());
        }
        for (auto* n : enfants) {
            nuagesIds.push_back(n->getId());
        }
    }

    bool retirerPoint(Point* p) {
        auto it = std::remove(points.begin(), points.end(), p);
        if (it != points.end()) {
            points.erase(it, points.end());
            return true;
        }
        return false;
    }
};

#endif
