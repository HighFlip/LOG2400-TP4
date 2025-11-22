#include "Controleur.h"
#include "NuagePoints.h"
#include "../Strategies/StrategieSurface.h"
#include <algorithm>

Controleur::Controleur() : nextId(0), strategieCourante(nullptr) {}

Controleur::~Controleur() {
    for (auto p : tousLesPoints) delete p;
    for (auto n : tousLesNuages) delete n;
    if (strategieCourante) delete strategieCourante;
}

Point* Controleur::creerPoint(int x, int y) {
    Point* p = new Point(nextId++, x, y);
    tousLesPoints.push_back(p);
    return p;
}

Point* Controleur::getPoint(int id) {
    for (auto p : tousLesPoints) {
        if (p->getId() == id) return p;
    }
    return nullptr;
}

void Controleur::retirerPoint(int id) {
    auto it = std::remove_if(tousLesPoints.begin(), tousLesPoints.end(),
                            [id](Point* p) { return p->getId() == id; });
    if (it != tousLesPoints.end()) {
        delete *it;
        tousLesPoints.erase(it, tousLesPoints.end());
    }
}

NuagePoints* Controleur::creerNuage(char texture) {
    NuagePoints* n = new NuagePoints(texture);
    tousLesNuages.push_back(n);
    return n;
}

const std::vector<Point*>& Controleur::getPoints() const { return tousLesPoints; }
const std::vector<NuagePoints*>& Controleur::getNuages() const { return tousLesNuages; }

std::string Controleur::getTextures(const Point* p) const {
    std::string textures = "";
    for (const auto* nuage : tousLesNuages) {
        const auto& pointsDuNuage = nuage->getPoints();
        // Verifier si p est dans ce nuage
        for(const auto* pointInNuage : pointsDuNuage) {
            if (pointInNuage == p) {
                textures += nuage->getTexture();
                break;
            }
        }
    }
    return textures;
}

void Controleur::setStrategie(StrategieSurface* s) {
    if (strategieCourante) delete strategieCourante;
    strategieCourante = s;
}

StrategieSurface* Controleur::getStrategie() const {
    return strategieCourante;
}
