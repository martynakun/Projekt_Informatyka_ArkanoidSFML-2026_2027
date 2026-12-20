#pragma once
#include <SFML/Graphics.hpp>
#include <array> 

class Stone : public sf::RectangleShape {
	int m_punktyZycia;
	bool m_jestZniszczony;
	static const std::array<sf::Color, 4> m_colorLUT;
public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) {
		m_punktyZycia = L;
		m_jestZniszczony = false;
		this->setPosition(startPos);
		this->setSize(rozmiar);
		aktualizujKolor();
	}
	void trafienie() {
		m_punktyZycia--;
		if (m_punktyZycia <= 0) {
			m_jestZniszczony = true;
		}
		aktualizujKolor();
	};
	void aktualizujKolor() { this->setFillColor(m_colorLUT[m_punktyZycia]); };
	bool isDestroyed() { return m_jestZniszczony; };
	void draw(sf::RenderTarget& target) {
		if (m_jestZniszczony == false) {
			target.draw(*this);
		}
	}
	int getHP() {
		return m_punktyZycia;
	};
};

inline const std::array<sf::Color, 4> Stone::m_colorLUT{
sf::Color::Transparent, // L = 0
sf::Color::Red,         // L = 1
sf::Color::Yellow,      // L = 2
sf::Color::Blue         // L = 3
};
