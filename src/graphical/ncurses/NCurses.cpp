/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** NCurses
*/

#include "NCurses.hpp"

Krell::NCurses::NCurses()
{
    _wrap.init();
    initializeWindows();
}

Krell::NCurses::~NCurses()
{
    cleanup();
}

void Krell::NCurses::initializeWindows()
{
    int rows;
    int cols;
    getmaxyx(stdscr, rows, cols);

    _win = _wrap.createWindow(rows - 2, cols - 2, 1, 1);
    _wsys = _wrap.createWindow(7, cols - 8, 3, 4);
    _wcpu = _wrap.createWindow(6, cols - 8, 10, 4);
    _wram = _wrap.createWindow(6, cols - 8, 16, 4);
    _wnet = _wrap.createWindow(12, cols - 8, 22, 4);
    _wbat = _wrap.createWindow(4, cols - 8, 34, 4);
}

void Krell::NCurses::updateWindows()
{
    int height;
    int width;
    getmaxyx(stdscr, height, width);

    _wrap.clear(_win);
    _wrap.createBox(_win);
    _wrap.resize(_win, height - 2, width - 2);
    _wrap.print(_win, 0, 10, "| GKrellM |");
    _wrap.print(_win, 0, getmaxx(_win) - 20, "| q to quit |");

    updateSystemWindow();
    updateCPUWindow();
    updateRAMWindow();
    updateNetworkWindow();
    updateBatteryWindow();

    _wrap.refresh(_win);
    _wrap.refresh(_wsys);
    _wrap.refresh(_wcpu);
    _wrap.refresh(_wram);
    _wrap.refresh(_wnet);
    _wrap.refresh(_wbat);
    _wrap.update();
}

void Krell::NCurses::updateSystemWindow()
{
    _wrap.clear(_wsys);
    _wrap.createBox(_wsys);
    _wrap.print(_wsys, 0, 8, "| System Info |");
    _wrap.print(_wsys, 1, 2, "Username: " + _sys.getUsername());
    _wrap.print(_wsys, 2, 2, "Machine Name: " + _sys.getHostname());
    _wrap.print(_wsys, 3, 2, "OS: " + _sys.getOSInfo());
    _wrap.print(_wsys, 4, 2, "Kernel: " + _sys.getKernelVersion());
    _wrap.print(_wsys, 5, getmaxx(_wsys) - 28, _sys.getDateTime());
}

void Krell::NCurses::updateCPUWindow()
{
    _wrap.clear(_wcpu);
    _wrap.createBox(_wcpu);
    _wrap.print(_wcpu, 0, 8, "| CPU Info |");
    _wrap.print(_wcpu, 1, 2, "Model: " + _sys.getCPUModel());
    _wrap.print(_wcpu, 2, 2, "Cores: " + std::to_string(_sys.getCoreCount()));
    _wrap.print(_wcpu, 3, 2, "Frequency: " + _sys.getCPUFrequency());
    _wrap.print(_wcpu, 4, 2, "Activity: " + _sys.getCPUActivity());
}

void Krell::NCurses::updateRAMWindow()
{
    _wrap.clear(_wram);
    _wrap.createBox(_wram);
    _wrap.print(_wram, 0, 8, "| RAM Info |");
    _wrap.print(_wram, 1, 2, "Total: " + _sys.getRAMTotal());
    _wrap.print(_wram, 2, 2, "Used: " + _sys.getRAMUsage_used());
    _wrap.print(_wram, 3, 2, "Available: " + _sys.getRAMUsage_avail());
    _wrap.print(_wram, 4, 2, "Usage: " + _sys.getRAMUsagePercent());
}

void Krell::NCurses::updateNetworkWindow()
{
    _wrap.clear(_wnet);
    _wrap.createBox(_wnet);
    _wrap.print(_wnet, 0, 8, "| Network Info |");

    std::string netInfoLine = _sys.getNetworkLine();
    _wrap.print(_wnet, 1, 2, "Interface: " + _sys.getInterfaceName(netInfoLine));
    _wrap.print(_wnet, 2, 2, "IP Address: " + _sys.getIPAddress());
    _wrap.print(_wnet, 3, 2, "Received: " + _sys.getReceiveBytes(netInfoLine));
    _wrap.print(_wnet, 4, 2, "Packets: " + _sys.getReceivePackets(netInfoLine));
    _wrap.print(_wnet, 5, 2, "Errors: " + _sys.getReceiveErrors(netInfoLine));
    _wrap.print(_wnet, 6, 2, "Drops: " + _sys.getReceiveDrops(netInfoLine));
    _wrap.print(_wnet, 7, 2, "Transmitted: " + _sys.getTransmitBytes(netInfoLine));
    _wrap.print(_wnet, 8, 2, "Packets: " + _sys.getTransmitPackets(netInfoLine));
    _wrap.print(_wnet, 9, 2, "Errors: " + _sys.getTransmitErrors(netInfoLine));
    _wrap.print(_wnet, 10, 2, "Drops: " + _sys.getTransmitDrops(netInfoLine));
}

void Krell::NCurses::updateBatteryWindow()
{
    _wrap.clear(_wbat);
    _wrap.createBox(_wbat);
    _wrap.print(_wbat, 0, 8, "| Battery Info |");

    _wrap.print(_wbat, 1, 2, "Battery: " + _sys.getBatteryPercentage());
    _wrap.print(_wbat, 2, 2, "Status: " + _sys.getBatteryStatus());
}

Krell::DisplayType Krell::NCurses::run()
{
    int ch;

    while (true) {
        updateWindows();

        ch = getch();
        if (ch == 'q')
            return Krell::DisplayType::ERROR;
        if (ch == 's') {
            _wrap.end();
            return Krell::DisplayType::SFML;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

void Krell::NCurses::cleanup()
{
    _wrap.destroyWindow(_win);
    _wrap.destroyWindow(_wsys);
    _wrap.destroyWindow(_wcpu);
    _wrap.destroyWindow(_wram);
    _wrap.destroyWindow(_wnet);
    _wrap.destroyWindow(_wbat);
    _wrap.end();
}
