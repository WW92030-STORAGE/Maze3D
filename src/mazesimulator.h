#ifndef MAZESIMULATOR_H_NORMALEXISTING_ASIDGUBVHQ3GBIUBVWUGVYGIUWEBH
#define MAZESIMULATOR_H_NORMALEXISTING_ASIDGUBVHQ3GBIUBVWUGVYGIUWEBH

#include <vector>
#include <cstdint>
#include <random>
#include <fstream>
#include <string>

#include "maze3d.h"
#include "maze3dworld.h"
#include "maze3dutils.h"
#include "mazerunner.h"

#include <iostream>

void renderMazeRunner(Maze3d& maze, uint8_t (*makeMove)(Maze3d&, int, int, int), int LEN = 128, int height = 64, int NMOVES = 1024, int FPM = 8, bool loopCut = true, float FOV = SQUARE_FOV, int sx = 0, int sy = 0, std::string OUT_DIR = "video") {
	if (FPM < 0) FPM = 1;

	if (maze.get(sx, sy)) {
		for (int r = 0; r < maze.R; r++) {
			for (int c = 0; c < maze.C; c++) {
				if (!maze.get(r, c)) {
					sx = r;
					sy = c;
				}
			}
		}
	}
	const int dx[4] = {1, 0, -1, 0};
	const int dy[4] = {0, 1, 0, -1};
	int x = sx;
	int y = sy;
	int d = 1;

	float invFPM = 1.0f / FPM;
	float turnStep = invFPM * (M_PI * 0.5f);

	int framecount = 0;
	for (int mv = 0; mv < NMOVES; mv++) {
		float tx = x;
		float ty = y;
		float td = cardinals[d];
		uint8_t action = makeMove(maze, x, y, d);
		if (action == MazeAction::NIL) { // do nothing for some frames

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {x + 0.5f, y + 0.5f}, cardinals[d], FOV);
				output.close();
			}
		}
		if (action & MazeAction::RIGHT) {
			int dp = (d + 3) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td -= turnStep;
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
			}
			d = dp;
		} if (action & MazeAction::LEFT) {
			int dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
			}
			d = dp;
		} if (action & MazeAction::BACK) {
			int dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
			}
			d = dp;
			if (x == sx && y == sy && d == 0) {
				std::cout << "LOOPED\n";
				break;
			}
			dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
			}
			d = dp;
		}	
		if (x == sx && y == sy && d == 0) {
			std::cout << "LOOPED\n";
			break;
		}
		if (action && !(action & MazeAction::SPIN)) { // a non-spin action always moves forward after turning.
			int xp = x + dx[d];
			int yp = y + dy[d];

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				tx += dx[d] * invFPM;
				ty += dy[d] * invFPM;
				std::ofstream output(FILE_OUT);
				output << maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, cardinals[d], FOV);
				output.close();
			}
			x = xp;
			y = yp;
		}
		if (mv % 16 == 0) std::cout << "MV " << (mv+1) << "/" << NMOVES << ":" << x << " " << y << " " << d << "\n";

		if (loopCut && x == sx && y == sy && d == 0) {
			std::cout << "LOOPED\n";
			break;
		}
	}

	std::cout << "FRAMES: " << framecount << "\n";

	std::ofstream output(OUT_DIR + "/LEN");
	output << framecount;
	output.close();
}

void renderMazeRunner(Maze3dWorld& world, uint8_t (*makeMove)(Maze3d&, int, int, int), int LEN = 128, int height = 64, int NMOVES = 1024, int FPM = 8, bool loopCut = true, float FOV = SQUARE_FOV, int sx = 0, int sy = 0, std::string OUT_DIR = "video") {
	if (FPM < 0) FPM = 1;

	if (world.maze.get(sx, sy)) {
		for (int r = 0; r < world.maze.R; r++) {
			for (int c = 0; c < world.maze.C; c++) {
				if (!world.maze.get(r, c)) {
					sx = r;
					sy = c;
				}
			}
		}
	}
	const int dx[4] = {1, 0, -1, 0};
	const int dy[4] = {0, 1, 0, -1};
	int x = sx;
	int y = sy;
	int d = 1;

	float invFPM = 1.0f / FPM;
	float turnStep = invFPM * (M_PI * 0.5f);

	int framecount = 0;
	for (int mv = 0; mv < NMOVES; mv++) {
		float tx = x;
		float ty = y;
		float td = cardinals[d];
		uint8_t action = makeMove(world.maze, x, y, d);
		if (action == MazeAction::NIL) { // do nothing for some frames

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {x + 0.5f, y + 0.5f}, cardinals[d], FOV);
				output.close();
				world.updateNPCs();
			}
		}
		if (action & MazeAction::RIGHT) {
			int dp = (d + 3) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td -= turnStep;
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
				world.updateNPCs();
			}
			d = dp;
		} if (action & MazeAction::LEFT) {
			int dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
				world.updateNPCs();
			}
			d = dp;
		} if (action & MazeAction::BACK) {
			int dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
				world.updateNPCs();
			}
			d = dp;
			if (x == sx && y == sy && d == 0) {
				std::cout << "LOOPED\n";
				break;
			}
			dp = (d + 1) & 3;

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				td += turnStep;
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, td, FOV);
				output.close();
				world.updateNPCs();
			}
			d = dp;
		}	
		if (x == sx && y == sy && d == 0) {
			std::cout << "LOOPED\n";
			break;
		}
		if (action && !(action & MazeAction::SPIN)) { // a non-spin action always moves forward after turning.
			int xp = x + dx[d];
			int yp = y + dy[d];

			for (int i = 0; i < FPM; i++) {
				std::string FILE_OUT = OUT_DIR + "/FRAME_" + std::to_string(framecount++);
				tx += dx[d] * invFPM;
				ty += dy[d] * invFPM;
				std::ofstream output(FILE_OUT);
				output << world.maze.renderBuffer(LEN, height, {tx + 0.5f, ty + 0.5f}, cardinals[d], FOV);
				output.close();
				world.updateNPCs();
			}
			x = xp;
			y = yp;
		}
		if (mv % 16 == 0) std::cout << "MV " << (mv+1) << "/" << NMOVES << ":" << x << " " << y << " " << d << "\n";

		if (loopCut && x == sx && y == sy && d == 0) {
			std::cout << "LOOPED\n";
			break;
		}
	}

	std::cout << "FRAMES: " << framecount << "\n";

	std::ofstream output(OUT_DIR + "/LEN");
	output << framecount;
	output.close();
}

#endif