#include "Genome.h"
#include "Population.h"
#include <cmath>
#include <iostream>
#include <print>
#include "Constants.h"
#include "Simulation/Simulation2.h"

Genome::Genome(
	std::vector<Node> nodes,
	std::vector<Connection> connections,
	std::vector<int> inputIds,
	int outputId,
	Population* pop
):
	nodes(nodes), connections(connections),
	inputIds(inputIds), outputId(outputId), pop(pop)
{}

void Genome::setFitness(float fit){ fitness = fit; }
float Genome::getFitness(){ return fitness; }
std::vector<Connection> Genome::getConnections(){ return connections; }
void Genome::normalize(int speciesSize){ normFitness = fitness / speciesSize; }
float Genome::getNormalized(){ return normFitness; }

void Genome::resetValues(){
	for(int i = 0; i < nodes.size(); i++) nodes[i].setValue(0);
}

float Genome::mapAng(float ang){ return ang / ANGLE_MAP / 2 + 0.5f; }
float Genome::mapPos(float pos){ return pos / POS_MAP / 2 + 0.5f; }
float Genome::mapVel(float vel){ return vel / VEL_MAP / 2 + 0.5f; }
float Genome::mapAngVel(float angVel){ return angVel/ANG_VEL_MAP/2 + 0.5f; }

State Genome::getState(){ return sim.getState(); }
void Genome::getNextState(float force){ sim.getNextState(force); }
void Genome::resetState(){ sim.resetState(); }
void Genome::setState(float p, float v, float a2, float av2) { sim.setState(p, v, a2, av2); }

bool Genome::isAlive(){ return alive; }
void Genome::disable(){ alive = false; }
void Genome::reset(){ alive = true; }

float Genome::sigmoid(float in){ return 1.0f / (1.0f + std::exp(-4.9f * in)); }

float Genome::getOutput(){
	State curState = sim.getState();

	for(int i = 0; i < nodes.size(); i++) nodes[i].setValue(0);

	nodes[getIndex(inputIds[0])].setValue(1);
	nodes[getIndex(inputIds[1])].setValue(mapPos(curState.pos));
	nodes[getIndex(inputIds[2])].setValue(mapAng(curState.ang1));
	nodes[getIndex(inputIds[3])].setValue(mapAng(curState.ang2));
	nodes[getIndex(inputIds[4])].setValue(mapAngVel(curState.angVel1));
	nodes[getIndex(inputIds[5])].setValue(mapAngVel(curState.angVel2));

	float output = forward(outputId);
	visitedIds.clear();
	return output;
}

float Genome::forward(int id){
	float res = 0;
	visitedIds.push_back(id);
	for(int i = 0; i < connections.size(); i++){
		if(connections[i].isEnabled() && connections[i].getOutId() == id){
			bool stop = false;
			for(int j = 0; j < inputIds.size() && !stop; j++){
				if(connections[i].getInId() == inputIds[j]){
					stop = true;
					res += getNode(inputIds[j]).getValue() * connections[i].getWeight();
				}
			}
			if(!stop){
				bool visited = false;
				for(int j = 0; j < visitedIds.size(); j++){
					if(connections[i].getInId() == visitedIds[j]) visited = true;
				}
				if(!visited) res += forward(connections[i].getInId()) * connections[i].getWeight();
				else res += getNode(connections[i].getInId()).getValue() * connections[i].getWeight();
			}
		}
	}

	res = sigmoid(res);
	nodes[getIndex(id)].setValue(res);
	bool unvisit = false;
	for(int i = 0; !unvisit && i < visitedIds.size(); i++){
		if(visitedIds[i] == id) {
			visitedIds.erase(visitedIds.begin() + i);
			unvisit = true;
		}
	}
	return res;
}

void Genome::newConnection(){
	std::vector<Connection> candidates = getCandidates();
	if(candidates.empty()) return;

	int randConnection = rand() % candidates.size();

	Connection conn = pop->newConnection(candidates[randConnection]);

	bool exists = false;
	for(int i = 0; !exists && i < connections.size(); i++){
		if(conn.getInnov() == connections[i].getInnov()){
			exists = true;
			connections[i].enable();
		}
	}

	conn.setWeight(2.0f * rand() / RAND_MAX - 1.0f );

	if(!exists) connections.push_back(conn);
}

void Genome::mutate(){
	if((float) rand() / RAND_MAX < CONNECTION_MUTATION){
		for(int i = 0; i < connections.size(); i++) connections[i].mutate();
	}

	float random1 = (float) rand() / RAND_MAX;
	float random2 = (float) rand() / RAND_MAX;

	if(random1 < NEW_LINK) newConnection();
	if(random2 < NEW_NODE) newNode();
}

void Genome::newNode(){
	int random = rand() % connections.size();

	connections[random].disable();

	SplitInfo info = pop->newNode(connections[random]);
	info.into.setWeight(1.0f);
	info.out.setWeight(connections[random].getWeight());

	bool nodeExists = false;
	for(int i = 0; !nodeExists && i < nodes.size(); i++){
		if(nodes[i].getId() == info.newNode.getId()) nodeExists = true;
	}

	bool inExists = false;
	bool outExists = false;
	for(int i = 0; (!inExists || !outExists) && i < connections.size(); i++){
		if(!inExists && connections[i].getInnov() == info.into.getInnov()){
			connections[i].setWeight(1.0f);
			inExists = true;
		}
		if(!outExists && connections[i].getInnov() == info.out.getInnov()){
			connections[i].setWeight(connections[random].getWeight());
			outExists = true;
		}
	}

	if(!nodeExists) nodes.push_back(info.newNode);
	if(!inExists) connections.push_back(info.into);
	if(!outExists) connections.push_back(info.out);
}

std::vector<Connection> Genome::getCandidates(){
	std::vector<Connection> candidates;

	for(int i = 0; i < nodes.size(); i++){
		bool isInput = false;
		for(int j = 0; j < inputIds.size(); j++){
			if(nodes[i].getId() == inputIds[j]) isInput = true;
		}
		if(isInput) continue;

		for(int j = 0; j < nodes.size(); j++){
			bool exists = false;
			for(int k = 0; k < connections.size(); k++){
				if(
					connections[k].isEnabled() &&
					connections[k].getInId() == nodes[j].getId() &&
					connections[k].getOutId() == nodes[i].getId()
				) exists = true;
			}
			if(!exists) candidates.push_back({nodes[j].getId(), nodes[i].getId(), -1});
		}
	}

	return candidates;
}

std::vector<int> Genome::getAllInnov(){
	std::vector<int> innovs;

	for(int i = 0; i < connections.size(); i++) innovs.push_back(connections[i].getInnov());
	return innovs;
}

Node Genome::getNode(int nodeId){
	for(int i = 0; i < nodes.size(); i++){
		if(nodes[i].getId() == nodeId) return nodes[i];
	}
	return { -1 };
}

int Genome::getIndex(int nodeId){
	for(int i = 0; i < nodes.size(); i++){
		if(nodes[i].getId() == nodeId) return i;
	}
	return -1;
}

void Genome::display(){
	std::cout << "G => \nFit: "<<fitness<<"\nNodes: ";
	for(int i = 0; i < nodes.size(); i++){
		std::cout << nodes[i].getId() << " ";
	}
	std::cout << "\nConnections:\n";
	for(int i = 0; i < connections.size(); i++){
		std::cout
			<< (connections[i].isEnabled() ? " " : "X")
			<< "(" << connections[i].getInnov() << ") "
			<< connections[i].getInId()
			<< " -> "
			<< connections[i].getOutId()
			<< " w = " <<connections[i].getWeight()<< "\n";
	}
}
