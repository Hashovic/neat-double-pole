#pragma once

struct State {
	State();
	State(float pos, float vel, float ang1, float angVel1, float ang2, float angVel2);
	float pos;
	float vel;
	float ang1;
	float angVel1;
	float ang2;
	float angVel2;
};

struct DerivState {
	DerivState();
	DerivState(float vel, float acc, float angVel1, float angAcc1, float angVel2, float angAcc2);
	float vel;
	float acc;
	float angVel1;
	float angAcc1;
	float angVel2;
	float angAcc2;
};

class Simulation2 {
public:
	// ==== Getters ====
	State getState();

	// ==== RK4 ====
	State rk4(float force);
	DerivState getDerivState(State state, float force);

	// ==== State ====
	void getNextState(float force);
	void resetState();
	void setState(float p, float v, float a2, float av2);

	// ==== Scalar ====
	State scalarAdd(State s, float scalar);
	State scalarMult(State s, float scalar);
	State scalarMult(DerivState s, float scalar);

	// ==== Vector ====
	State vectorAdd(State s1, State s2);
private:
	State state;
};
