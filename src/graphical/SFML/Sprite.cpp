/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/

#include "Sprite.hpp"

Krell::Sprite::Sprite(const std::string &imagePath, int x, int y, float scaleX, float scaleY)
{
    _texture.loadFromFile(imagePath);
    _sprite.setTexture(_texture);
    _sprite.setScale(scaleX, scaleY);
    _sprite.setPosition(x, y);
}

Krell::Sprite::~Sprite()
{}

void Krell::Sprite::draw(sf::RenderWindow &window)
{
    window.draw(_sprite);
}