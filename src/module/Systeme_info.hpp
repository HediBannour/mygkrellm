/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Day 08
*/

#pragma once
#include <string>
#include <iostream>
#include <stdio.h>
#include <ostream>
#include <functional>
#include <unistd.h>
#include <sys/types.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <thread>
#include <sys/sysinfo.h>
#include <vector>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <sstream>
#include <cstring>
#include "IModule.hpp"

class Systeme_info : public IModule
{
public:
	Systeme_info();
	~Systeme_info();

	std::string getHostname() override;
	std::string getUsername() override;
	std::string getKernelVersion() override;
	std::string getOSInfo() override;
	std::string getDateTime() override;

	std::string getCPUModel() override;
	int getCoreCount() override;
	std::string getRAMUsage_avail() override;
	std::string getRAMUsage_used() override;

	std::string getCPUFrequency() override;
	std::string getCPUActivity() override;
	
	std::string getRAMUsagePercent() override;
	int getRAMUsagePercent2() override;
	std::string getRAMTotal() override;
	std::string getRAMFree() override;

	std::string getBatteryPercentage() override;
	std::string getBatteryStatus() override;

	std::string getNetworkLine() override;
	std::string getInterfaceName(const std::string& line) override;
	std::string getReceiveBytes(const std::string& line) override;
	std::string getReceivePackets(const std::string& line) override;
	std::string getReceiveErrors(const std::string& line) override;
	std::string getReceiveDrops(const std::string& line) override;
	std::string getTransmitBytes(const std::string& line) override;
	std::string getTransmitPackets(const std::string& line) override;
	std::string getTransmitErrors(const std::string& line) override;
	std::string getTransmitDrops(const std::string& line) override;
	std::string getIPAddress() override;

};
