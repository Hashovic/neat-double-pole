#include "Simulation2.h"
#include "Constants2.h"
#include <cmath>

State::State():
	pos(0), vel(0), ang1(0), angVel1(0), ang2(0.0175), angVel2(0)
{}

State::State(float pos, float vel, float ang1, float angVel1, float ang2, float angVel2):
	pos(pos), vel(vel), ang1(ang1), angVel1(angVel1), ang2(ang2), angVel2(angVel2)
{}

DerivState::DerivState():
	vel(0), acc(0), angVel1(0), angAcc1(0), angVel2(0), angAcc2(0)
{}

DerivState::DerivState(float vel, float acc, float angVel1, float angAcc1, float angVel2, float angAcc2):
	vel(vel), acc(acc), angVel1(angVel1), angAcc1(angAcc1), angVel2(angVel2), angAcc2(angAcc2)
{}

State Simulation2::getState(){ return state; }

DerivState Simulation2::getDerivState(State in_state, float f){
	DerivState dydt;

	dydt.vel = in_state.vel;
	dydt.angVel1 = in_state.angVel1;
	dydt.angVel2 = in_state.angVel2;

	dydt.acc = (
		f + POLE_MASS1*GRAV*sin(in_state.ang1)*cos(in_state.ang1) - POLE_MASS1*POLE_LEN1*pow(in_state.angVel1,2)*sin(in_state.ang1)
		  + POLE_MASS2*GRAV*sin(in_state.ang2)*cos(in_state.ang2) - POLE_MASS2*POLE_LEN2*pow(in_state.angVel2,2)*sin(in_state.ang2)
	)/(CART_MASS+POLE_MASS1+POLE_MASS2-POLE_MASS1*pow(cos(in_state.ang1), 2)-POLE_MASS2*pow(cos(in_state.ang2), 2));

	dydt.angAcc1 = (dydt.acc*cos(in_state.ang1) + GRAV*sin(in_state.ang1)) / POLE_LEN1;
	dydt.angAcc2 = (dydt.acc*cos(in_state.ang2) + GRAV*sin(in_state.ang2)) / POLE_LEN2;

	return dydt;
}

State Simulation2::scalarAdd(State s, float scalar){
	return {
		s.pos + scalar,
		s.vel + scalar,
		s.ang1 + scalar,
		s.angVel1 + scalar,
		s.ang2 + scalar,
		s.angVel2 + scalar
	};
}

State Simulation2::scalarMult(State s, float scalar){
	return {
		s.pos*scalar,
		s.vel*scalar,
		s.ang1*scalar,
		s.angVel1*scalar,
		s.ang2*scalar,
		s.angVel2*scalar
	};
}

State Simulation2::scalarMult(DerivState s, float scalar){
	return {
		s.vel*scalar,
		s.acc*scalar,
		s.angVel1*scalar,
		s.angAcc1*scalar,
		s.angVel2*scalar,
		s.angAcc2*scalar
	};
}

State Simulation2::vectorAdd(State s1, State s2){
	return {
		s1.pos + s2.pos,
		s1.vel + s2.vel,
		s1.ang1 + s2.ang1,
		s1.angVel1 + s2.angVel1,
		s1.ang2 + s2.ang2,
		s1.angVel2 + s2.angVel2
	};
}

void Simulation2::getNextState(float force){
	state = rk4(force);
}

void Simulation2::setState(float p, float v, float a2, float av2){
	state = {p, v, 0, 0, a2, av2};
}

void Simulation2::resetState(){
	state = { 0, 0, 0, 0, 0.0175, 0 };
}

State Simulation2::rk4(float force){
	DerivState k1 = getDerivState(state, force);

	DerivState k2 = getDerivState(vectorAdd(state, scalarMult(k1, STEP/2.0f)), force);

	DerivState k3 = getDerivState(vectorAdd(state, scalarMult(k2, STEP/2.0f)), force);

	DerivState k4 = getDerivState(vectorAdd(state, scalarMult(k3, STEP)), force);

	State k1_2 = vectorAdd(scalarMult(k1, STEP/6.0f), scalarMult(k2, STEP/3.0f));
	State k3_4 = vectorAdd(scalarMult(k3, STEP/3.0f), scalarMult(k4, STEP/6.0f));

	State k_1234 = vectorAdd(k1_2, k3_4);

	return vectorAdd(state, k_1234);
}
