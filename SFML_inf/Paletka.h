#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include <iostream>
class Paletka {
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;
public:
    Paletka(float sx, float sy, float width, float height, float speed)
    {
        x = sx;
        y = sy;
        szerokosc = width;
        wysokosc = height;
        predkosc = speed;

        shape.setSize({ szerokosc, wysokosc });
        shape.setOrigin(szerokosc / 2, wysokosc / 2);
        shape.setPosition(x, y);
        shape.setFillColor(sf::Color(119, 7, 55));
    }
    void moveLeft() {
        x = x - predkosc;
        shape.setPosition(x, y);
    };
    void moveRight() {
        x = x + predkosc;
        shape.setPosition(x, y);
    };
    void clampToBounds(float width) {
        if (x - szerokosc / 2 <= 0) {
            x = szerokosc / 2;
            shape.setPosition(x, y);
        }
        if (x + szerokosc / 2 >= width) {
            x = width - szerokosc / 2;
            shape.setPosition(x, y);
        }
    };
    void Pozycja(sf::Vector2f poz) {
        x = poz.x;
        y = poz.y;
        shape.setPosition(x, y);
    }
    float getX() { return x; };
    float getY() { return y; };
    float getSzerokosc() { return szerokosc; };
    float getWysokosc() { return wysokosc; };
    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }
};