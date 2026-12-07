#pragma once

class Connection {
public:
	Connection(int inIndex, int outIndex, int innov);
	// ==== Getters ====
	int getInId();
	int getOutId();
	float getWeight();
	bool isEnabled();
	int getInnov();

	// ==== Setters ====
	void setWeight(float w);
	void enable();
	void disable();

	// ==== Mutations ====
	void mutate();
	void uniform();
	void random();
private:
	int innov;
	int inId;
	int outId;
	float weight;
	bool enabled;
};

