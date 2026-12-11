#ifndef MAZE3D_H_NORMALEXISTING
#define MAZE3D_H_NORMALEXISTING

#include <vector>
#include <cstdint>
#include <cmath>
#include <string>
#include <algorithm>
#include <random>
#include <array>

#include "maze3dutils.h"

struct Maze3dTexture {
	std::vector<std::vector<uint32_t>> tex;
	uint32_t color = 0xFFFFFFFF;
	bool imageTexture = false;

	Maze3dTexture(uint32_t col = 0xFFFFFFFF) { color = col; }
	Maze3dTexture(std::vector<std::vector<uint32_t>> xx) { tex = xx; imageTexture = true; }
	
	uint32_t get(Maze3dVec2 uv) {
		if (!imageTexture) return color;
		uv.x -= floorf(uv.x);
		uv.y -= floorf(uv.y);
		int x = tex.size() * uv.x;
		int y = tex[0].size() * uv.y;
		return tex[x][y];
	}
};

struct Maze3dColumn {
	float height = 1.0f;
	uint8_t id = 0;
	float texU = 0;
	float depth = 0;
	bool isVertical = false;
	std::string disp() {
		return "[r=" + std::to_string(height) + ", id=" + std::to_string(id) + ", u=" + std::to_string(texU) + "d=" + std::to_string(depth) + "v=" + std::to_string(isVertical) + "]";
	}
	std::string to_string() { return "Maze3dColumn" + disp(); }
};

// Billboarding system

struct Maze3dCharacter {
	uint8_t texId = 0; 
	float width = 0.5f;
	float height = 0.5f;
	Maze3dVec2 pos;
	float verticalPosition = 0.0f;

	std::string disp() {
		return "[texId=" + std::to_string(texId) + ", w=" + std::to_string(width) + ", h=" + std::to_string(height) + "p=" + pos.to_string() + "vp=" + std::to_string(verticalPosition) + "]";
	}
	std::string to_string() { return "Maze3dCharacter" + disp(); }
};

/*

The maze is positioned on a RxC grid, spanning the interval [0, R] x [0, C] in the x and y directions, respectively.
Viewing the maze from above, in the right hand rule, is facing the negative Z direction, and you are located in positive Z.
The view angle is measured counterclockwise from +x.

*/

struct Maze3d {
	float NEAR_PLANE = 0.01;
	uint32_t FLOOR = 0x808080FF;
	uint32_t CEIL = 0xC0C0C0FF;
	uint32_t BORDER = 0x404040FF; // The border has texture id -1 or 255.
	bool useBorder = true;
	float verticalShade = 0.8;

	uint16_t R;
	uint16_t C;
	float renderDistance;
	int maxIterations;
	std::vector<std::vector<uint8_t>> cells;
	std::vector<Maze3dTexture> textures;
	
	std::vector<Maze3dCharacter> characters;

	Maze3d(int r = 16, int c = 16) {
		R = r;
		C = c;
		cells = std::vector<std::vector<uint8_t>>(R, std::vector<uint8_t>(C, 0));
		renderDistance = R + C;
		maxIterations = R + C;

		// The texture of cell with id [id] is given by textures[id - 1]. The id 0 is air.
		textures.push_back(Maze3dTexture(0xFFFFFFFF));
		textures.push_back(Maze3dTexture(0xFF0000FF));
		textures.push_back(Maze3dTexture(0xFFFF00FF));
		textures.push_back(Maze3dTexture(0x00FF00FF));
		textures.push_back(Maze3dTexture(0x00FFFFFF));
		textures.push_back(Maze3dTexture(0x0000FFFF));
		textures.push_back(Maze3dTexture(0xFF00FFFF));
	}

	uint8_t get(int r, int c) { 
		if (r < 0 || c < 0 || r >= R || c >= C) return -1;
		return cells[r][c];
	}
	uint8_t get(Maze3dCell v) {
		return get(v.first, v.second);
	}
	uint8_t get(Maze3dVec2 v) {
		return get(floorf(v.x), floorf(v.y));
	}

	uint32_t getTexel(uint8_t id, float u, float v) {
		if (id == (uint8_t)(-1) && useBorder) return BORDER;
		if (id <= 0) return 0;
		if (id > textures.size()) return 0;
		return textures[id - 1].get({u, 1.0f - v});
	}

	Maze3dCell getRandomCell() {
		std::vector<Maze3dCell> cells;
		for (int r = 0; r < R; r++) {
			for (int c = 0; c < C; c++) cells.push_back({r, c});
		}
		if (cells.size() <= 0) return {0, 0};
		return cells[randint(0, cells.size() - 1)];
	}

	Maze3dVec2 getRandomPosition() {
		Maze3dCell cell = getRandomCell();
		return {cell.first + rand01(), cell.second + rand01()};
	}

	void setAllWalls(uint8_t x) {
		for (int r = 0; r < R; r++) {
			for (int c = 0; c < C; c++) {
				if (cells[r][c]) cells[r][c] = x;
			}
		}
	}

	void setRandomWalls(uint8_t x, uint64_t seed = 0) {
		std::mt19937 prng(seed ? seed : rand());
		std::uniform_int_distribution<uint8_t> dis(0, x - 1);
		for (int r = 0; r < R; r++) {
			for (int c = 0; c < C; c++) {
				if (cells[r][c]) cells[r][c] = 1 + dis(prng);
			}
		}
	}

	Maze3dColumn castRay(Maze3dVec2 v = {0.5f, 0.5f}, float theta = M_PI * 0.25f, float centerTheta = M_PI * 0.25) {
		float dtheta = fabs(theta - centerTheta);
		if (dtheta >= M_PI * 0.5f) return Maze3dColumn{0, 0};

		Maze3dVec2 dir = {cosf(theta), sinf(theta)};
		Maze3dVec2 epsilon = dir * 0.0001;
		float totalDistance = 0;

		for (int iter = 0; iter < maxIterations; iter++) {
			if (totalDistance > renderDistance) break;
			Maze3dVec2 huss = v + epsilon;
			if (uint8_t color = get(huss)) {
				float height = 0.5f;
				float orthoDist = totalDistance * cosf(dtheta);
				if (!isFloatZero(orthoDist)) height = 0.5f / orthoDist;

				float computedU = 0;
				float xfrac = v.x - floorf(v.x);
				float yfrac = v.y - floorf(v.y);
				bool isVertical = false;
				if (isZeroOne(xfrac)) {
					computedU = (dir.x > 0) ? (1.0f - yfrac) : yfrac;
					isVertical = true;
				}
				else if (isZeroOne(yfrac)) computedU = (dir.y > 0) ? xfrac : (1.0 - xfrac);
				return Maze3dColumn{height, color, computedU, orthoDist, isVertical};
			}
			float dist = raymarch(v, dir);
			totalDistance += dist;
			v = v + dir * dist;
		}
		return Maze3dColumn{0, 0};
	}

	std::vector<Maze3dColumn> generateColumns(Maze3dVec2 v = {0.5f, 0.5f}, int len = 64, float viewAngle = M_PI * 0.25f, float FOV = SQUARE_FOV) {
		viewAngle = fmod(viewAngle, M_PI * 2.0f);
		if (len <= 0) len = 1;
		std::vector<Maze3dColumn> res(len);


		float dtheta = FOV / len;
		float theta = viewAngle - (len - 1) * 0.5 * dtheta;
		for (int i = len - 1; i; i--) {
			res[i] = castRay(v, theta, viewAngle);
			theta += dtheta;
		}
		return res;
	}

	/*
	
	A note on the vertical segments:
	There are N horizontal bars, thus each bar spans [FOV / N] angle, and the angular distance between bars is FOV / N.
	There are (height) vertical bars. Each bar needs to span FOV / N angle.
	But the way things are now, the stored height of each column is 1.0 / (orthoDist).

	For a 1mx1m square 1 meter away from the player and located at the center of the view, the width is marked as W*N bars (W being the width it occupies in the square view). 
	The height should also be W of the screen. But the rendered height is 1.

	So, we scale the heights by a vertical scaling factor W.
	What is W? W = 2 * atan(2) / FOV.
		
	*/

	// characters begin on the floor -- that means 0.5/(orthodist) below the horizon line (height>>1). 
	void drawCharacters(std::vector<std::vector<uint32_t>>& buffer, std::vector<Maze3dColumn>& columns, Maze3dVec2 v, float viewAngle, float FOV) {
		// std::cout << "FRAME: " << v.to_string() << " " << viewAngle << " " << FOV << "\n";
		viewAngle = normalizeAngle(viewAngle);
		if (FOV <= 0) return;
		float invFOV = 1.0f / FOV;
		int N = buffer.size();
		int height = buffer[0].size();
		float VERTICAL_SCALING_FACTOR = SQUARE_FOV / FOV;
		std::vector<std::pair<float, int>> indices;
		for (int si = 0; si < characters.size(); si++) {
			Maze3dCharacter spr = characters[si];
			Maze3dVec2 disp = spr.pos - v;
			float dtheta = normalizeAngle(disp.angle() - viewAngle);
			float cosine = cosf(dtheta);
			if (cosine <= 0) continue;
			float dist = disp.length();
			float orthoDist = dist * cosine;
			// std::cout << si << " rawtheta=" << disp.angle() - viewAngle << " -- dtheta=" << dtheta << " d=" << dist << " cos=" << cosine << " ortho=" << orthoDist << "\n";
			if (orthoDist <= NEAR_PLANE) continue;
			indices.push_back({-orthoDist, si});
		}
		std::sort(indices.begin(), indices.end());
		for (int xi = 0; xi < indices.size(); xi++) {
			int si = indices[xi].second;
			Maze3dCharacter spr = characters[si];
			Maze3dVec2 disp = spr.pos - v;
			float dtheta = normalizeAngle(disp.angle() - viewAngle);
			/*
			float cosine = cosf(dtheta);
			if (cosine < 0) continue;
			float dist = disp.length();
			float orthoDist = dist * cosine;
			*/
			float orthoDist = -indices[xi].first;

			float invOD = 1.0f / orthoDist;

			float floorDiameter = VERTICAL_SCALING_FACTOR * invOD;
			float floorRadius = floorDiameter * 0.5f;
			int trueFloor = (height>>1) - floorRadius * N;
			int trueCeil = (height>>1) + floorRadius * N;

			// 1 is the width of the square view.
			float relHeight = spr.height * floorDiameter;
			float baseYOffset = (floorRadius - spr.verticalPosition * relHeight) * N;
			float relWidth = spr.width * invOD;
			float relX = 0.5f - dtheta * invFOV;
			int baseX = (relX - relWidth * 0.5f) * N;
			// std::cout << xi << " " << si << " = dtheta=" << dtheta << "rx=" << relX << "w=" << relWidth << "h=" << relHeight << "bx" << baseX << "od=" << orthoDist << "\n";
			if (baseX + relX * N <= -N || baseX >= N) continue;
			float invWN = 1.0f / (relWidth * N);
			float invWH = 1.0f / (relHeight * N);
			for (int r = std::max(0, -baseX - 1); r < relWidth * N; r++) {
				int x = r + baseX;
				if (x < 0) continue;
				if (x >= N) break;
				if (orthoDist >= columns[x].depth) continue;
				for (int c = std::max(0, int(baseYOffset) - (height>>1) - 1); c < relHeight * N; c++) {
					int y = (height>>1) - baseYOffset + c;
					if (y < trueFloor || y < 0) continue;
					if (y >= trueCeil || y >= height) break;
					
					uint32_t bg = buffer[x][y];
					uint32_t ontop = getTexel(spr.texId, r * invWN, c * invWH);
					buffer[x][y] = blend(bg, ontop);
				}
			}
		}
	}

	std::vector<std::vector<uint32_t>> buffer(std::vector<Maze3dColumn>& columns, int height = 0, float FOV = SQUARE_FOV) {
		int N = columns.size();
		if (height <= 0) height = N;
		std::vector<std::vector<uint32_t>> val(N, std::vector<uint32_t>(height, 0));

		float VERTICAL_SCALING_FACTOR = SQUARE_FOV / FOV;

		for (int r = 0; r < N; r++) {
			for (int c = 0; c < height; c++) {
				val[r][c] = (c < (height>>1)) ? FLOOR : CEIL;
			}
			if (isFloatZero(columns[r].height)) continue;
			float trueHeight = columns[r].height * (N<<1) * VERTICAL_SCALING_FACTOR;
			int dispHeight = trueHeight;
			int radius = dispHeight>>1;
			uint8_t id = columns[r].id;
			float invH = 1.0f / dispHeight;
			float u = columns[r].texU;
			for (int c = 0; c < dispHeight; c++) {
				int y = (height>>1) - radius + c;
				if (y >= 0 && y < height) {
					val[r][y] = getTexel(id, u, invH * (c + 0.5f));
					if (columns[r].isVertical) val[r][y] = scaleColor(val[r][y], verticalShade);
				}
			}
		}

		return val;
	}

	std::vector<std::vector<uint32_t>> generateBuffer(int N = 64, int height = 0, Maze3dVec2 v = {0.5f, 0.5f}, float viewAngle = M_PI * 0.25f, float FOV = SQUARE_FOV) {
		viewAngle = fmod(viewAngle, M_PI * 2.0f);
		if (height <= 0) height = N;
		std::vector<Maze3dColumn> columns = generateColumns(v, N, viewAngle, FOV);
		std::vector<std::vector<uint32_t>> buf = buffer(columns, height, FOV);
		drawCharacters(buf, columns, v, viewAngle, FOV);
		return buf;
	}

	// image width, image height, player position, player direction, player FOV
	std::string renderBuffer(int N = 64, int height = 0, Maze3dVec2 v = {0.5f, 0.5f}, float viewAngle = M_PI * 0.25f, float FOV = SQUARE_FOV) {
		viewAngle = fmod(viewAngle, M_PI * 2.0f);
		if (height <= 0) height = N;
		std::vector<Maze3dColumn> columns = generateColumns(v, N, viewAngle, FOV);
		std::vector<std::vector<uint32_t>> buf = buffer(columns, height, FOV);

		// Render sprites
		drawCharacters(buf, columns, v, viewAngle, FOV);

		std::string res = "[" + std::to_string(N) + ", " + std::to_string(height) + "]";
		for (int c = height - 1; c >= 0; c--) {
			res.push_back('\n');
			for (int r = 0; r < N; r++) res += std::to_string(buf[r][c]) + ",";
		}
		return res;
	}

	std::string to_string() {
		std::string res = "Maze3d[" + std::to_string(R) + ", " + std::to_string(C) + "]";
		for (int c = C - 1; c >= 0; c--) {
			res.push_back('\n');
			for (int r = 0; r < R; r++) res += u8tohex(cells[r][c]) + " ";
		}
		return res;
	}
	std::string monochrome() {
		std::string res = "Maze3d[" + std::to_string(R) + ", " + std::to_string(C) + "]";
		for (int c = C - 1; c >= 0; c--) {
			res.push_back('\n');
			for (int r = 0; r < R; r++) res.push_back(cells[r][c] ? '#' : '.');
		}
		return res;
	}
};

// Misc utils

std::string disp(std::vector<Maze3dColumn>& mc) {
	std::string res = "[";
	for (int i = 0; i < mc.size(); i++) res += mc[i].disp();
	return res + "]";
}

#endif
