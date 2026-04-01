#pragma once
#include <vector>
#include <string>
#include <random>
#include <memory>

class FactManager
{
	std::vector<std::string> facts_;
	std::random_device rd_;
	std::unique_ptr<std::mt19937> generator_;
	std::unique_ptr<std::uniform_int_distribution<>> distribution_;
public:
	FactManager();
	const std::string& GetRandomFact() const;
private:
	void InitializeFacts();
	void InitializeRandomGenerator();
	
};

