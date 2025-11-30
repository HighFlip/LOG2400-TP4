#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <functional>

#include "Modele/Controleur.h"
#include "Vue/affichage.h"
#include "Modele/NuagePoints.h"
#include "Commandes/CommandeDeplacer.h"
#include "Commandes/CommandeSupprimer.h"
#include "Commandes/CommandeFusionner.h"
#include "Strategies/StrategieOrdreID.h"
#include "Strategies/StrategieDistance.h"

using namespace std;

// Helper pour lire une liste d'entiers sur une ligne
vector<int> lireIds() {
    string line;
    getline(cin, line);
    istringstream iss(line);
    vector<int> ids;
    int id;
    while (iss >> id) {
        ids.push_back(id);
    }
    return ids;
}

int main(int argc, char* argv[]) {
    Controleur controleur;

    string args;
    // On accepte des points en entrée.
    if (argc > 1) {
        ostringstream oss;
        for (int i = 1; i < argc; ++i) oss << argv[i] << " ";
        args = oss.str();
    } else {
        cout << "Entrez les points au format (x,y) :\n> ";
        getline(cin, args);
    }
    
    chargerPointsInitiaux(controleur, args);
    
    // Textures disponibles pour les nuages (la première est prise par défaut si besoin, 
    // mais ici on suit l'ordre pour les nouveaux nuages)
    vector<char> texturesDisponibles = {'o', '#', '$', '%', '&', '@'}; 
    int textureIndex = 0;
    
    string cmd;
    vector<unique_ptr<Commande>> pileUndo;
    vector<unique_ptr<Commande>> pileRedo;

    auto executerAvecHistorique = [&](unique_ptr<Commande> commande) {
        if (!commande) return;
        if (commande->executer()) {
            pileRedo.clear();
            pileUndo.push_back(std::move(commande));
        }
    };
    
    // Menu
    while (true) {
        cout << "\nCommandes:\n"
                  << "a  - Afficher les points et les nuages\n"
                  << "o1 - Afficher l'orthèse avec les textures des points\n"
                  << "o2 - Afficher l'orthèse avec les IDs des points\n"
                  << "f  - Fusionner des points/nuages dans un nouveau nuage (ex: f 0 2 5)\n"
                  << "d  - Deplacer un point (ID)\n"
                  << "s  - Supprimer un point (ID)\n"
                  << "u  - Annuler la dernière commande (undo)\n"
                  << "r  - Réappliquer la dernière commande annulée (redo)\n"
                  << "c1 - Créer les surfaces selon l'ordre des IDs\n"
                  << "c2 - Créer les surfaces selon la distance minimale\n"
                  << "q  - Quitter\n> ";
        
        if (!getline(cin, cmd)) break; // Fin de fichier ou erreur

        if (cmd == "q") break;

        if (cmd == "a") {
            cout << "Liste:\n";
            for (auto p : controleur.getPoints()) {
                cout << p->getId() << ": (" << p->getX() << "," << p->getY() << ")  textures: '" << controleur.getTextures(p) << "'\n";
            }
            for (auto n : controleur.getNuages()) {
                cout << n->getId() << ": Nuage '" << n->getTexture() << "' contient les éléments: ";
                vector<int> ptIds;
                vector<int> nuageIds;
                n->listerElements(ptIds, nuageIds);
                bool premier = true;
                for (int pid : ptIds) {
                    if (!premier) cout << " ";
                    cout << pid;
                    premier = false;
                }
                for (int nid : nuageIds) {
                    if (!premier) cout << " ";
                    cout << nid;
                    premier = false;
                }
                cout << "\n";
            }
        }
        else if (cmd == "o1") {
            AfficheurTexture afficheur;
            afficheur.afficher(controleur, controleur.getStrategie());
        }
        else if (cmd == "o2") {
            AfficheurID afficheur;
            afficheur.afficher(controleur, controleur.getStrategie());
        }
        else if (cmd == "f") {
            cout << "IDs des points/nuages à fusionner (ex: 0 2 5): ";
            vector<int> ids = lireIds();
            if (!ids.empty()) {
                char tex = (textureIndex < texturesDisponibles.size()) ? texturesDisponibles[textureIndex++] : '?';
                CommandeFusionner cmdFusion(controleur, ids, tex);
                cmdFusion.executer();
            }
        }
        else if (cmd == "d") {
            cout << "ID du point à déplacer: ";
            int id;
            if (cin >> id) {
                cout << "Nouvelle position (x y): ";
                int x, y;
                if (cin >> x >> y) {
                    // Vider le buffer après la lecture de x y
                    string dummy; getline(cin, dummy); 
                    
                    auto commande = make_unique<CommandeDeplacer>(controleur, id, x, y);
                    executerAvecHistorique(std::move(commande));
                } else {
                     cin.clear(); 
                     string dummy; getline(cin, dummy);
                }
            } else {
                 cin.clear(); 
                 string dummy; getline(cin, dummy);
            }
        }
        else if (cmd == "s") {
            cout << "ID du point à supprimer: ";
            int id;
            if (cin >> id) {
                string dummy; getline(cin, dummy); // Vider buffer
                auto commande = make_unique<CommandeSupprimer>(controleur, id);
                executerAvecHistorique(std::move(commande));
            } else {
                 cin.clear(); 
                 string dummy; getline(cin, dummy);
            }
        }
        else if (cmd == "u") {
            if (!pileUndo.empty()) {
                auto commande = std::move(pileUndo.back());
                pileUndo.pop_back();
                commande->annuler();
                pileRedo.push_back(std::move(commande));
            } else {
                cout << "Aucune commande à annuler.\n";
            }
        }
        else if (cmd == "r") {
            if (!pileRedo.empty()) {
                auto commande = std::move(pileRedo.back());
                pileRedo.pop_back();
                if (commande->executer()) {
                    pileUndo.push_back(std::move(commande));
                } else {
                    cout << "Impossible de réappliquer la commande.\n";
                }
            } else {
                cout << "Aucune commande à réappliquer.\n";
            }
        }
        else if (cmd == "c1") {
            controleur.setStrategie(new StrategieOrdreID());
        }
        else if (cmd == "c2") {
            controleur.setStrategie(new StrategieDistance());
        }
        else {
            cout << "Commande inconnue.\n";
        }
    }

    return 0;
}
