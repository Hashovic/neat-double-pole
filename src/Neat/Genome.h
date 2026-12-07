#pragma once

#include "Connection.h"
#include "Node.h"
#include <vector>
#include "Simulation/Simulation2.h"

class Population;

class Genome {
public:
	Genome(
		std::vector<Node> nodes,
		std::vector<Connection> conn,
		std::vector<int> inputIds,
		int outputId,
		Population* pop
	);

	// ==== Output ====
	float sigmoid(float in);
	float getOutput();
	float forward(int outputId);

	// ==== Helpers ====
	float mapAng(float ang);
	float mapPos(float pos);
	float mapAngVel(float angVel);
	float mapVel(float vel);

	// ==== State ====
	State getState();
	void getNextState(float force);
	void resetState();
	void setState(float p, float v, float a2, float av2);

	// ==== Fitness ====
	void setFitness(float fit);
	float getFitness();
	void normalize(int size);
	float getNormalized();

	// ==== Alive ====
	bool isAlive();
	void disable();
	void reset();

	// ==== Connection ====
	std::vector<int> getAllInnov();
	std::vector<Connection> getConnections();

	// ==== Topology Mutations ====
	std::vector<Connection> getCandidates();
	void newConnection();
	void newNode();
	void mutate();

	// ==== Node ====
	Node getNode(int nodeId);
	int getIndex(int nodeId);
	void resetValues();

	// ==== Display ====
	void display();

private:
	float fitness;
	float normFitness;

	bool alive;
	Simulation2 sim;

	std::vector<Node> nodes;
	std::vector<Connection> connections;
	std::vector<int> inputIds;
	int outputId;
	std::vector<int> visitedIds;

	Population* pop;
};
