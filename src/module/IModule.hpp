/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Day 08
*/

#pragma once
#include <string>

class IModule
{
public:
	virtual ~IModule() = default;

	virtual std::string getHostname()=0;
	virtual std::string getUsername()=0;
	virtual std::string getKernelVersion() = 0;
	virtual std::string getOSInfo() = 0;
	virtual std::string getDateTime() = 0;
	virtual std::string getCPUModel() =0;
	virtual int getCoreCount() = 0;
	virtual std::string getRAMUsage_avail() = 0;
	virtual std::string getRAMUsage_used() = 0;
	virtual std::string getCPUFrequency() = 0;
	virtual std::string getCPUActivity() = 0;
	virtual std::string getRAMUsagePercent() = 0;
	virtual int getRAMUsagePercent2() = 0; 
	virtual std::string getRAMTotal() = 0;
	virtual std::string getRAMFree() = 0;
	virtual std::string getBatteryPercentage() = 0;
	virtual std::string getBatteryStatus() = 0;
	virtual std::string getNetworkLine() = 0;
	virtual std::string getInterfaceName(const std::string& line) = 0;
	virtual std::string getReceiveBytes(const std::string& line) = 0;
	virtual std::string getReceivePackets(const std::string& line) = 0;
	virtual std::string getReceiveErrors(const std::string& line)= 0;
	virtual std::string getReceiveDrops(const std::string& line) =0;
	virtual std::string getTransmitBytes(const std::string& line) =0;
	virtual std::string getTransmitPackets(const std::string& line) =0;
	virtual std::string getTransmitErrors(const std::string& line) =0;
	virtual std::string getTransmitDrops(const std::string& line) =0;
	virtual std::string getIPAddress() = 0;

};
