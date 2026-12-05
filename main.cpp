#include "src/maze3d.h"
#include "src/mazerunner.h"
#include "src/pathfinding.h"
#include "src/maze3dnpc.h"
#include "src/maze3dutils.h"
#include "src/maze3dworld.h"
#include "src/mazesimulator.h"

#include <bits/stdc++.h>
using namespace std;



#include "texture_texture.h"

void testThings() {
	Maze3dVec2 v{0.2, 0.4};
	Maze3dVec2 dir{1, -1.1};
	dir = dir.normalized();
	cout << dir.to_string() << endl;
	float rm = raymarch(v, dir);
	cout << rm << endl;
	cout << (v + dir * rm).to_string() << endl;
}

void simplerender() {
	Maze3d maze(16, 16);
	maze.textures[1] = Maze3dTexture(std::vector<std::vector<uint32_t>>({{0xFFFFFFFF, 0xFF}, {0xFF, 0xFFFFFFFF}}));
	maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	maze.cells[10][10] = 2;
	maze.cells[10][12] = 2;
	maze.cells[12][10] = 2;
	maze.cells[10][8] = 2;

	cout << maze.renderBuffer(1024, 1024, {8.5f, 8.5f}) << endl;
}

void runMaze() {
	srand(0);
	Maze3d maze = generateHilbertMaze(3);
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protos));
	maze.setRandomWalls(8);
	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;
	
	// cout << maze.renderBuffer(1024, 512, {16.5f, 16.5f}, M_PI / 2) << endl;

	renderMazeRunner(maze, rightHandRule, 128, 64);
}

void billboardtest() {
	Maze3d maze(16, 16);
	maze.textures[0] = Maze3dTexture(rgb32(255, 255, 255));
	maze.textures[1] = Maze3dTexture(std::vector<std::vector<uint32_t>>({{rgb32(160, 128, 128), rgb32(128, 160, 160)}, {rgb32(128, 160, 160), rgb32(160, 128, 128)}}));
	maze.textures[2] = Maze3dTexture(Maze3dTex::protogen);
	maze.cells[10][10] = 1;
	maze.cells[10][12] = 2;
	maze.cells[12][10] = 2;

	maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {9.5, 9.7}});
	// maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {11.3, 10}});

	cout << maze.renderBuffer(1024, 1024*3/4, {8.5f, 8.5f}) << endl;
}

void billboardtest2() {
	Maze3d maze(16, 16);
	maze.textures[0] = Maze3dTexture(rgb32(255, 255, 255));
	maze.textures[1] = Maze3dTexture(std::vector<std::vector<uint32_t>>({{rgb32(160, 128, 128), rgb32(128, 160, 160)}, {rgb32(128, 160, 160), rgb32(160, 128, 128)}}));
	maze.textures[2] = Maze3dTexture(Maze3dTex::protogen);
	maze.cells[10][10] = 1;
	maze.cells[10][12] = 2;
	maze.cells[12][10] = 2;

	maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {10.5, 8.5}});
	maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {8.5, 6.5}});
	maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {8.5, 10.5}});

	std::cout << maze.renderBuffer(1024, 1024*3/4, {8.5f, 8.5f}, 103 * M_PI / 2);
	std::cout << "\n";
}

void runMazeWithBillboarding() {
	srand(0);
	Maze3d maze = generateHilbertMaze(3);
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protos));
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protogen));
	maze.setRandomWalls(8);
	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;
	
	// cout << maze.renderBuffer(1024, 512, {16.5f, 16.5f}, M_PI / 2) << endl;

	maze.characters.push_back(Maze3dCharacter{(uint8_t)(maze.textures.size()), 0.6, 1, {2.5, 12.5}});
	maze.characters.push_back(Maze3dCharacter{(uint8_t)(maze.textures.size()), 0.6, 1, {8.5, 8.5}});
	maze.characters.push_back(Maze3dCharacter{(uint8_t)(maze.textures.size()), 0.6, 1, {12.5, 2.5}});
	maze.characters.push_back(Maze3dCharacter{(uint8_t)(maze.textures.size()), 0.6, 1, {14.5, 10.5}});
	maze.characters.push_back(Maze3dCharacter{(uint8_t)(maze.textures.size()), 0.6, 1, {8.5, 4.5}});

	int R = 256;
	renderMazeRunner(maze, rightHandRule, R, R*3/4, 1024, 5);
}

void TestAstar() {
	srand(0);
	Maze3d maze = generateHilbertMaze(3);
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protos));
	maze.setRandomWalls(8);
	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;

	Pathfinder pf;
	pf.maze = &maze;
	pf.pathfind({8.1, 0.2}, {8.6, 10.5});
	std::cout << pf.dispPath() << "\n";
}

void TestDistanceFunction() {
	srand(0);
	Maze3d maze = generateHilbertMaze(3);
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protos));
	maze.setRandomWalls(8);
	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;

	Pathfinder pf;
	pf.maze = &maze;
	Maze3dVec2 s = {8.5 - 0.3, 0.5 - 0.4};
	pf.pathfind(s, {8.5, 10.5}, true);
	std::cout << pf.dispPath() << "\n";

	pf.obtainClosestTargetIndex(s);
	std::cout << "TI " << pf.targetIndex << "\n";
	auto v = pf.walk(s, 12.5);
	cout << v.to_string() << endl;
}

void SimpleExampleWithNPCs() {
	srand(0);
	Maze3d maze(3, 3);
	maze.textures[0] = Maze3dTexture(rgb32(255, 255, 255));
	maze.textures[1] = Maze3dTexture(std::vector<std::vector<uint32_t>>({{rgb32(160, 128, 128), rgb32(128, 160, 160)}, {rgb32(128, 160, 160), rgb32(160, 128, 128)}}));
	maze.textures[2] = Maze3dTexture(Maze3dTex::protogen);

	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;
	
	// cout << maze.renderBuffer(1024, 512, {16.5f, 16.5f}, M_PI / 2) << endl;

	maze.characters.push_back(Maze3dCharacter{3, 0.6, 1, {1.5, 1.7}});
	PathfinderNPC npc{&maze, maze.characters[0].pos};

	int LEN = 512;
	int height = (LEN * 3)/4;
	int NFRAMES = 256;
	std::string OUT_DIR = "video";
	float FOV = SQUARE_FOV;
	int x = 0;
	int y = 0;
	float theta = M_PI / 4.0f;
	for (int mv = 0; mv < NFRAMES; mv++) {
		std::cout << "FRAME " << (mv+1) << "\n";
		std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(mv);
		std::ofstream output(FILE_OUT);
		output << maze.renderBuffer(LEN, height, {x + 0.5f, y + 0.5f}, theta, FOV);
		output.close();

		// Move character

		npc.navigate();
		std::cout << npc.pos.to_string() << "\n";
		maze.characters[0].pos = npc.pos;
		std::cout << maze.characters[0].to_string() << "\n";
	}

	std::cout << "FRAMES: " << NFRAMES << "\n";

	std::ofstream output(OUT_DIR + "/LEN");
	output << NFRAMES;
	output.close();
}

void TestMazeWorld() {
	srand(0);
	Maze3d maze(6, 6);
	maze.textures[0] = Maze3dTexture(rgb32(255, 255, 255));
	maze.textures[1] = Maze3dTexture(std::vector<std::vector<uint32_t>>({{rgb32(160, 128, 128), rgb32(128, 160, 160)}, {rgb32(128, 160, 160), rgb32(160, 128, 128)}}));
	maze.textures[2] = Maze3dTexture(Maze3dTex::protogen);

	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;
	
	// cout << maze.renderBuffer(1024, 512, {16.5f, 16.5f}, M_PI / 2) << endl;
	
	Maze3dCharacter ch{3, 0.6, 1, {1.5, 1.7}};

	Maze3dWorld world(maze);
	world.addNPC(ch, NPCType::Pathfinder);

	int LEN = 256;
	int height = (LEN * 3)/4;
	int NFRAMES = 256;
	std::string OUT_DIR = "video";
	float FOV = SQUARE_FOV;
	int x = 0;
	int y = 0;
	float theta = M_PI / 4.0f;
	for (int mv = 0; mv < NFRAMES; mv++) {
		std::cout << "FRAME " << (mv+1) << "\n";
		std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(mv);
		std::ofstream output(FILE_OUT);
		output << world.maze.renderBuffer(LEN, height, {x + 0.5f, y + 0.5f}, theta, FOV);
		output.close();

		// Move character

		world.updateNPCs();
	}

	std::cout << "FRAMES: " << NFRAMES << "\n";

	std::ofstream output(OUT_DIR + "/LEN");
	output << NFRAMES;
	output.close();
}

void RunMazeWorld() {
	srand(0);
	Maze3d maze = generateHilbertMaze(3);
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protos));
	maze.textures.push_back(Maze3dTexture(Maze3dTex::protogen));
	maze.setRandomWalls(8);

	// maze.textures[0] = Maze3dTexture(Maze3dTex::animationsingleframe);
	// maze.textures[1] = Maze3dTexture(Maze3dTex::protos);
	cout << maze.monochrome() << endl;
	
	// cout << maze.renderBuffer(1024, 512, {16.5f, 16.5f}, M_PI / 2) << endl;

	int FPM = 5;
	
	Maze3dCharacter ch{maze.textures.size(), 0.6, 1, {6.5, 0.5}};
	maze.textures.push_back(Maze3dTexture(Maze3dTex::windows_rat));
	Maze3dCharacter ch2{maze.textures.size(), 0.5f, 123.0f / 512.0f, {8.5, 14.5}};

	Maze3dWorld world(maze);
	world.addNPC(ch, NPCType::Pathfinder, 1.2f / FPM);
	world.addNPC(ch2, NPCType::Pathfinder, 1.1f / FPM);

	int R = 480;
	renderMazeRunner(world, rightHandRule, R, R*3/4, 1024, FPM);
}
int main() {
	RunMazeWorld();
	// runMaze();
	return 0;
}
