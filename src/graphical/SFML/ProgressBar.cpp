/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/

#include "ProgressBar.hpp"

ProgressBar::ProgressBar(float x, float y) {
    background.setSize(sf::Vector2f(310, 10));
    background.setPosition(x, y);
    background.setFillColor(sf::Color::Red);
    background.setOutlineThickness(1);
    background.setOutlineColor(sf::Color::Black);
    maxWidth = 310;
    fill.setSize(sf::Vector2f(0, 10));
    fill.setPosition(x, y);
    fill.setFillColor(sf::Color::Blue);
}

ProgressBar::~ProgressBar()
{}

void ProgressBar::update(float percentage) {
    float newWidth;
    if (percentage < 0)
        percentage = 0;
    if (percentage > 100)
        percentage = 100;
    newWidth = (maxWidth * percentage) / 100;
    fill.setSize(sf::Vector2f(newWidth, fill.getSize().y));
}

void ProgressBar::draw(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(fill);
}
