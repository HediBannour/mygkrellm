/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML - Text
*/

#include "Text.hpp"

Krell::Text::Text(std::string content, int x, int y)
{
    _font.loadFromFile("src/graphical/SFML/asset/DejaVuSans.ttf");
    _text.setFont(_font);
    _text.setString(content);
    _text.setCharacterSize(18);
    _text.setFillColor(sf::Color::White);
    _text.setPosition(x, y);
}

Krell::Text::Text(std::string content, int x, int y, sf::Color color, int size)
{
    _font.loadFromFile("src/graphical/SFML/asset/DejaVuSans.ttf");
    _text.setFont(_font);
    _text.setString(content);
    _text.setCharacterSize(size);
    _text.setFillColor(color);
    _text.setStyle(sf::Text::Bold);
    _text.setPosition(x, y);
}

Krell::Text::Text(std::string content, int x, int y, int size)
{
    _font.loadFromFile("src/graphical/SFML/asset/DejaVuSans.ttf");
    _text.setFont(_font);
    _text.setString(content);
    _text.setCharacterSize(size);
    _text.setFillColor(sf::Color::White);
    _text.setPosition(x, y);
}

Krell::Text::~Text()
{}

void Krell::Text::draw(sf::RenderWindow &window)
{
    window.draw(_text);
}

void Krell::Text::setText(std::string content)
{
    _text.setString(content);
}
