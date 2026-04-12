#include "FactManager.h"
#include "FallbackFacts.h"
#include <string>
#include <vector>
#include <random>
#include <iostream>
#include <memory>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

const std::string FACTS_FOLDER = "Facts";

FactManager::FactManager() {
	InitializeFacts();
	InitializeRandomGenerator();
}

std::string FactManager::GetStatusMessage()
{
	return std::string{};
}

std::vector<std::string>& FactManager::GetSetNames()
{
	return setNames_;
}

fs::path FactManager::GetFactsPath()
{
	return fs::current_path() / FACTS_FOLDER;
}

std::string FactManager::GetRandomFact(const std::string& setName)
{	
	if (!generator_)
	{
		// static log failure
		return std::string{};
	}	

	auto it = factSets_.find(setName);
	if (it != factSets_.end())
	{
		std::vector<std::string>& set = it->second;

		std::uniform_int_distribution<> distribution (0, set.size() - 1);
		int randomIndex = distribution(*generator_);

		if (!set.empty() && randomIndex >= 0 && randomIndex < set.size())
		{
			return set[randomIndex];
		}
	}
	
	// static log failure
	return std::string{};
}

void FactManager::InitializeFacts()
{
	factSets_ = std::unordered_map<std::string, std::vector<std::string>> {};
	setNames_ = std::vector<std::string>{};

	LoadFacts();
}

void FactManager::InitializeRandomGenerator()
{
	std::random_device rd;
	generator_ = std::make_unique<std::mt19937>(rd());
}

bool FactManager::LoadFacts()
{
	factSets_.clear();
	setNames_.clear();

	// -------------------------------- Use fallback set for now --------------------------------------------
	bool loadSuccessful = LoadFactSetsFromFiles(); // load facts from directory 

	if (!loadSuccessful) // if that fails, load fallback facts
	{
		LoadFallbackFacts();
	}

	return loadSuccessful;
}


bool FactManager::ReadFile(std::string path, std::vector<std::string>& lines)
{
	std::ifstream file(path, std::ifstream::in);
	std::string line;

	while (std::getline(file, line)) {
		if (line.size() >= 2 && line.substr(0, 2) != "//") // ignore comments
		{
			lines.push_back(line);
		}
	}
	if(lines.size() > 0)
		return true;
	return false;
}

bool FactManager::LoadFactSetsFromFiles()
{
	std::vector<fs::path> files {};
	// ---------------------------------------------------------
	// find fact files

	fs::path factsPath = GetFactsPath();
	if (fs::exists(factsPath) && fs::is_directory(factsPath))
	{
		for (const auto file : fs::directory_iterator(factsPath))
		{
			if (file.is_regular_file() && file.path().extension() == ".txt")
			{
				files.push_back(file.path());
			}
		}
	}
	else
	{
		return false;
	}
	// ----------------------------------------------------------
	// load found files
	for (fs::path filePath : files)
	{
		std::vector<std::string> lines{};
		if (ReadFile(filePath.string(), lines))
		{
			std::string name = filePath.stem().string();
			setNames_.push_back(name);
			factSets_[name] = lines;
		}
	}

	if (!files.empty())
		return true;

	return false;
}

void FactManager::LoadFallbackFacts(std::string defaultSetName)
{
	factSets_[defaultSetName] = FallbackFacts().GetFacts();
	setNames_.push_back(defaultSetName);
}
