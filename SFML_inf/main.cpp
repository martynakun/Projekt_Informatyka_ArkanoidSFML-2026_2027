#include <SFML/Graphics.hpp>
#include <iostream>
#include <array> 
#include "Stone.h"
#include "Gra.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Menu.h"
#include "Gamestate.h"
#include <fstream>
#define HEIGHT 600.f


int main() {
    enum class GameState
    {
        Menu,Playing,Load,Scores,Exiting
    };
    sf::RenderWindow window(sf::VideoMode(800,600),"Arkanoid");
    sf::Image icon;
    sf::Time dt;
    sf::Text x;
    sf::Text ins;
    sf::Font czcionka;
    czcionka.loadFromFile("GILSANUB.ttf");
    x.setFont(czcionka);
    ins.setFont(czcionka);
    x.setFillColor(sf::Color::Cyan);
    x.setString("Koniec gry!");
    x.setPosition(300,300);
    ins.setFillColor(sf::Color::White);
    ins.setCharacterSize(14);
    ins.setString("            Instrukcja \n 1. Poruszaj paletka uzywajac \n           <- i -> lub A i D\n 2. Aby zapisac stan gry wcisnij P \n 3. Aby wrocic do Menu nacisnij Esc \n Sprobuj zbic jak najwiecej klockow\n");
    ins.setPosition(440,420);

    if (icon.loadFromFile("load1.png"))
    {
        window.setIcon(
            icon.getSize().x,
            icon.getSize().y,
            icon.getPixelsPtr()
        );
    }
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    game.reset();
    GameState currentState = GameState::Menu;

    sf::Event event;
    while (window.isOpen())
    {
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (currentState == GameState::Menu)
            {
                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::Up|| event.key.code == sf::Keyboard::W)
                    {
                        menu.przesunG();
                    }

                    if (event.key.code == sf::Keyboard::Down|| event.key.code == sf::Keyboard::S)
                    {
                        menu.przesunD();
                    }

                    if (event.key.code == sf::Keyboard::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            currentState = GameState::Playing;
                        }

                        if (menu.getSelectedItem() == 1)
                        {
                            currentState = GameState::Load;
                        }

                        if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameState::Scores;
                        }

                        if (menu.getSelectedItem() == 3)
                        {
                            window.close();
                        }
                    }
                }
            }
            if (currentState == GameState::Load) {
                game.loadGame();
                currentState = GameState::Playing;
            }
            if (currentState == GameState::Playing || currentState == GameState::Scores)
            {
                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::P) {
                        game.saveGame();
                    }
                    if (event.key.code == sf::Keyboard::Escape)
                    {
                        currentState = GameState::Menu;
                        game.reset();
                    }
                }
                if (game.getPilka().getY() - game.getPilka().getRadius() > HEIGHT) {
                    window.clear();
                    window.draw(x);
                    window.display();
                    sf::sleep(sf::seconds(2.0f));
                    window.clear();
                    currentState = GameState::Menu;
                    game.reset();
                }
            }
        }
        // update
        if (currentState == GameState::Playing)
        {
            game.update(dt);
        }
        // render
        window.clear();
        if (currentState == GameState::Menu)
        {
            menu.draw(window);
            window.draw(ins);
        }
        else if (currentState == GameState::Playing)
        {
            game.render(window);
        }

        window.display();
    }
    return 0;
}

