#include "ofApp.h"
#include "Simulation/Constants2.h"
#include "ofAppRunner.h"
#include "ofGraphics.h"
#include "ofRectangle.h"
#include "ofUtils.h"
#include <cstdlib>
#include <iostream>
#include <string>

//--------------------------------------------------------------
void ofApp::setup(){
	seed = 1796614883;
	// seed = time(NULL);
	ofSetCircleResolution(100);
	ofSetFrameRate(60);
	randomizeState = false;
	srand(seed);
	iterations = 0;
	nodeR = 15;
	cartWidth = 100;
	shiftWidth = cartWidth / 5;
	pixelMult = 100;
	ofSetBackgroundColor(255);

	inputIds = { 0, 1, 2, 3, 4, 5 };
	outputId = 6;
	
	bool foundSolution = false;
	if(iterations <= 0){
		for(int i = 0; i < 250 && !foundSolution; i++){
			pop.run();
			if(pop.foundSolution()) foundSolution = true;
		}
	}
	pop.test();
	best = pop.getBest();
	best.resetState();
	best.display();
	std::cout << "Seed: " << seed << "\n";

	// setHardcoded();
	// hardcoded.resetState();
	// hardcoded.setFitness(0);
	// hardcoded.display();
	// std::cout << "Seed: " << seed << "\n";
}

//--------------------------------------------------------------
void ofApp::update(){
	// force = pop.mapForce(hardcoded.getOutput());
	//
	// if(randomizeState){
	// 	randomizeState = false;
	// 	hardcoded.setState(1.0f * rand() / RAND_MAX - 0.5f / RAND_MAX, 0, 0.4f * rand() / RAND_MAX - 0.2f, 0);
	// }
	//
	// hardcoded.getNextState(force);
	// state = hardcoded.getState();

	force = pop.mapForce(best.getOutput());

	if(randomizeState){
		randomizeState = false;
		best.setState(1.0f * rand() / RAND_MAX - 0.5f / RAND_MAX, 0, 0.4f * rand() / RAND_MAX - 0.2f, 0);
	}

	best.getNextState(force);
	state = best.getState();
}


void ofApp::drawGenome(Genome g){

	std::vector<Connection> conns = g.getConnections();

	for(int i = 0; i < conns.size(); i++){
		bool inExists = false;
		bool outExists = false;
		for(int j = 0; (!inExists || !outExists) && j < nodes.size(); j++){
			if(conns[i].getInId() == nodes[j].getId()) inExists = true;
			if(conns[i].getOutId() == nodes[j].getId()) outExists = true;
		}

		if(!inExists) nodes.push_back({conns[i].getInId()});
		if(!outExists) nodes.push_back({conns[i].getOutId()});
	}

	std::vector<ofVec2f> positions;

	for(int i = 0; i < nodes.size(); i++){
		for(int j = 0; j < conns.size(); j++){
			if(conns[j].getInId() == nodes[i].getId() || conns[j].getOutId() == nodes[i].getId()){
			}
		}
	}

	setNodePos(g);
	ofNoFill();
	ofSetColor(0);
	ofSetLineWidth(1.0f);

	for(int i = 0; i < conns.size(); i++){
		ofVec2f in{-1, -1};
		ofVec2f out{-1, -1};

		for(int j = 0; j < nodePositions.size(); j++){
			if(conns[i].getInId() == nodePositions[j].id) in = nodePositions[j].pos;
			if(conns[i].getOutId() == nodePositions[j].id) out = nodePositions[j].pos;
		}

		if(conns[i].getWeight() > 0) ofSetColor(255, 0, 0);
		else ofSetColor(0, 0, 255);
		float width = 3 * conns[i].getWeight();
		if(width > 1) ofSetLineWidth(width);
		else ofSetLineWidth(1.0f);

		if(conns[i].isEnabled()){
			if(in.x < 0) std::cout << "INVALID\n";
			else if(in == out) ofDrawCircle(in.x + nodeR, in.y - nodeR, nodeR/1.5f);
			else ofDrawLine(in, out);
		}
	}

	for(int i = 0; i < nodePositions.size(); i++){
		ofSetLineWidth(2.0f);
		ofNoFill();
		ofSetColor(0);
		ofDrawCircle(nodePositions[i].pos, nodeR);
		ofFill();
		ofSetColor(255);
		ofDrawCircle(nodePositions[i].pos, nodeR);
		ofSetColor(0);
		ofVec2f shift{-nodeR/3, nodeR/2.5f};
		ofDrawBitmapString(nodePositions[i].id, nodePositions[i].pos + shift);
	}
}

void ofApp::setNodePos(Genome g){
	nodePositions.clear();
	ofVec2f start{50, 50};
	ofVec2f end{350, 250};
	std::vector<Connection> conns = g.getConnections();

	for(int i = 0; i < nodes.size(); i++){
		NodePos n;
		n.id = nodes[i].getId();
		bool isInput = false;
		for(int j = 0; !isInput && j < inputIds.size(); j++){
			if(nodes[i].getId() == inputIds[j]) isInput = true;
		}

		if(isInput) n.pos = start;
		else if(nodes[i].getId() == outputId) n.pos = {end.x, (start.y + end.y) / 2 };
		else {
			n.pos = {(start.x + end.x)/2, start.y};
		}

		nodePositions.push_back(n);
	}

	for(int i = nodePositions.size() - 1; i >= 0; i--){
		int numIntersects = 0;
		for(int j = 0; j < nodePositions.size(); j++){
			if(nodePositions[i].pos == nodePositions[j].pos) numIntersects += 1;
		}

		nodePositions[i].pos.y += 3 * nodeR * numIntersects;

		bool hidden = true;
		for(int j = 0; j < inputIds.size(); j++){
			if(nodePositions[i].id == inputIds[j]) hidden = false;
		}
		if(nodePositions[i].id == outputId) hidden = false;

		if(hidden){
			for(int j = 0; j < conns.size(); j++){
				if(nodePositions[i].id == conns[j].getInId()) nodePositions[i].pos.x += 2*nodeR;
				if(nodePositions[i].id == conns[j].getOutId()) nodePositions[i].pos.x -= 2*nodeR;
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	ofNoFill();
	ofSetColor(0);
	ofSetLineWidth(2.0f);
	ofVec2f cur{450, 80};
	ofDrawBitmapString("Framerate: " + std::to_string(ofGetFrameRate()), {cur.x, cur.y});
	ofDrawBitmapString("Elapsed Time: " + std::to_string(ofGetElapsedTimeMillis()/1000) + "s", {cur.x, cur.y+=20});

	ofDrawBitmapString("Force: " + std::to_string(force), {cur.x, cur.y+=40});
	ofDrawBitmapString("Pos: " + std::to_string(state.pos), {cur.x, cur.y+=20});
	ofDrawBitmapString("Vel: " + std::to_string(state.vel), {cur.x, cur.y+=20});
	ofDrawBitmapString("S. Ang: " + std::to_string(state.ang1), {cur.x, cur.y+=20});
	ofDrawBitmapString("S. Vel: " + std::to_string(state.angVel1), {cur.x, cur.y+=20});
	ofDrawBitmapString("L. Ang: " + std::to_string(state.ang2), {cur.x, cur.y+=20});
	ofDrawBitmapString("L. Vel: " + std::to_string(state.angVel2), {cur.x, cur.y+=20});
	ofDrawRectangle(state.pos * pixelMult + 500 - cartWidth / 2.0f, 500, cartWidth, cartWidth/4.0f);
	ofDrawCircle(state.pos * pixelMult + 500 - cartWidth / 4.0f, 500 + cartWidth / 4.0f, 10);
	ofDrawCircle(state.pos * pixelMult + 500 + cartWidth / 4.0f, 500 + cartWidth / 4.0f, 10);
	ofFill();
	ofSetHexColor(0x777777);
	ofDrawCircle(state.pos * pixelMult + 500 - cartWidth / 4.0f, 500 + cartWidth / 4.0f, 10);
	ofDrawCircle(state.pos * pixelMult + 500 + cartWidth / 4.0f, 500 + cartWidth / 4.0f, 10);
	ofNoFill();
	ofSetColor(0);
	ofPushMatrix();
	ofTranslate(state.pos * pixelMult + 500 - shiftWidth, 500);
	ofRotateRad(3*PI/2 - state.ang1);
	ofDrawLine(0, 0, POLE_LEN1 * pixelMult, 0);
	ofFill();
	ofDrawCircle(POLE_LEN1 * pixelMult, 0, 5);
	ofPopMatrix();
	ofPushMatrix();
	ofTranslate(state.pos * pixelMult + 500 + shiftWidth, 500);
	ofRotateRad(3*PI/2 - state.ang2);
	ofDrawLine(0, 0, POLE_LEN2 * pixelMult, 0);
	ofFill();
	ofDrawCircle(POLE_LEN2 * pixelMult, 0, 5);
	ofPopMatrix();
	drawGenome(best);
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	if(key == ' ') randomizeState = true;
}

void ofApp::setHardcoded(){
	Node n0(0);
	Node n6(6);
	Node n1(1);
	Node n2(2);
	Node n3(3);
	Node n4(4);
	Node n5(5);
	Node n7(7);
	Node n16(16);
	Node n12(12);
	Node n18(18);
	Node n45(45);


	Connection c0(0, 6, 0);
	c0.setWeight(-0.0952919);
	Connection c1(1, 6, 1);
	c1.setWeight(-0.689882);
	Connection c2(2, 6, 2);
	c2.setWeight(-1.55599);
	Connection c3(3, 6, 3);
	c3.setWeight(1.33684);
	Connection c4(4, 6, 4);
	c4.setWeight(-0.303978);
	Connection c5(5, 6, 5);
	c5.setWeight(0.665644);
	Connection c6(6, 6, 6);
	c6.setWeight(0.859782);
	Connection c7(1, 7, 7);
	c7.setWeight(0.357268);
	Connection c8(7, 6, 8);
	c8.setWeight(0.371685);
	Connection c35(1, 16, 35);
	c35.setWeight(0.645627);
	Connection c36(16, 7, 36);
	c36.setWeight(-0.680208);
	Connection c17(0, 12, 17);
	c17.setWeight(1);
	Connection c18(12, 6, 18);
	c18.setWeight(-0.0952919);
	Connection c43(16, 18, 43);
	c43.setWeight(1);
	Connection c44(18, 7, 44);
	c44.setWeight(-0.680208);
	Connection c73(0, 16, 73);
	c73.setWeight(-0.491622);
	Connection c183(4, 12, 183);
	c183.setWeight(0.0754883);
	Connection c181(0, 45, 181);
	c181.setWeight(1);
	Connection c182(45, 12, 182);
	c182.setWeight(1);

	c0.disable();
	c1.disable();
	c7.disable();
	c36.disable();
	c17.disable();

	inputIds = { 0, 1, 2, 3, 4, 5 };
	outputId = 6;

	
	hardcoded = {
		{ n0, n6, n1, n2, n3, n4, n5, n7, n16, n12, n18, n45 },
		{ c0, c1, c2, c3, c4, c5, c6, c7, c8, c35, c36, c17, c18, c43, c44, c73, c183, c181, c182 },
		inputIds,
		outputId,
		&pop
	};
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
