#pragma once
#include<string>
#include<vector>

class FallbackFacts
{
	std::vector<std::string> facts_;
public:
	FallbackFacts();
	std::vector<std::string> GetFacts();
};

