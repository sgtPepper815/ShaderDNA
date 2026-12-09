#pragma once
#include <vector>

#include "DNA.h"

constexpr int POPULATION_SIZE = 6;

struct Evolution
{
	std::vector<DNA> population;
	DNA child;
	int generation = 1;

	float mutationRate = 0.35f;     // chance per gene to mutate (0.0 - 1.0)
	float mutationStrength = 0.15f; // max. shift as a fraction of the gene's range (0.15 = 15 %)
};

class Genome
{
public:
	static void generateDNAPopulation(int populationSize, std::vector<DNA>* population);
	static DNA createChild(std::vector<DNA> *population, float mutationRate, float mutationStrength);

	// creates the first population and its child
	static void startEvolution(Evolution& evolution);

	// the current child becomes the first parent, the other parents are
	// bred from the old population, then a new child is created
	static void advanceGeneration(Evolution& evolution);
};
