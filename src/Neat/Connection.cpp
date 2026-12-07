#include "Connection.h"
#include "Constants.h"
#include <cstdlib>

Connection::Connection(int inId, int outId, int innov): innov(innov), inId(inId), outId(outId), enabled(true), weight(1){}

// ==== Getters ====
int Connection::getInId(){ return inId; }
int Connection::getOutId(){ return outId; }
float Connection::getWeight(){ return weight; }
bool Connection::isEnabled(){ return enabled; }
int Connection::getInnov(){ return innov; }

// ==== Setters ====
void Connection::setWeight(float w){ weight = w; }
void Connection::enable(){ enabled = true; }
void Connection::disable(){ enabled = false; }


void Connection::mutate(){
	if((float) rand() / RAND_MAX < UNIFORM_PERTURB) uniform();
	else random();
}

void Connection::uniform(){ weight += (UNIFORM_RANGE * rand() / RAND_MAX) - (UNIFORM_RANGE / 2); }

void Connection::random(){ weight = 2.0f * rand() / RAND_MAX - 1; }
