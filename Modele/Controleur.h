#pragma once
#include <vector>
#include <string>
#include "Point.h" 

class NuagePoints; // Forward declaration
class StrategieSurface; // Forward declaration

class Controleur {
private:
    std::vector<Point*> tousLesPoints;
    std::vector<NuagePoints*> tousLesNuages;
    int nextId;
    StrategieSurface* strategieCourante;

public:
    Controleur();
    ~Controleur();

    Point* creerPoint(int x, int y);
    Point* getPoint(int id);
    void retirerPoint(int id);

    NuagePoints* creerNuage(char texture);

    const std::vector<Point*>& getPoints() const;
    const std::vector<NuagePoints*>& getNuages() const;
    
    std::string getTextures(const Point* p) const;

    void setStrategie(StrategieSurface* s);
    StrategieSurface* getStrategie() const;
};
