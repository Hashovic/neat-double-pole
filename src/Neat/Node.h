#pragma once

class Node {
public:
	Node(int id);
	Node(int id, float val);
	// ==== Getters ====
	float getValue();
	int getId();

	// ==== Setters ====
	void setValue(float val);
private:
	int id;
	float value;
};

