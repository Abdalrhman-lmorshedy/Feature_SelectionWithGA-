#include <iostream>
#include <iomanip>// لإضافة setprecision و fixed اللتي تقرب الارقام العشريه
#include <cmath>
#include <vector>
#include <string>
using namespace std;


/********************* #  Detect the attack with genatic algorithm *********************/

struct Feature {
    int importance; // a_i
    int cost;       // c_i
};

struct Chromosome {
    vector<int> genes;   // 0 or 1
    int fitness;
};

vector<Feature> features = {
    {8, 4},  // F1  index 0
    {6, 2},  // F2  index 1
    {5, 3},  // F3  index 2
    {4, 2},  // F4  index 3
    {3, 1}   // F5  index 4
};

int fitnessFunction(const Chromosome& c, const vector<Feature>& features, int Cmax, int penalty) {

    int totalImportance = 0;
    int totalCost = 0;

    for (int i = 0; i < c.genes.size(); i++) {
        if (c.genes[i] == 1) {
            totalImportance += features[i].importance;
            totalCost += features[i].cost;
        }
    }

    if (totalCost <= Cmax)
        return totalImportance;

    return totalImportance - penalty * (totalCost - Cmax);
}

Chromosome randomChromosome(int numFeatures) {
    Chromosome c;
    for (int i = 0; i < numFeatures; i++)
        c.genes.push_back(rand() % 2);
    return c;
}

Chromosome tournamentSelection(const vector<Chromosome>& population) {
    int i1 = rand() % population.size(); //random population from 0 to 3
    int i2 = rand() % population.size(); //random population from 0 to 3

    return (population[i1].fitness > population[i2].fitness)? population[i1] : population[i2];
}

Chromosome crossover(const Chromosome& p1, const Chromosome& p2) {

    Chromosome child;
    int point = rand() % p1.genes.size();  //random population from 0 to 3

    for (int i = 0; i < p1.genes.size(); i++) {
        if (i < point)
            child.genes.push_back(p1.genes[i]);
        else
            child.genes.push_back(p2.genes[i]);
    }
    return child;
}

void mutation(Chromosome& c, double mutationRate) {
    for (int i = 0; i < c.genes.size(); i++) {
        if ((double)rand() / RAND_MAX < mutationRate) {
            c.genes[i] = 1 - c.genes[i];
        }
    }
}

int main() {
    srand(time(0));

    const int POP_SIZE = 4;
    const int GENERATIONS = 5;
    const int CMAX = 7;
    const int PENALTY = 100;
    const double MUTATION_RATE = 0.1;

    vector<Chromosome> population;

    // Initial population
    for (int i = 0; i < POP_SIZE; i++)
        population.push_back(randomChromosome(features.size()));

    for (int g = 0; g < GENERATIONS; g++) {

        // Evaluate fitness
        for (auto& c : population)
            c.fitness = fitnessFunction(c, features, CMAX, PENALTY);

        vector<Chromosome> newPopulation;

        while (newPopulation.size() < POP_SIZE) {
            Chromosome parent1 = tournamentSelection(population);
            Chromosome parent2 = tournamentSelection(population);

            Chromosome child = crossover(parent1, parent2);
            mutation(child, MUTATION_RATE);

            child.fitness = fitnessFunction(child, features, CMAX, PENALTY);
            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    // Best solution
    Chromosome best = population[0];
    for (auto& c : population)
        if (c.fitness > best.fitness)
            best = c;

    cout << "Best Chromosome: ";
    for (int g : best.genes)
        cout << g;
    cout << "\nFitness = " << best.fitness << endl;

    return 0;
}