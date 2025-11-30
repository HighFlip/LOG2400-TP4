#pragma once

class Commande {
public:
    virtual ~Commande() = default;
    virtual bool executer() = 0;
    virtual void annuler() = 0;
};
