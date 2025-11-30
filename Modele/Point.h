#pragma once
#include <string>
#include "Texture.h"

class Point {
private:
    int id;
    int x;
    int y;
    Texture* texture;

public:
    Point(int id, int x, int y) 
        : id(id), x(x), y(y), texture(new TextureVide()) {}

    ~Point() {
        delete texture;
    }

    int getId() const { return id; }
    int getX() const { return x; }
    int getY() const { return y; }
    std::string getTextureString() const { return texture->valeur(); }

    void setPosition(int newX, int newY) {
        x = newX;
        y = newY;
    }

    void ajouterTexture(char symbole) {
        texture = new TextureAvecSymbole(texture, symbole);
    }
};
