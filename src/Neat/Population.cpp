#include "Population.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <print>
#include "Connection.h"
#include "Constants.h"

SplitInfo::SplitInfo(Node newNode, Connection into, Connection out, int oldInnov):newNode(newNode), into(into), out(out), oldInnov(oldInnov){}

Population::Population(int in_size):
	globalNodeId(0), globalInnov(0), genNum(0), size(in_size), solutionFound(false), outputId(0)
{
	Node bias(globalNodeId++);
	Node pos(globalNodeId++);
	Node shortAngle(globalNodeId++);
	Node longAngle(globalNodeId++);
	Node shortAngleVel(globalNodeId++);
	Node longAngleVel(globalNodeId++);
	Node force(globalNodeId++);

	nodes = { bias, pos, longAngle, shortAngle, longAngleVel, shortAngleVel, force };

	Connection c1{ bias.getId(), force.getId(), globalInnov++ };
	Connection c2{ pos.getId(), force.getId(), globalInnov++ };
	Connection c3{ shortAngle.getId(), force.getId(), globalInnov++ };
	Connection c4{ longAngle.getId(), force.getId(), globalInnov++ };
	Connection c5{ shortAngleVel.getId(), force.getId(), globalInnov++ };
	Connection c6{ longAngleVel.getId(), force.getId(), globalInnov++ };

	connections = { c1, c2, c3, c4, c5, c6 };
	
	inputIds = {
		bias.getId(),
		pos.getId(),
		shortAngle.getId(),
		longAngle.getId(),
		shortAngleVel.getId(),
		longAngleVel.getId()
	};

	outputId = force.getId();

	for(int i = 0; i < size; i++){
		for(int j = 0; j < connections.size(); j++){
			connections[j].setWeight(2.0f * rand() / RAND_MAX - 1);
		}
		population.push_back({ nodes, connections, inputIds, outputId, this });
	}
}

int Population::getGenNum(){ return genNum; }
bool Population::foundSolution(){ return solutionFound; }

float Population::mapForce(float f){ return 2*FORCE_MAP*f  - FORCE_MAP; }
float Population::mapPos(float p){ return 2*POS_MAP*p  - POS_MAP; }
float Population::mapVel(float v){ return 2*VEL_MAP*v  - VEL_MAP; }
float Population::mapAng(float a){ return 2*ANGLE_MAP*a  - ANGLE_MAP; }
float Population::mapAngVel(float av){ return 2*ANG_VEL_MAP*av  - ANG_VEL_MAP; }

float Population::getCompatibility(Genome g1, Genome g2){
	int numExcess = 0;
	int numDisj = 0;
	int numMatch = 0;
	float weightDiff = 0;

	std::vector<int> innov1 = g1.getAllInnov();
	std::vector<int> innov2 = g2.getAllInnov();

	int max1 = innov1[0];
	int max2 = innov2[0];
	for(int i = 0; i < innov1.size(); i++) if(max1 < innov1[i]) max1 = innov1[i];
	for(int i = 0; i < innov2.size(); i++) if(max2 < innov2[i]) max2 = innov2[i];

	std::vector<Connection> conn1 = g1.getConnections();
	std::vector<Connection> conn2 = g2.getConnections();

	for(int i = 0; i < conn1.size(); i++){
		bool matched = false;
		for(int j = 0; j < conn2.size(); j++){
			if(conn1[i].getInnov() == conn2[j].getInnov()){
				matched = true;
				numMatch += 1;
				weightDiff += std::abs( conn1[i].getWeight() - conn2[j].getWeight());
			}
		}

		if(!matched) {
			if(conn1[i].getInnov() > max2) numExcess += 1;
			else numDisj += 1;
		}
	}

	for(int i = 0; i < conn2.size(); i++){
		bool matched = false;
		for(int j = 0; j < conn1.size(); j++){
			if(conn2[i].getInnov() == conn1[j].getInnov()) matched = true;
		}

		if(!matched){
			if(conn2[i].getInnov() > max1) numExcess += 1;
			else numDisj += 1;
		}
	}

	int d = 1;
	if(conn1.size() >= CONN_THRESHOLD || conn2.size() >= CONN_THRESHOLD){
		d = std::max(d, (int) std::max(conn1.size(), conn2.size()));
	}

	return C1*numExcess/d + C2*numDisj/d + C3*weightDiff/numMatch;
}

Genome Population::crossover(Genome p1, Genome p2){
	Genome moreFit = p1;
	Genome lessFit = p2;

	if(p1.getFitness() < p2.getFitness()){
		moreFit = p2;
		lessFit = p1;
	}

	std::vector<Connection> conn1 = moreFit.getConnections();
	std::vector<Connection> conn2 = lessFit.getConnections();

	std::vector<Node> offspringNodes;
	std::vector<Connection> offspringConns;

	for(int i = 0; i < conn1.size(); i++){
		bool match = false;
		for(int j = 0; j < conn2.size() && !match; j++){
			if(conn1[i].getInnov() == conn2[j].getInnov()){
				match = true;
				if(rand() % 2 == 0) offspringConns.push_back(conn1[i]);
				else offspringConns.push_back(conn2[j]);

				if(
					(!conn1[i].isEnabled() || !conn2[j].isEnabled()) &&
					(float) rand() / RAND_MAX < DISABLED_CHANCE
				) offspringConns.back().disable();
			}
		}

		if(!match) offspringConns.push_back(conn1[i]);

		bool foundIn = false;
		bool foundOut = false;
		for(int k = 0; k < offspringNodes.size(); k++){
			if(offspringNodes[k].getId() == conn1[i].getInId()) foundIn = true;
			if(offspringNodes[k].getId() == conn1[i].getOutId()) foundOut = true;
		}
		if(!foundIn) offspringNodes.push_back(moreFit.getNode(conn1[i].getInId()));
		if(!foundOut) offspringNodes.push_back(moreFit.getNode(conn1[i].getOutId()));
	}
	return { offspringNodes, offspringConns, inputIds, outputId, this};
}

Connection Population::newConnection(Connection candidate){
	for(int i = 0; i < connections.size(); i++){
		if(connections[i].getInId() == candidate.getInId() && connections[i].getOutId() == candidate.getOutId()){
			return connections[i];
		}
	}

	// if it doesn't exists...
	Connection newConn(candidate.getInId(), candidate.getOutId(), globalInnov++);
	connections.push_back(newConn);
	return connections.back();
}


SplitInfo Population::newNode(Connection split){
	for(int i = 0; i < splitConnections.size(); i++){
		if(splitConnections[i].oldInnov == split.getInnov()) return splitConnections[i];
	}

	Node newNode(globalNodeId++);
	Connection into(split.getInId(), newNode.getId(), globalInnov++);
	Connection out(newNode.getId(), split.getOutId(), globalInnov++);

	nodes.push_back(newNode);
	connections.push_back(into);
	connections.push_back(out);

	SplitInfo info(newNode, into, out, split.getInnov());
	splitConnections.push_back(info);

	return info;
}


void Population::speciate(){
	for(int i = species.size() - 1; i >= 0; i--){
		species[i].updateHistorical();
		if(species.size() > 2 && species[i].stagnating()) species.erase(species.begin() + i);
		else species[i].squash();
	}

	for(int i = 0; i < population.size(); i++){
		bool match = false;
		for(int j = 0; !match && j < species.size(); j++){
			if(getCompatibility(population[i], species[j].getRep()) < COMP_THRESHOLD){
				match = true;
				species[j].add(population[i]);
			}
		}

		if(!match) species.push_back({ population[i], this });
	}
}

void Population::run(){
	// std::print("Gen {}\n", genNum);

	for(int i = 0; i < population.size(); i++){
		float penalties[PENALTY_SIZE]= {};
		int steps = 0;
		float force = 0.0f;
		population[i].reset();
		population[i].resetState();
		population[i].resetValues();

		while(population[i].isAlive() && steps < 1000){
			if(steps % 2 == 0) force = population[i].getOutput();

			State state = population[i].getState();

			if(
				std::abs(state.ang1) > ANGLE_MAP ||
				std::abs(state.ang2) > ANGLE_MAP ||
				std::abs(state.pos) > POS_MAP
			) population[i].disable();

			if(population[i].isAlive()){
				penalties[steps % PENALTY_SIZE] = 
					std::abs(state.ang2) +
					std::abs(state.angVel2) +
					std::abs(state.pos) +
					std::abs(state.vel);

				population[i].getNextState(mapForce(force));

				steps++;
			}
		}

		float f1 = steps / 1000.0f;
		float f2 = 0.0f;

		if(steps >= 100){
			float penalty = 0.0f;

			for(int k = 0; k < PENALTY_SIZE; k++) penalty += penalties[k];

			if(penalty > 0.0f){
				f2 = 0.75f / penalty;
			}
		}

		population[i].setFitness(0.1f * f1 +  0.9f * f2);
	}

	speciate();

	// std::print("Num Species {}\n", species.size());
	// for(int i = 0; i < species.size(); i++){
	// 	std::print("Species {}: {}\n", i, species[i].getSize());
	// }

	population = nextGeneration();
	test();
	genNum += 1;
}

Genome Population::getBest(){
	int bestFit = 0;
	for(int i = 1; i < population.size(); i++){
		if(population[bestFit].getFitness() < population[i].getFitness()) bestFit = i;
	}
	return population[bestFit];
}

void Population::test(){
	float cases[5] = { 0.05f, 0.25f, 0.5f, 0.75f, 0.95f };
	generalization = 0;
	Genome best = population[0];
	int bestTime = 0;

	for(int pos = 0; pos < 5; pos++){
		for(int vel = 0; vel < 5; vel ++){
			for(int ang2 = 0; ang2 < 5; ang2++){
				for(int angVel2 = 0; angVel2 < 5; angVel2++){
					int i = 0;
					float force = 0;
					int count = 0;
					float penalties[PENALTY_SIZE]= {};

					best.reset();
					best.resetState();
					best.resetValues();
					best.setState(mapPos(cases[pos]), mapVel(cases[vel]), mapAng(cases[ang2]), mapAngVel(cases[angVel2]));

					for(i = 0; best.isAlive() && i < 50000; i++){
						if(i % 2 == 0) force = best.getOutput();

						State state = best.getState();

						if(
							std::abs(state.ang1) > ANGLE_MAP ||
							std::abs(state.ang2) > ANGLE_MAP ||
							std::abs(state.pos) > POS_MAP
						) best.disable();

						if(best.isAlive()){
							if(i > 100){
								penalties[count++ % PENALTY_SIZE] = 
									std::abs(state.ang2) +
									std::abs(state.angVel2) +
									std::abs(state.pos) +
									std::abs(state.vel);
							}
							best.getNextState(mapForce(force));
						}
					}

					if(i > bestTime) bestTime = i;

					if(best.isAlive()) generalization++;
				}
			}
		}
	}
	if(generalization > 200) solutionFound = true;
	std::cout << "Best Time: "<< bestTime <<"\n";
	std::cout << "Generalization: "<< generalization <<"\n";
}


std::vector<Genome> Population::nextGeneration(){
	float popNormalized = 0.0f;
	int totalOffspring = 0;
	std::vector<Genome> nextGen;

	nextGen.push_back(getBest());

	for(int i = 0; i < species.size(); i++){
		species[i].cull();
		species[i].computeTotalNormalized();
		popNormalized += species[i].getTotalNormalized();
	}
	
	for(int i = 0; i < species.size(); i++){
		if(species[i].getSize() <= 0) continue;

		int numOffspring = (size-1) * species[i].getTotalNormalized() / popNormalized;
		totalOffspring += numOffspring;

		species[i].setNumOffspring(numOffspring);
	}

	while(totalOffspring < size){
		species[rand() % species.size()].incNumOffspring();
		totalOffspring++;
	}

	for(int i = 0; i < species.size(); i++){
		if(species[i].getNumOffspring() > 0) nextGen.push_back(species[i].getBest());

		for(int j = 0; j < species[i].getNumOffspring() - 1; j++){
			Genome g = species[i].getOffspring();
			g.mutate();
			nextGen.push_back(g);
		}
	}

	return nextGen;
}
