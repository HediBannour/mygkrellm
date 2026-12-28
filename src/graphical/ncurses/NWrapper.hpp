/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** NWrapper
*/

#ifndef NWRAPPER_HPP_
    #define NWRAPPER_HPP_

    #include <ncurses.h>
    #include <string>

class NWrapper {
    public:
        NWrapper();
        ~NWrapper();

        void init();
        void end();
        void refresh(WINDOW *w);
        void print(WINDOW *w, int y, int x, std::string str);
        void createBox(WINDOW *w);
        void clear(WINDOW *w);
        WINDOW* createWindow(int height, int width, int starty, int startx);
        void destroyWindow(WINDOW* w);
        void resize(WINDOW* w, int height, int width);
        void update();

    protected:
    private:
};

#endif /* !NWRAPPER_HPP_ */
