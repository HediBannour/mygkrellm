/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** IDisplay
*/

#ifndef IDISPLAY_HPP_
    #define IDISPLAY_HPP_

    #include <iostream>

namespace Krell {

        enum class DisplayType {
            NCURSES,
            SFML,
            ERROR
        };

        class IDisplay {
            public:
                virtual ~IDisplay() = default;

                virtual Krell::DisplayType run() = 0;

            protected:
            private:
        };

}

#endif /* !IDISPLAY_HPP_ */
