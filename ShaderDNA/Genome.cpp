#include <algorithm>
#include <ctime>
#include <utility>
#include <vector>
#include <cstdlib>

#include "Genome.h"
#include "DNA.h"


void Genome::generateDNAPopulation(int populationSize, std::vector<DNA>* population)
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	for(int i = 0; i < populationSize; i++)
	{ 
		DNA dna;
		dna.frequency = 6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
		dna.distortion = 0.5f + static_cast<float>(rand()) / RAND_MAX * 3.0f;
		dna.speed = static_cast<float>(rand()) / RAND_MAX * 7.0f;
		dna.colorA = glm::vec3(static_cast<float>(rand()) / static_cast<float>(RAND_MAX),
			static_cast<float>(rand()) / static_cast<float>(RAND_MAX),
			static_cast<float>(rand()) / static_cast<float>(RAND_MAX));
		dna.colorB = glm::vec3(static_cast<float>(rand()) / static_cast<float>(RAND_MAX),
			static_cast<float>(rand()) / static_cast<float>(RAND_MAX),
			static_cast<float>(rand()) / static_cast<float>(RAND_MAX));

		population->push_back(dna);
	}


}

DNA Genome::createChild(std::vector<DNA>* population, float mutationRate, float mutationStrength)
{
	constexpr int num_values = 5;
	int values[num_values];
	DNA child;

	// crossover: randomly select attributes from the population to create a child DNA
	// choose for each attribute a random parent attribute from the population
	for (int& value : values)
	{
		value = rand() % static_cast<int>(population->size());
	}

	child.frequency = population->at(values[0]).frequency;
	child.distortion = population->at(values[1]).distortion;
	child.speed = population->at(values[2]).speed;
	child.colorA = population->at(values[3]).colorA;
	child.colorB = population->at(values[4]).colorB;

	// mutation
	auto mutate = [&](float& gene, float min, float max)
		{
			if (static_cast<double>(rand()) / (static_cast<double>(RAND_MAX) + 1.0) < mutationRate)
			{
				const float offset = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 2.0f - 1.0f;
				gene = std::clamp(gene + offset * mutationStrength * (max - min), min, max);
			}
		};

	mutate(child.frequency, 6.0f, 18.0f);
	mutate(child.distortion, 0.5f, 3.5f);
	mutate(child.speed, 0.0f, 7.0f);

	mutate(child.colorA.r, 0.0f, 1.0f);
	mutate(child.colorA.g, 0.0f, 1.0f);
	mutate(child.colorA.b, 0.0f, 1.0f);
	mutate(child.colorB.r, 0.0f, 1.0f);
	mutate(child.colorB.g, 0.0f, 1.0f);
	mutate(child.colorB.b, 0.0f, 1.0f);
	

	return child;

}

void Genome::startEvolution(Evolution& evolution)
{
	evolution.population.clear();
	generateDNAPopulation(POPULATION_SIZE, &evolution.population);

	evolution.child = createChild(&evolution.population,
		evolution.mutationRate, evolution.mutationStrength);
	evolution.generation = 1;
}

void Genome::advanceGeneration(Evolution& evolution)
{
	std::vector<DNA> breeders;
	for (int i = 0; i < POPULATION_SIZE; i++)
	{
		if (evolution.parentSelected[i])
		{
			breeders.push_back(evolution.population[i]);
		}
	}
	if (evolution.childSelected)
	{
		breeders.push_back(evolution.child);
	}

	std::vector<DNA> next;
	next.reserve(POPULATION_SIZE);

	if (breeders.empty())
	{
		breeders = evolution.population;
		next.push_back(evolution.child);
	}

	while (next.size() < POPULATION_SIZE)
	{
		next.push_back(createChild(&breeders,
			evolution.mutationRate, evolution.mutationStrength));
	}

	evolution.population = std::move(next);
	evolution.child = createChild(&evolution.population,
		evolution.mutationRate, evolution.mutationStrength);
	evolution.parentSelected.fill(false);
	evolution.childSelected = false;
	++evolution.generation;
}
