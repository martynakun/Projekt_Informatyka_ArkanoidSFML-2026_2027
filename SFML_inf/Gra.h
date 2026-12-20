#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Gamestate.h"

class Game {
	float WIDTH;
	float HEIGHT;
	sf::Text text;
	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	int licznik;
	sf::Font m_font;
	sf::Text m_licznik;
public:

	Game() :WIDTH(800.f), HEIGHT(600.f), m_paletka(320.f, 440.f, 100.f, 20.f, 8.f), m_pilka(320.f, 200.f, 4.f, 3.f, 8.f)
	{
		reset();
	};
	void reset() {
		m_paletka.Pozycja(sf::Vector2f(320.f, 440.f));
		m_pilka.reset(sf::Vector2f(320.f, 200.f), sf::Vector2f(4.f, 3.f));
		m_bloki.clear();
		m_font.loadFromFile("GILSANUB.ttf");
		m_licznik.setFont(m_font);
		m_licznik.setFillColor(sf::Color::White);
		m_licznik.setString(std::to_string(getwynik()));
		m_licznik.setPosition(750, 570);
		m_licznik.setCharacterSize(24);
		licznik = 0;
		const int ILOSC_KOLUMN = 7;
		const int ILOSC_WIERSZY = 6;
		const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
		const float ROZMIAR_BLOKU_Y = 15.f;

		for (int y = 1; y <= ILOSC_WIERSZY; y++) {
			for (int x = 1; x <= ILOSC_KOLUMN; x++) {
				float posX = (x - 1) * (ROZMIAR_BLOKU_X + 2.f);
				float posY = (y - 1) * (ROZMIAR_BLOKU_Y + 7.f) + 25.f;
				int L = (y <= 1) ? 3 : (y <= 3) ? 2 : 1;
				m_bloki.emplace_back(
					sf::Vector2f(posX, posY),
					sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
					L
				);
			}
		}
	};
	void bloki_reset() {
		m_bloki.clear();
		const int ILOSC_KOLUMN = 7;
		const int ILOSC_WIERSZY = 6;
		const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
		const float ROZMIAR_BLOKU_Y = 15.f;
		for (int y = 1; y <= ILOSC_WIERSZY; y++) {
			for (int x = 1; x <= ILOSC_KOLUMN; x++) {
				float posX = (x - 1) * (ROZMIAR_BLOKU_X + 2.f);
				float posY = (y - 1) * (ROZMIAR_BLOKU_Y + 7.f) + 25.f;
				int L = (y <= 1) ? 3 : (y <= 3) ? 2 : 1;
				m_bloki.emplace_back(
					sf::Vector2f(posX, posY),
					sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
					L
				);
			}
		}
	}
	void loadGame() {
		Gamestate x;

		if (x.loadFromFile("zapis.txt")) {
			x.apply(m_paletka, m_pilka, m_bloki,licznik);

			std::cout << "Paddle: "
				<< m_paletka.getX() << ", "
				<< m_paletka.getY() << "\n";

			std::cout << "Ball velocity: "
				<< m_pilka.getVx() << ", "
				<< m_pilka.getVy() << "\n";
		}
	};
	void saveGame() {
		Gamestate zapis;
		zapis.capture(m_paletka, m_pilka, m_bloki,licznik);
		zapis.saveToFile("zapis.txt");
		std::cout << "Gra zapisana! :D";
	}
	void update(sf::Time dt) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			m_paletka.moveLeft();
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			m_paletka.moveRight();
		}

		m_paletka.clampToBounds(WIDTH);
		m_pilka.move();
		m_pilka.collideWalls(WIDTH, HEIGHT);
		if (m_pilka.collidePaddle(m_paletka)) { std::cout << "HIT PADDLE\n"; }
	};
	Pilka& getPilka() {
		return m_pilka;
	}
	void render(sf::RenderTarget& target) {
		m_paletka.draw(target);
		m_pilka.draw(target);
		m_licznik.setString(std::to_string(licznik));
		target.draw(m_licznik);

		
		for (int i = 0; i < m_bloki.size(); i++)
		{
			if (m_pilka.getBounds().intersects(
				m_bloki[i].getGlobalBounds()))
			{
				m_pilka.bounceY();
				m_bloki[i].trafienie();
				if (m_bloki[i].isDestroyed()) {
					m_bloki.erase(m_bloki.begin() + i);
					licznik++;

				};
				break;
			}
			m_bloki[i].draw(target);
		}
		if (m_bloki.size() == 0) {
			bloki_reset();
			m_pilka.reset(sf::Vector2f(320.f, 200.f), sf::Vector2f(4.f, 3.f));
		}
	};
	int getwynik() { return licznik; }

};