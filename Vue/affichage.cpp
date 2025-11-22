#include "affichage.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

void tracerLigne(vector<vector<string>>& grille, int x0, int y0, int x1, int y1) {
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


void imprimerGrille(const Controleur& controleur, bool afficherId, StrategieSurface* strategie) {
    vector<vector<string>> grille(HAUTEUR, vector<string>(LARGEUR, " "));

    const auto& points = controleur.getPoints();

    // 1. Tracer les lignes
    if (strategie != nullptr) {
        auto segments = strategie->construire(points);
        for (auto& segment : segments) {
            tracerLigne(grille, segment.first->getX(), segment.first->getY(), 
                                segment.second->getX(), segment.second->getY());
        }
    }

    // 2. Placer les points (écrasent les lignes)
    for (const auto* p : points) {
        int x = p->getX();
        int y = p->getY();
        if (x >= 0 && x < LARGEUR && y >= 0 && y < HAUTEUR) {
            if (afficherId) {
                grille[y][x] = to_string(p->getId());
            } else {
                string t = controleur.getTextures(p);
                if (t.empty()) grille[y][x] = ".";
                else grille[y][x] = t;
            }
        }
    }

    // 3. Affichage
    for (int y = HAUTEUR - 1; y >= 0; --y) {
        for (int x = 0; x < LARGEUR; ++x) {
            cout << grille[y][x];
        }
        cout << '\n';
    }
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
