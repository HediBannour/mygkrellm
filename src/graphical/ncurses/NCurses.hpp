/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** NCurses
*/

#ifndef NCURSES_HPP_
    #define NCURSES_HPP_

    #include "../../module/Systeme_info.hpp"
    #include "../IDisplay.hpp"
    #include "NWrapper.hpp"

namespace Krell {

    class NCurses : public IDisplay {
        public:
            NCurses();
            ~NCurses();

            Krell::DisplayType run() override;
            void initializeWindows();
            void updateWindows();
            void cleanup();

            void updateSystemWindow();
            void updateCPUWindow();
            void updateRAMWindow();
            void updateNetworkWindow();
            void updateBatteryWindow();

        protected:
        private:
            WINDOW* _win;
            WINDOW* _wsys;
            WINDOW* _wcpu;
            WINDOW* _wram;
            WINDOW* _wnet;
            WINDOW* _wbat;

            Systeme_info _sys;
            NWrapper _wrap;
    };

}

#endif /* !NCURSES_HPP_ */
