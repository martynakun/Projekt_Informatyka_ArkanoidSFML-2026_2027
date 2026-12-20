#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include <fstream>

struct BlockData {
    float x, y;
    int hp;
};

class Gamestate {
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int licznik;
public:
    void capture(Paletka& pal, Pilka& pil, std::vector<Stone>& bloki, int wynik) {
        paddlePosition = sf::Vector2f(pal.getX(),pal.getY() );
        ballPosition=sf::Vector2f(pil.getX(),pil.getY());
        ballVelocity = sf::Vector2f(pil.getVx(),pil.getVy());
        licznik = wynik;
        blocks.clear();
        for (int i = 0; i < bloki.size(); ++i) {
            blocks.push_back({
                bloki[i].getPosition().x,
                bloki[i].getPosition().y,
                bloki[i].getHP()
                });
        }
  
    };
    bool saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) return false;
        file << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << ballPosition.x << " " << ballPosition.y << " "<< ballVelocity.x << " " << ballVelocity.y << "\n";
        file << licznik << "\n";
        file << blocks.size() << "\n";
        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";}
        file.close();
        return true;
    };
    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;
        if (file >> paddlePosition.x >> paddlePosition.y) {}
        if (file >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) {}
        file >> licznik;
        int blocksCount;
        file >> blocksCount;

        blocks.clear();
        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp;
            file >> x >> y >> hp;
            blocks.push_back({ x, y, hp });
        }

        file.close();
        return true;
    };
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& wynik) {
        p.Pozycja(paddlePosition);
        b.reset(ballPosition, ballVelocity);
        wynik = licznik;
        stones.clear();
        sf::Vector2f size = stones[0].getSize();
        for (const auto& data : blocks) {
            stones.emplace_back(
                sf::Vector2f(data.x, data.y),
                size,
                data.hp
            );
        }
    }
};