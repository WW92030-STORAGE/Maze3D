#ifndef PATHFINDING_MAZE3D_NORMALEXISTING_WAIGHOEBOPG
#define PATHFINDING_MAZE3D_NORMALEXISTING_WAIGHOEBOPG

#include "maze3d.h"
#include <queue>
#include <vector>
#include <set>
#include <string>
#include <climits>
#include <cfloat>

#include <iostream>

// really shitty pathfinding algorithm that moves between centers of cells.
struct Pathfinder {
	Maze3d* maze = 0; // not owned by this

	Maze3dVec2 dest;
	Maze3dVec2 src;
	std::vector<Maze3dCell> cellPath;
	std::vector<Maze3dVec2> truePath;

	int targetIndex = 0;

	bool isEmpty(Maze3dCell x) {
		if (!maze) return true;
		return !maze->get(x);
	}

	std::vector<Maze3dCell> astar2d(Maze3dCell s, Maze3dCell d) {
		uint16_t R = maze->R;
		uint16_t C = maze->C;
		const uint32_t INF = ((uint32_t)(R) * (uint32_t)(C));
		std::vector<Maze3dCell> res;
		std::vector<std::vector<Maze3dCell>> parent(R, std::vector<Maze3dCell>(C, {-1, -1}));
		std::vector<std::vector<uint32_t>> gScore(R, std::vector<uint32_t>(C, INF));
		std::vector<std::vector<uint32_t>> fScore(R, std::vector<uint32_t>(C, INF));
		std::priority_queue<std::pair<uint32_t, Maze3dCell>> pq;

		if (maze->get(s) || maze->get(d)) return res;

		const int16_t dx[4] = {1, 0, -1, 0};
		const int16_t dy[4] = {0, 1, 0, -1};

		uint32_t wow = abs(s.first - d.first) + abs(s.second - d.second);
		pq.push({-wow, s});
		parent[s.first][s.second] = s;
		gScore[s.first][s.second] = 0;
		fScore[s.first][s.second] = wow;
		while (pq.size()) {
			Maze3dCell pos = pq.top().second;
			pq.pop();
			uint32_t dist = gScore[pos.first][pos.second];
			if (pos == d) break;
			for (int dir = 0; dir < 4; dir++) {
				Maze3dCell next = {pos.first + dx[dir], pos.second + dy[dir]};
				if (next.first < 0 || next.second < 0 || next.first >= R || next.second >= R) continue;
				if (!isEmpty(next)) continue;
				uint32_t g = dist + 1;
				if (g < gScore[next.first][next.second]) {
					uint32_t h = abs(next.first - d.first) + abs(next.second - d.second);
					uint32_t sc = g + h;
					gScore[next.first][next.second] = g;
					fScore[next.first][next.second] = sc;
					parent[next.first][next.second] = pos;
					pq.push({-sc, next});
				}
			}
		}

		Maze3dCell x = d;
		while (parent[x.first][x.second] != x) {
			if (x.first < 0 || x.second < 0) return std::vector<Maze3dCell>();
			res.push_back(x);
			x = parent[x.first][x.second];
		}
		res.push_back(x);
		std::reverse(res.begin(), res.end());

		return res;
	}

	void pathfind(Maze3dVec2 s, Maze3dVec2 d, bool forceCenteringOnEnds = false, float r = 0.3f) {
		if ((s == src) && (d == dest)) return;
		targetIndex = 0;
		Maze3dCell oldsCell = vec2ToCell(src);
		Maze3dCell olddCell = vec2ToCell(dest);
		Maze3dCell sCell = vec2ToCell(s);
		Maze3dCell dCell = vec2ToCell(d);
		if (sCell == dCell) {
			cellPath.clear();
			truePath.clear(); 
			truePath.push_back(s);
			truePath.push_back(d);
			return;
		}

		src = s;
		dest = d;

		// Might need to force centering on ends if risks clipping
		bool forceCenteringOnStart = forceCenteringOnEnds;
		bool forceCenteringOnEnd = forceCenteringOnEnds;

		/*
		float r2 = r * r;
		if (!forceCenteringOnStart && cellPath.size()) {
			Maze3dVec2 BL = {floorf(src.x), floorf(src.y)};
			Maze3dVec2 p = {cellPath[0].first + 0.5f, cellPath[0].second + 0.5f};
			Maze3dVec2 disp = p - src;
			float dist = disp.length();
			if (!isFloatZero(dist)) {
				for (int ii = 0; ii < 4; ii++) {
					int xi = ii >>1;
					int yi = ii & 1;
					Maze3dVec2 corner = BL + Maze3dVec2{float(xi), float(yi)};
					if ((corner - src).normsquared() <= r2 || (corner - dest).normsquared() <= r2) {
						forceCenteringOnStart = true;
						break;
					}
					Maze3dVec2 proj = 
				}
			}
		}

		*/

		if (!(oldsCell == sCell) || !(olddCell == dCell)) {
			cellPath.clear();
			cellPath = astar2d(sCell, dCell);
			truePath.clear();
			truePath.push_back(src);
			for (int i = !forceCenteringOnStart; i < int(cellPath.size()) - !forceCenteringOnEnd; i++) {
				Maze3dCell x = cellPath[i];
				truePath.push_back({x.first + 0.5f, x.second + 0.5f});
			}
			truePath.push_back(dest);
		}
		if (truePath.size() > 0) {
			truePath[0] = src;
			truePath[truePath.size() - 1] = dest;
		}
	}

	void obtainClosestTargetIndex(Maze3dVec2 x) {
		targetIndex = 0;
		float smallestDistance = FLT_MAX;
		for (int i = 0; i < truePath.size(); i++) {
			Maze3dVec2 disp = x - truePath[i];
			float dist = disp.normsquared();
			if (dist < smallestDistance) {
				smallestDistance = dist;
				targetIndex = i;
			}
		}
	}

	Maze3dVec2 walk(Maze3dVec2 pos, float distance) {
		if (targetIndex >= truePath.size()) return pos;
		while (distance > 0) {
			if (targetIndex >= truePath.size()) break;
			Maze3dVec2 disp = truePath[targetIndex] - pos;
			float dist = disp.length();
			if (isFloatNonpositive(dist)) {
				targetIndex += 1;
				continue;
			}
			if (dist <= distance) {
				distance -= dist;
				pos = truePath[targetIndex];
				targetIndex += 1;
				continue;
			}
			
			// dist > distance, this will use up the remaining distance.
			Maze3dVec2 u = disp * (distance / dist);
			pos = pos + u;
			break;
		}
		return pos;
	}

	std::string dispPath() {
		std::string res = "Path=[";
		for (int i = 0; i < truePath.size(); i++) {
			if (i) res.push_back(',');
			res += truePath[i].to_string();
		}
		return res + "]";
	}
};

#endif