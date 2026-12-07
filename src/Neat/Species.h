#pragma once

#include "Genome.h"

class Species {
public:
	Species(Genome g, Population* pop);

	// ==== Speciation ====
	void add(Genome g);
	void squash();
	Genome getRep();
	void updateHistorical();
	bool stagnating();
	
	// ==== Offspring ====
	Genome getBest();
	Genome getOffspring();
	int getNumOffspring();
	void incNumOffspring();
	void setNumOffspring(int n);
	void cull();
	
	// ==== Fitness ====
	void computeTotalNormalized();
	float getTotalNormalized();
	
	// ==== Getters ====
	int getSize();
private:
	Genome rep;
	int numOffspring;
	float totalNormalized;
	std::vector<Genome> genomes;

	float historicalBestFit;
	int roundsWithoutImprovement;

	Population* pop;
};
