#pragma once
#include "DNA.h"

#include <array>
#include <random>
#include <vector>

constexpr int POPULATION_SIZE = 6;

struct Evolution
{
    std::vector<DNA> population;
    DNA child;
    int generation = 1;

    // favorites chosen by the user, cleared after each generation
    std::array<bool, POPULATION_SIZE> parentSelected{};
    bool childSelected = false;


    float mutationRate = 0.35f;     // chance per gene to mutate (0.0 - 1.0)
    float mutationStrength = 0.15f; // max. shift as a fraction of the gene's range (0.15 = 15 %)

    LockedGenes locked;

    // random stuff
    unsigned int seed = 0;
    std::mt19937 rng;
};

class Genome
{
public:
    static void generateDNAPopulation(int populationSize, std::vector<DNA>* population, std::mt19937& rng);
    static DNA createChild(std::vector<DNA>* population, float mutationRate, float mutationStrength, std::mt19937& rng);

    // creates the first population and its child
    static void startEvolution(Evolution& evolution, unsigned int seed);

    // with favorites: all new parents are bred only from the selected genomes
    // without:        the current child becomes the first parent, the other
    //                 parents are bred from the whole old population
    // afterwards a new child is created from the new parents
    static void advanceGeneration(Evolution& evolution);
};
