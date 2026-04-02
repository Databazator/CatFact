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
	
	std::unique_ptr<std::mt19937> generator_;	
public:
	FactManager();
	std::string GetRandomFact(const std::string& setName);
	bool LoadFacts();
	std::string GetStatusMessage();
	std::vector<std::string>& GetSetNames();
private:
	void InitializeFacts();
	void InitializeRandomGenerator();
	bool ReadFile(std::string path, std::vector<std::string>& lines);
	bool LoadFactSetsFromFiles();
	void LoadFallbackFacts();
};
