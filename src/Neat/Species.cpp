#include "Species.h"
#include "Constants.h"
#include "Population.h"
#include <cstdlib>

Species::Species(Genome g, Population* pop):
	rep(g), genomes({ g }), pop(pop), historicalBestFit(g.getFitness()),
	totalNormalized(0), numOffspring(0), roundsWithoutImprovement(0)
{}

int Species::getSize(){ return genomes.size(); }
int Species::getNumOffspring(){ return numOffspring; }
void Species::incNumOffspring(){ numOffspring++; }
void Species::setNumOffspring(int n){ numOffspring = n; }
float Species::getTotalNormalized(){ return totalNormalized; }
bool Species::stagnating(){ return roundsWithoutImprovement > ROUNDS_NO_IMPROVEMENT; }

void Species::squash(){
	if(genomes.size() > 0){
		rep = genomes[rand() % genomes.size()];
		genomes.clear();
	}
	numOffspring = 0;
}

void Species::updateHistorical(){
	bool improved = false;
	for(int i = 0; i < genomes.size(); i++){
		if(genomes[i].getFitness() > historicalBestFit){
			historicalBestFit = genomes[i].getFitness();
			improved = true;
			roundsWithoutImprovement = 0;
		}
	}
	if(!improved) roundsWithoutImprovement++;
}

void Species::add(Genome g){
	genomes.push_back(g);
}

Genome Species::getRep(){
	return rep;
}

Genome Species::getOffspring(){
	float random = (float) rand() / RAND_MAX;
	float random1 = totalNormalized * rand() / RAND_MAX;
	float random2 = totalNormalized * rand() / RAND_MAX;
	float runSum = 0;

	if((float) rand() / RAND_MAX < NON_CROSSOVER_CHANCE){
		for(int i = 0; i < genomes.size(); i++){
			runSum += genomes[i].getNormalized();
			if(runSum >= random1) return genomes[i];
		}
	}
	else{
		int parent1 = -1;
		int parent2 = -1;

		for(int i = 0; (parent1 < 0 || parent2 < 0) && i < genomes.size(); i++){
			runSum += genomes[i].getNormalized();
			if(parent1 < 0 && runSum >= random1) parent1 = i;
			if(parent2 < 0 && runSum >= random2) parent2 = i;
		}

		if(parent1 < 0 || parent2 < 0) return rep;

		return pop->crossover(genomes[parent1], genomes[parent2]);
	}

	// if didn't get any offspring for some reason
	return rep;
}

void Species::cull(){
	int numToCull = genomes.size() * CULL_PERCENT;

	for(int i = 0; i < numToCull; i++){
		int worst = 0;
		for(int j = 1; j < genomes.size(); j++){
			if(genomes[worst].getFitness() > genomes[j].getFitness()) worst = j;
		}
		genomes.erase(genomes.begin() + worst);
	}
}

Genome Species::getBest(){
	int maxFit = 0;
	for(int i = 0; i < genomes.size(); i++){
		if(genomes[maxFit].getFitness() < genomes[i].getFitness()) maxFit = i;
	}

	if(getSize() == 0) return rep;
	else return genomes[maxFit];
}

void Species::computeTotalNormalized(){
	totalNormalized = 0;
	for(int i = 0; i < genomes.size(); i++){
		genomes[i].normalize(getSize());
		totalNormalized += genomes[i].getNormalized();
	}
}
