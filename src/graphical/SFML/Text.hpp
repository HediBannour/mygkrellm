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

    class Text  {
        public:
            Text(std::string content, int x, int y);
            Text(std::string content, int x, int y, sf::Color color, int size);
            Text(std::string content, int x, int y, int size);
            ~Text();
            void draw(sf::RenderWindow &window);
            void setText(std::string content);

        protected:
        private:
            sf::Text _text;
            sf::Font _font;
    };

}
