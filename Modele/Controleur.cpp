#include "Controleur.h"
#include "NuagePoints.h"
#include "../Strategies/StrategieSurface.h"
#include <algorithm>

Controleur::Controleur() : nextPointId(0), nextNuageId(0), strategieCourante(nullptr) {}

Controleur::~Controleur() {
    for (auto p : tousLesPoints) delete p;
    for (auto n : tousLesNuages) delete n;
    if (strategieCourante) delete strategieCourante;
}

Point* Controleur::creerPoint(int x, int y) {
    Point* p = new Point(nextPointId++, x, y);
    tousLesPoints.push_back(p);
    return p;
}

Point* Controleur::getPoint(int id) const {
    for (auto p : tousLesPoints) {
        if (p->getId() == id) return p;
    }
    return nullptr;
}

NuagePoints* Controleur::creerNuage(char texture) {
    if (nextNuageId < nextPointId) {
        nextNuageId = nextPointId;
    }
    NuagePoints* n = new NuagePoints(nextNuageId++, texture);
    tousLesNuages.push_back(n);
    return n;
}

NuagePoints* Controleur::creerNuage(char texture, const std::vector<Point*>& points, const std::vector<NuagePoints*>& nuages) {
    NuagePoints* n = creerNuage(texture);
    for (auto* p : points) n->ajouterPoint(p);
    for (auto* nuage : nuages) n->ajouterNuage(nuage);
    return n;
}

NuagePoints* Controleur::getNuage(int id) const {
    for (auto* n : tousLesNuages) {
        if (n->getId() == id) return n;
    }
    return nullptr;
}

const std::vector<Point*>& Controleur::getPoints() const { return tousLesPoints; }
const std::vector<NuagePoints*>& Controleur::getNuages() const { return tousLesNuages; }

std::string Controleur::getTextures(const Point* p) const {
    return p->getTextureString();
}

static void retirerPointDesNuages(const std::vector<NuagePoints*>& nuages, Point* point, std::vector<int>& ids) {
    for (auto* nuage : nuages) {
        if (nuage->retirerPoint(point)) {
            ids.push_back(nuage->getId());
        }
    }
}

Point* Controleur::detacherPoint(int id, std::vector<int>& nuagesContenant) {
    nuagesContenant.clear();
    auto it = std::find_if(tousLesPoints.begin(), tousLesPoints.end(), [id](Point* p) { return p->getId() == id; });
    if (it == tousLesPoints.end()) return nullptr;
    Point* point = *it;
    tousLesPoints.erase(it);
    retirerPointDesNuages(tousLesNuages, point, nuagesContenant);
    return point;
}

void Controleur::detacherPoint(Point* point, const std::vector<int>& nuagesContenant) {
    auto it = std::find(tousLesPoints.begin(), tousLesPoints.end(), point);
    if (it != tousLesPoints.end()) {
        tousLesPoints.erase(it);
    }
    for (int id : nuagesContenant) {
        if (auto* nuage = getNuage(id)) {
            nuage->retirerPoint(point);
        }
    }
}

void Controleur::reintegrerPoint(Point* point, const std::vector<int>& nuagesContenant) {
    if (!point) return;
    tousLesPoints.push_back(point);
    for (int id : nuagesContenant) {
        if (auto* nuage = getNuage(id)) {
            nuage->ajouterPoint(point);
        }
    }
}

void Controleur::setStrategie(StrategieSurface* s) {
    if (strategieCourante) delete strategieCourante;
    strategieCourante = s;
}

StrategieSurface* Controleur::getStrategie() const {
    return strategieCourante;
}
