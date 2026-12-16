#include "Genome.h"

#include <algorithm>
#include <array>
#include <gtest/gtest.h>

TEST(GenomeTest, GeneratedGenesAreInRange)
{

    std::mt19937 rng(45);
    std::vector<DNA> population;
    Genome::generateDNAPopulation(100, &population, rng);

    for (const auto& dna : population)
    {
        EXPECT_GE(dna.frequency, frequencyRange.min);
        EXPECT_LE(dna.frequency, frequencyRange.max);
        EXPECT_GE(dna.distortion, distortionRange.min);
        EXPECT_LE(dna.distortion, distortionRange.max);
        EXPECT_GE(dna.speed, speedRange.min);
        EXPECT_LE(dna.speed, speedRange.max);
        for (int i = 0; i < 3; i++)
        {
            EXPECT_GE(dna.colorA[i], colorRange.min);
            EXPECT_LE(dna.colorA[i], colorRange.max);
            EXPECT_GE(dna.colorB[i], colorRange.min);
            EXPECT_LE(dna.colorB[i], colorRange.max);
        }
    }
}

TEST(GenomeTest, ChildWithoutMutationOnlyHasParentGenes)
{
    std::mt19937 rng(45);
    std::vector<DNA> population;
    Genome::generateDNAPopulation(6, &population, rng);

    for (int i = 0; i < 100; i++)
    {
        DNA child = Genome::createChild(&population, 0.0f, 10.0f, rng);
        EXPECT_TRUE(std::any_of(population.begin(), population.end(),
                                [&](const DNA& parent) { return parent.frequency == child.frequency; }));
        EXPECT_TRUE(std::any_of(population.begin(), population.end(),
                                [&](const DNA& parent) { return parent.distortion == child.distortion; }));
        EXPECT_TRUE(std::any_of(population.begin(), population.end(),
                                [&](const DNA& parent) { return parent.speed == child.speed; }));
        EXPECT_TRUE(std::any_of(population.begin(), population.end(),
                                [&](const DNA& parent) { return parent.colorA == child.colorA; }));
        EXPECT_TRUE(std::any_of(population.begin(), population.end(),
                                [&](const DNA& parent) { return parent.colorB == child.colorB; }));
    }
}

TEST(GenomeTest, WithoutFavoritesChildBecomesFirstParent)
{
    Evolution evolution;
    Genome::startEvolution(evolution, 45);

    const DNA childBefore = evolution.child;

    Genome::advanceGeneration(evolution);

    EXPECT_EQ(childBefore, evolution.population[0]);
    EXPECT_EQ(evolution.generation, 2);
}

TEST(GenomeTest, WithFavoritesOnlyFavoritesBreed)
{
    Evolution evolution;
    Genome::startEvolution(evolution, 45);
    evolution.mutationRate = 0.0f;
    evolution.parentSelected[1] = true;
    evolution.parentSelected[2] = true;

    const DNA parent1 = evolution.population[1];
    const DNA parent2 = evolution.population[2];

    Genome::advanceGeneration(evolution);

    EXPECT_TRUE(
        std::all_of(evolution.population.begin(), evolution.population.end(), [&](const DNA& parent)
                    { return parent.frequency == parent1.frequency || parent.frequency == parent2.frequency; }));
    EXPECT_TRUE(
        std::all_of(evolution.population.begin(), evolution.population.end(), [&](const DNA& parent)
                    { return parent.distortion == parent1.distortion || parent.distortion == parent2.distortion; }));
    EXPECT_TRUE(std::all_of(evolution.population.begin(), evolution.population.end(), [&](const DNA& parent)
                            { return parent.speed == parent1.speed || parent.speed == parent2.speed; }));
    EXPECT_TRUE(std::all_of(evolution.population.begin(), evolution.population.end(), [&](const DNA& parent)
                            { return parent.colorA == parent1.colorA || parent.colorA == parent2.colorA; }));
    EXPECT_TRUE(std::all_of(evolution.population.begin(), evolution.population.end(), [&](const DNA& parent)
                            { return parent.colorB == parent1.colorB || parent.colorB == parent2.colorB; }));

    EXPECT_FALSE(evolution.parentSelected[1]);
    EXPECT_FALSE(evolution.parentSelected[2]);
    EXPECT_FALSE(evolution.childSelected);
}

// checks that every new parent and the new offspring kept the locked genes
static void expectLockedGenesKept(const Evolution& evolution, const DNA& expected)
{
    for (const auto& parent : evolution.population)
    {
        EXPECT_EQ(parent.speed, expected.speed);
        EXPECT_EQ(parent.colorA, expected.colorA);
    }
    EXPECT_EQ(evolution.child.speed, expected.speed);
    EXPECT_EQ(evolution.child.colorA, expected.colorA);
}

TEST(GenomeTest, LockedGenesKeepOffspringValueWithoutFavorites)
{
    Evolution evolution;
    Genome::startEvolution(evolution, 45);
    evolution.mutationRate = 1.0f; // every gene mutates, so nothing slips through
    evolution.locked.speed = true;
    evolution.locked.colorA = true;

    const DNA lockedValues = evolution.child;

    // locks must hold over several generations, not just one
    for (int i = 0; i < 5; i++)
    {
        Genome::advanceGeneration(evolution);
        expectLockedGenesKept(evolution, lockedValues);
    }

    // sanity check: unlocked genes still evolve, otherwise the test would prove nothing
    EXPECT_TRUE(std::any_of(evolution.population.begin(), evolution.population.end(),
                            [&](const DNA& parent) { return parent.distortion != lockedValues.distortion; }));
}

TEST(GenomeTest, LockedGenesKeepOffspringValueWithFavorites)
{
    Evolution evolution;
    Genome::startEvolution(evolution, 45);
    evolution.mutationRate = 1.0f;
    evolution.locked.speed = true;
    evolution.locked.colorA = true;

    const DNA lockedValues = evolution.child;

    for (int i = 0; i < 5; i++)
    {
        // favorites are reset after each generation, so select them every time
        evolution.parentSelected[1] = true;
        evolution.parentSelected[4] = true;
        Genome::advanceGeneration(evolution);
        expectLockedGenesKept(evolution, lockedValues);
    }
}