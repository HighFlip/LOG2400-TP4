#include "affichage.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

void AfficheurBase::afficher(const Controleur& controleur, StrategieSurface* strategie) {
    Grille grille(HAUTEUR, vector<string>(LARGEUR, " "));
    tracerSurfaces(grille, controleur, strategie);
    placerPoints(grille, controleur);
    imprimer(grille);
}

void AfficheurBase::tracerSurfaces(Grille& grille, const Controleur& controleur, StrategieSurface* strategie) const {
    if (strategie == nullptr) return;

    auto segments = strategie->construire(controleur);
    for (auto& segment : segments) {
        tracerLigne(grille,
                    segment.first->getX(), segment.first->getY(),
                    segment.second->getX(), segment.second->getY());
    }
}

void AfficheurBase::placerPoints(Grille& grille, const Controleur& controleur) const {
    const auto& points = controleur.getPoints();
    for (const auto* p : points) {
        int x = p->getX();
        int y = p->getY();
        if (x >= 0 && x < LARGEUR && y >= 0 && y < HAUTEUR) {
            grille[y][x] = contenuCase(p, controleur);
        }
    }
}

void AfficheurBase::imprimer(const Grille& grille) const {
    for (int y = HAUTEUR - 1; y >= 0; --y) {
        for (int x = 0; x < LARGEUR; ++x) {
            cout << grille[y][x];
        }
        cout << '\n';
    }
}

void AfficheurBase::tracerLigne(Grille& grille, int x0, int y0, int x1, int y1) const {
    int dx = x1 - x0;
    int dy = y1 - y0;
    string charLigne = "/";

    if (dy == 0) charLigne = "―";
    else if (dx == 0) charLigne = "|";
    else if ((dx > 0 && dy > 0) || (dx < 0 && dy < 0)) charLigne = "/";
    else charLigne = "\\";

    int steps = max(abs(dx), abs(dy));

    for (int i = 0; i <= steps; ++i) {
        double t = (double)i / steps;
        int x = round(x0 + t * dx);
        int y = round(y0 + t * dy);
        
        if (x >= 0 && x < LARGEUR && y >= 0 && y < HAUTEUR) {
            grille[y][x] = charLigne;
        }
    }
}

std::string AfficheurTexture::contenuCase(const Point* point, const Controleur& controleur) const {
    string textures = point->getTextureString();
    return textures.empty() ? "." : textures;
        }

std::string AfficheurID::contenuCase(const Point* point, const Controleur&) const {
    return to_string(point->getId());
}

void chargerPointsInitiaux(Controleur& controleur, const string& ligne) {
    istringstream iss(ligne);
    string token;
    while (iss >> token) {
        if (token.size() >= 3 && token.front() == '(' && token.back() == ')') {
            token = token.substr(1, token.size() - 2);
            replace(token.begin(), token.end(), ',', ' ');
            istringstream pair(token);
            int x, y;
            if (pair >> x >> y) {
                controleur.creerPoint(x, y);
            }
        }
    }
}
