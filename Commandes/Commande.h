#pragma once

class Commande {
public:
    virtual ~Commande() {}
    virtual void executer() = 0;
    virtual void annuler() {} 
};


