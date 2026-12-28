/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/

#ifndef SFML_HPP_
    #define SFML_HPP_

    #include "IDisplay.hpp"
    #include "../module/Systeme_info.hpp"
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>
    #include "SFML/Text.hpp"
    #include "SFML/Sprite.hpp"
    #include "SFML/ProgressBar.hpp"

namespace Krell {

    class SFML : public IDisplay {
        public:
            SFML();
            ~SFML();

            Krell::DisplayType run() override;
            void draw();
        protected:
        private:
            sf::RenderWindow _window;
            Systeme_info _info;
            Sprite _bg;
            std::vector<std::unique_ptr<Text>> _texts;
            Text _time;
            ProgressBar _ramBar;
            ProgressBar _batBar;
    };

}

#endif /* !SFML_HPP_ */
