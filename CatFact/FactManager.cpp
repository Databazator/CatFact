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

std::string FactManager::GetRandomFact(const std::string& setName)
{
	std::uniform_int_distribution<>* distribution = GetSetDistribution(setName);
	if (distribution == nullptr)
	{
		// static log failure
		return std::string{};
	}
	if (!generator_)
	{
		return std::string{};
	}
	int randomIndex = (*distribution)(*generator_);

	auto it = factSets_.find(setName);
	if (it != factSets_.end())
	{
		auto &set = it->second;
		if (!set.empty() && randomIndex >= 0 && static_cast<size_t>(randomIndex) < set.size())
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
	generator_ = std::make_unique<std::mt19937>(rd_());
	distributions_ = std::unordered_map<std::string, std::unique_ptr<std::uniform_int_distribution<>>>{};

	InitializeSetRandomDistributions();
}

void FactManager::InitializeSetRandomDistributions()
{
	distributions_.clear();
	// factSets must be loaded at this point
	for (const std::pair<std::string, std::vector<std::string>> & set : factSets_)
	{
		if (!set.second.empty())
		{
			distributions_[set.first] = std::make_unique<std::uniform_int_distribution<>>(0, static_cast<int>(set.second.size() - 1));
		}
	}
}

std::uniform_int_distribution<>* FactManager::GetSetDistribution(const std::string& setName)
{
	if (distributions_.count(setName))
	{
		return distributions_[setName].get();
	}
	else
	{
		return nullptr;
	}
}

bool FactManager::LoadFacts()
{
	factSets_.clear();
	setNames_.clear();

	bool loadSuccessful = LoadFileFacts(); // load facts from directory

	if (!loadSuccessful) // if that fails, load fallback facts
	{
		LoadFallbackFacts();
	}

	InitializeSetRandomDistributions();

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

bool FactManager::LoadFileFacts()
{
	std::vector<fs::path> files {};

	// ---------------------------------------------------------
	// find fact files

	fs::path factsPath = fs::current_path() / "Facts";
	if (fs::exists(factsPath) && fs::is_directory(factsPath))
	{
		for (const auto& file : fs::directory_iterator(factsPath))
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
	for (auto filePath : files)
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

void FactManager::LoadFallbackFacts()
{
	factSets_["DefaultFacts"] = FallbackFacts().GetFacts();
	setNames_.push_back("DefaultFacts");
}
