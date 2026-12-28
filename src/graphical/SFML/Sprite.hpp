/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace Krell {

    class Sprite  {
        public:
            Sprite(const std::string &imagePath, int x, int y, float scaleX, float scaleY);
            ~Sprite();
            void draw(sf::RenderWindow &window);

        protected:
        private:
            sf::Texture _texture;
            sf::Sprite _sprite;
    };

}