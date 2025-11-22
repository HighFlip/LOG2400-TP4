#pragma once
#include <string>
#include <vector>
#include "../Modele/Controleur.h"
#include "../Strategies/StrategieSurface.h"

const int LARGEUR = 30;
const int HAUTEUR = 20;

// Fonction pour parser la ligne de commande initiale et remplir le controleur
void chargerPointsInitiaux(Controleur& controleur, const std::string& ligne);

void tracerLigne(std::vector<std::vector<std::string>>& grille, int x0, int y0, int x1, int y1);

// Affiche la grille. 
// afficherId = false -> affiche textures ('o', '#'), true -> affiche IDs (0, 1, 2...)
// strategie = nullptr -> pas de lignes, sinon trace les lignes selon la stratégie
void imprimerGrille(const Controleur& controleur, bool afficherId = false, StrategieSurface* strategie = nullptr);
