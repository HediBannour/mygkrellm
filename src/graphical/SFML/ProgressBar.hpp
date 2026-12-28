/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/


#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class ProgressBar {
    public:
        ProgressBar(float x, float y);
        ~ProgressBar();

        void update(float percentage);
        void draw(sf::RenderWindow& window);
    private:
        sf::RectangleShape background;
        sf::RectangleShape fill;
        float maxWidth;
};
