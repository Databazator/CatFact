#pragma once
#include <vector>
#include <string>
#include <random>
#include <memory>
#include <unordered_map>

class FactManager
{
	//bool factsLoaded_;
	//std::string statusMessage_;
	std::unordered_map<std::string, std::vector<std::string >> factSets_;
	std::vector<std::string> setNames_;

	std::random_device rd_;
	std::unique_ptr<std::mt19937> generator_;
	std::unordered_map<std::string, std::unique_ptr<std::uniform_int_distribution<>>> distributions_;
public:
	FactManager();
	std::string GetRandomFact(const std::string& setName);
	bool LoadFacts();
	std::string GetStatusMessage();
	std::vector<std::string>& GetSetNames();
private:
	void InitializeFacts();
	void InitializeRandomGenerator();
	void InitializeSetRandomDistributions();
	std::uniform_int_distribution<>* GetSetDistribution(const std::string& set);
	bool ReadFile(std::string path, std::vector<std::string>& lines);
	bool LoadFileFacts();
	void LoadFallbackFacts();
};
