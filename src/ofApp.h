#pragma once

#include "Neat/Constants.h"
#include "ofMain.h"
#include "Neat/Population.h"
#include "Neat/Genome.h"

struct NodePos {
	ofVec2f pos;
	int id;
};

class ofApp : public ofBaseApp{

public:
	void setup() override;
	void update() override;
	void draw() override;
	void exit() override;

	void keyPressed(int key) override;
	void keyReleased(int key) override;
	void mouseMoved(int x, int y ) override;
	void mouseDragged(int x, int y, int button) override;
	void mousePressed(int x, int y, int button) override;
	void mouseReleased(int x, int y, int button) override;
	void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
	void mouseEntered(int x, int y) override;
	void mouseExited(int x, int y) override;
	void windowResized(int w, int h) override;
	void dragEvent(ofDragInfo dragInfo) override;
	void gotMessage(ofMessage msg) override;

	void drawGenome(Genome g);
	void setHardcoded();
	void setNodePos(Genome g);

private:
	Population pop{POP_SIZE};
	int iterations;

	State state;
	float force;

	bool randomizeState;
	unsigned int seed;

	Genome best{{},{},{},-1,nullptr};
	Genome hardcoded{{},{},{},-1,nullptr};

	std::vector<int> inputIds;
	int outputId;
	std::vector<NodePos> nodePositions;
	std::vector<Node> nodes;
	float nodeR;

	int runningTime;

	int cartWidth;
	int shiftWidth;
	int pixelMult;
};
