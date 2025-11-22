#pragma once

class Point {
private:
    int id;
    int x;
    int y;
    // Texture retiree car elle depend des nuages

public:
    Point(int id, int x, int y) 
        : id(id), x(x), y(y) {}

    int getId() const { return id; }
    int getX() const { return x; }
    int getY() const { return y; }

    void setPosition(int newX, int newY) {
        x = newX;
        y = newY;
    }
};
