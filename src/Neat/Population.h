#pragma once

#include "Connection.h"
#include "Genome.h"
#include "Node.h"
#include "Species.h"
#include <vector>

struct SplitInfo {
	SplitInfo(Node newNode, Connection into, Connection out, int oldInnov);
	Node newNode;
	Connection into;
	Connection out;
	int oldInnov;
};

class Population {
public:
	Population(int size);

	// ==== Fitness ====
	void run();

	// ==== Testing ====
	void test();

	// ==== Helpers ====
	float mapForce(float force);
	float mapPos(float p);
	float mapVel(float v);
	float mapAng(float a);
	float mapAngVel(float av);

	// ==== Next Gen ====
	Genome crossover(Genome p1, Genome p2);
	std::vector<Genome> nextGeneration();

	// ==== Speciation ====
	float getCompatibility(Genome p1, Genome p2);
	void speciate();

	// ==== Mutations ====
	Connection newConnection(Connection candidate);
	SplitInfo newNode(Connection split);

	// ==== Getters ====
	int getGenNum();
	bool foundSolution();
	Genome getBest();

private:
	int globalNodeId;
	int globalInnov;
	int genNum;
	int size;
	bool solutionFound;

	int generalization;

	std::vector<Node> nodes;
	std::vector<Connection> connections;
	std::vector<SplitInfo> splitConnections;

	std::vector<int> inputIds;
	int outputId;

	std::vector<Genome> population;
	std::vector<Species> species;

	std::vector<std::vector<int>> inputs;
	std::vector<int> expectedOutputs;
};
