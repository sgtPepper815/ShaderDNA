#include "Genome.h"

#include "DNA.h"

#include <algorithm>
#include <utility>
#include <vector>

static float randomFloat(float min, float max, std::mt19937& rng)
{
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng);
}

static float randomFloat(GeneRange range, std::mt19937& rng)
{
    return randomFloat(range.min, range.max, rng);
}

static void applyLocks(DNA& dna, const DNA& source, const LockedGenes& lockedGenes)
{
    if (lockedGenes.frequency)
    {
        dna.frequency = source.frequency;
    }
    if (lockedGenes.distortion)
    {
        dna.distortion = source.distortion;
    }
    if (lockedGenes.speed)
    {
        dna.speed = source.speed;
    }
    if (lockedGenes.colorA)
    {
        dna.colorA = source.colorA;
    }
    if (lockedGenes.colorB)
    {
        dna.colorB = source.colorB;
    }
}

void Genome::generateDNAPopulation(int populationSize, std::vector<DNA>* population, std::mt19937& rng)
{
    for (int i = 0; i < populationSize; i++)
    {
        DNA dna;
        dna.frequency = randomFloat(frequencyRange, rng);
        dna.distortion = randomFloat(distortionRange, rng);
        dna.speed = randomFloat(speedRange, rng);
        dna.colorA =
            glm::vec3(randomFloat(colorRange, rng), randomFloat(colorRange, rng), randomFloat(colorRange, rng));
        dna.colorB =
            glm::vec3(randomFloat(colorRange, rng), randomFloat(colorRange, rng), randomFloat(colorRange, rng));

        population->push_back(dna);
    }
}

DNA Genome::createChild(std::vector<DNA>* population, float mutationRate, float mutationStrength, std::mt19937& rng)
{
    constexpr int num_values = 5;
    int values[num_values];
    DNA child;

    // crossover: randomly select attributes from the population to create a child DNA
    // choose for each attribute a random parent attribute from the population
    std::uniform_int_distribution<int> dist(0, static_cast<int>(population->size()) - 1);
    for (int& value : values)
    {
        value = dist(rng);
    }

    child.frequency = population->at(values[0]).frequency;
    child.distortion = population->at(values[1]).distortion;
    child.speed = population->at(values[2]).speed;
    child.colorA = population->at(values[3]).colorA;
    child.colorB = population->at(values[4]).colorB;

    // mutation
    std::bernoulli_distribution mutationDist(mutationRate);
    auto mutate = [&](float& gene, float min, float max)
    {
        if (mutationDist(rng))
        {
            const float offset = randomFloat(-1.0f, 1.0f, rng);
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

void Genome::startEvolution(Evolution& evolution, unsigned int seed)
{
    // no applyLocks because we want a fresh start, lock checkboxes stay the same for advanceGeneration
    evolution.seed = seed;
    evolution.rng.seed(evolution.seed);

    evolution.population.clear();
    generateDNAPopulation(POPULATION_SIZE, &evolution.population, evolution.rng);

    evolution.child =
        createChild(&evolution.population, evolution.mutationRate, evolution.mutationStrength, evolution.rng);
    evolution.generation = 1;
    evolution.parentSelected.fill(false);
    evolution.childSelected = false;
}

void Genome::advanceGeneration(Evolution& evolution)
{
    const DNA lockedValues = evolution.child;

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
        next.push_back(createChild(&breeders, evolution.mutationRate, evolution.mutationStrength, evolution.rng));
    }

    evolution.population = std::move(next);
    evolution.child =
        createChild(&evolution.population, evolution.mutationRate, evolution.mutationStrength, evolution.rng);
    evolution.parentSelected.fill(false);
    evolution.childSelected = false;
    ++evolution.generation;

    // what you see is what you breed
    for (auto& parent : evolution.population)
    {
        applyLocks(parent, lockedValues, evolution.locked);
    }

    applyLocks(evolution.child, lockedValues, evolution.locked);
}
