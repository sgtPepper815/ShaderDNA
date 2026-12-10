#include <algorithm>
#include <ctime>
#include <utility>
#include <vector>
#include <cstdlib>

#include "Genome.h"
#include "DNA.h"

static float randomFloat(float min, float max)
{
	return min + (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)) * (max - min);
}

static float randomFloat(GeneRange range)
{
	return randomFloat(range.min, range.max);
}

void Genome::generateDNAPopulation(int populationSize, std::vector<DNA>* population)
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	for(int i = 0; i < populationSize; i++)
	{ 
		DNA dna;
		dna.frequency = randomFloat(frequencyRange);
		dna.distortion = randomFloat(distortionRange);
		dna.speed = randomFloat(speedRange);
		dna.colorA = glm::vec3(randomFloat(colorRange),
			randomFloat(colorRange),
			randomFloat(colorRange));
		dna.colorB = glm::vec3(randomFloat(colorRange),
			randomFloat(colorRange),
			randomFloat(colorRange));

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
				const float offset = randomFloat(-1.0f, 1.0f);
				gene = std::clamp(gene + offset * mutationStrength * (max - min), min, max);
			}
		};

	mutate(child.frequency, frequencyRange.min, frequencyRange.max);
	mutate(child.distortion, distortionRange.min, distortionRange.max);
	mutate(child.speed, speedRange.min, speedRange.max);

	mutate(child.colorA.r, colorRange.min, colorRange.max);
	mutate(child.colorA.g, colorRange.min, colorRange.max);
	mutate(child.colorA.b, colorRange.min, colorRange.max);
	mutate(child.colorB.r, colorRange.min, colorRange.max);
	mutate(child.colorB.g, colorRange.min, colorRange.max);
	mutate(child.colorB.b, colorRange.min, colorRange.max);
	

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
