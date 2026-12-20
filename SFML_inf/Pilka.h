#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Game.h"
#include <iostream>

class Pilka {
    sf::CircleShape shape;
    float x, y;
    float Vx, Vy;
    float radius;
public:
    Pilka(float sx, float sy, float sVx, float sVy, float sr)
    {
        x = sx;
        y = sy;
        Vx = sVx;
        Vy = sVy;
        radius = sr;
        shape.setRadius(radius);
        shape.setOrigin(radius, radius);
        shape.setPosition(x, y);
        shape.setFillColor(sf::Color::White);
    }
    void move() {
        x = x + Vx;
        y = y + Vy;
        shape.setPosition(x, y);
    };
    void bounceX() { Vx = -Vx; };
    void bounceY() { Vy = -Vy; };
    void collideWalls(float width, float height) {
        if (x - radius <= 0 || x + radius >= width) {
            Pilka::bounceX();
            std::cout << "HIT LEFT/RIGHT WALL\n";
        }
        if (y - radius <= 0) {
            Pilka::bounceY();
            std::cout << "HIT UP WALL\n";
        }
    };
    bool collidePaddle(Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();
        if (x >= palX - palW / 2 && x <= palX + palW / 2 && (y + radius) >= (palY - palH / 2) && (y - radius) < (palY - palH / 2)) {
            Vy = -std::abs(Vy);
            y = (palY - palH / 2) - radius;
            return true;
        }
        return false;
    };
    void reset(sf::Vector2f pos,sf::Vector2f V) {
        x = pos.x;
        y = pos.y;
        Vx = V.x;
        Vy = V.y;
        shape.setPosition(x, y);
    }
    float getX() { return x; };
    float getY() { return y; };
    float getVx() { return Vy; };
    float getVy() { return Vx; };
    float getRadius() { return radius; };
    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }
    sf::FloatRect getBounds()
    {
        return shape.getGlobalBounds();
    }
};