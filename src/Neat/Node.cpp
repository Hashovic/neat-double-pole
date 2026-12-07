#include "Node.h"

Node::Node(int id): Node(id, 0){}

Node::Node(int id, float value): id(id), value(value){}

int Node::getId(){
	return id;
}

float Node::getValue(){
	return value;
}

void Node::setValue(float val){
	value = val;
}

