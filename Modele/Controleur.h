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
    int nextPointId;
    int nextNuageId;
    StrategieSurface* strategieCourante;

public:
    Controleur();
    ~Controleur();

    Point* creerPoint(int x, int y);
    Point* getPoint(int id) const;

    NuagePoints* creerNuage(char texture);
    NuagePoints* creerNuage(char texture, const std::vector<Point*>& points, const std::vector<NuagePoints*>& nuages);
    NuagePoints* getNuage(int id) const;

    Point* detacherPoint(int id, std::vector<int>& nuagesContenant);
    void detacherPoint(Point* point, const std::vector<int>& nuagesContenant);
    void reintegrerPoint(Point* point, const std::vector<int>& nuagesContenant);

    const std::vector<Point*>& getPoints() const;
    const std::vector<NuagePoints*>& getNuages() const;
    
    std::string getTextures(const Point* p) const;

    void setStrategie(StrategieSurface* s);
    StrategieSurface* getStrategie() const;
};
