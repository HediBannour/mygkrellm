/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** SFML
*/

#include "SFML.hpp"

Krell::SFML::SFML() : _window(sf::VideoMode(980, 1080), "MyGKrellm"),
_info(),
_bg("src/graphical/SFML/asset/background.png", 15, 0, 1.9, 1.9),
_time(_info.getDateTime(), 140 , 580),
_ramBar(80, 850),
_batBar(580, 625)
{
    std::string network = _info.getNetworkLine();

    _texts.push_back(std::make_unique<Text>("My GKrellm", 250, 50, sf::Color::White, 40));
    _texts.push_back(std::make_unique<Text>("System Info :", 80, 305, sf::Color::White, 25));
    _texts.push_back(std::make_unique<Text>("Hostname : " + _info.getHostname(), 80, 380));
    _texts.push_back(std::make_unique<Text>("Username : " + _info.getUsername(), 80, 420));
    _texts.push_back(std::make_unique<Text>("Op. Sys. : " + _info.getOSInfo(), 80, 460));
    _texts.push_back(std::make_unique<Text>("Kernel: " + _info.getKernelVersion(), 80, 500));
    _texts.push_back(std::make_unique<Text>("RAM Info :", 80, 695, sf::Color::White, 25));
    _texts.push_back(std::make_unique<Text>("RAM Usage : " + _info.getRAMUsage_used() + " / " + _info.getRAMTotal(), 80 , 790));
    _texts.push_back(std::make_unique<Text>(_info.getRAMUsagePercent(), 210, 820));
    _texts.push_back(std::make_unique<Text>("CPU Info :", 580, 305, sf::Color::White, 25));
    _texts.push_back(std::make_unique<Text>(_info.getCPUModel(), 600, 395, sf::Color::White, 11));
    _texts.push_back(std::make_unique<Text>("CPU Model :", 580, 370));
    _texts.push_back(std::make_unique<Text>("CPU Frequency : " + _info.getCPUFrequency(), 580, 420));
    _texts.push_back(std::make_unique<Text>("CPU Activity : " + _info.getCPUActivity(), 580, 450));
    _texts.push_back(std::make_unique<Text>("Cores : " + std::to_string(_info.getCoreCount()), 580, 480));
    _texts.push_back(std::make_unique<Text>("Battery Info :", 580, 530, sf::Color::White, 25));
    _texts.push_back(std::make_unique<Text>("Battery Status : " + _info.getBatteryStatus(), 580, 570));
    _texts.push_back(std::make_unique<Text>(_info.getBatteryPercentage(), 700, 595));
    _texts.push_back(std::make_unique<Text>("Network Info :", 580, 650, sf::Color::White, 25));
    _texts.push_back(std::make_unique<Text>("IP Address : " + _info.getIPAddress(), 580, 680));
    _texts.push_back(std::make_unique<Text>(_info.getInterfaceName(network), 580, 700, 15));
    _texts.push_back(std::make_unique<Text>("Receive : ", 580, 720, 14));
    _texts.push_back(std::make_unique<Text>(_info.getReceiveBytes(network), 580, 740, 13));
    _texts.push_back(std::make_unique<Text>(_info.getReceivePackets(network), 580, 760, 13));
    _texts.push_back(std::make_unique<Text>(_info.getReceiveErrors(network), 580, 780, 13));
    _texts.push_back(std::make_unique<Text>(_info.getReceiveDrops(network), 580, 800, 13));
    _texts.push_back(std::make_unique<Text>("Transmit : ", 580, 820, 14));
    _texts.push_back(std::make_unique<Text>(_info.getTransmitBytes(network), 580, 840, 13));
    _texts.push_back(std::make_unique<Text>(_info.getTransmitPackets(network), 580, 860, 13));
    _texts.push_back(std::make_unique<Text>(_info.getTransmitErrors(network), 580, 880, 13));
    _texts.push_back(std::make_unique<Text>(_info.getTransmitDrops(network), 580, 900, 13));
}

Krell::SFML::~SFML()
{}

Krell::DisplayType Krell::SFML::run()
{
    while (_window.isOpen()) {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                return Krell::DisplayType::ERROR;
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q)
                return Krell::DisplayType::ERROR;
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::N)
                return Krell::DisplayType::NCURSES;
        }
        _window.clear(sf::Color::Black);
        draw();
        _time.setText(_info.getDateTime());
        _ramBar.update(_info.getRAMUsagePercent2());
        _batBar.update(std::atof(_info.getBatteryPercentage().c_str()));
        _window.display();
    }
    return Krell::DisplayType::NCURSES;
}

void Krell::SFML::draw()
{
    _bg.draw(_window);
    _time.draw(_window);
    _ramBar.draw(_window);
    _batBar.draw(_window);
    for (auto &text : _texts)
        text->draw(_window);
}
