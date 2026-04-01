#include "FactManager.h"
#include "FallbackFacts.h"
#include <string>
#include <vector>
#include <random>
#include <iostream>
#include <memory>

FactManager::FactManager() {
	InitializeFacts();
	InitializeRandomGenerator();
}

const std::string& FactManager::GetRandomFact() const
{
	int randomIndex = (*distribution_)(*generator_);
	return facts_[randomIndex];
}

void FactManager::InitializeFacts()
{
	facts_ = FallbackFacts().GetFacts();
}

void FactManager::InitializeRandomGenerator()
{
	generator_ = std::make_unique<std::mt19937>(rd_());
	distribution_ = std::make_unique<std::uniform_int_distribution<>>(0, facts_.size() - 1);
}

