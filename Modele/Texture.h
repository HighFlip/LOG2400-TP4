#pragma once
#include <string>

class Texture {
public:
    virtual ~Texture() = default;
    virtual std::string valeur() const = 0;
};

class TextureVide : public Texture {
public:
    std::string valeur() const override { return ""; }
};

class TextureAvecSymbole : public Texture {
public:
    TextureAvecSymbole(Texture* precedente, char symbole)
        : precedente_(precedente), symbole_(symbole) {}

    ~TextureAvecSymbole() override {
        delete precedente_;
    }

    std::string valeur() const override {
        std::string resultat = precedente_->valeur();
        if (resultat.find(symbole_) == std::string::npos) {
            resultat.push_back(symbole_);
        }
        return resultat;
    }

private:
    Texture* precedente_;
    char symbole_;
};

