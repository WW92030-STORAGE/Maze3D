#ifndef MAZE3DNPC_NORMALEXISTING_MAZE3D_IOHWGF7FDR5DR6FTGHIUCTDXEDR6TG
#define MAZE3DNPC_NORMALEXISTING_MAZE3D_IOHWGF7FDR5DR6FTGHIUCTDXEDR6TG

#include "maze3dutils.h"
#include "maze3d.h"
#include "pathfinding.h"

enum class NPCType {
	Random,
	Pathfinder
};

struct Maze3dNPC {
	Maze3d* maze = 0; // not owned by npc
	Maze3dVec2 pos = {0.5f, 0.5f};
	float walkingSpeed = 0.1;

	Maze3dNPC(Maze3d* m = 0, Maze3dVec2 p = {0.5f, 0.5f}, float ws = 0.1) {
		maze = m;
		pos = p;
		walkingSpeed = ws;
	}

	bool isEmpty(Maze3dCell x) {
		if (!maze) return true;
		return !maze->get(x);
	}

	bool isEmpty(Maze3dVec2 x) {
		if (!maze) return true;
		return !maze->get(x);
	}

	// all arguments must be set as instance variables e.g. the walking speed.
	virtual Maze3dVec2 nextPosition() {
		float theta = rand01() * (2.0f * M_PI);
		Maze3dVec2 next = pos + (Maze3dVec2{cosf(theta), sinf(theta)} * walkingSpeed);
		if (!isEmpty(next)) return pos;
		return next;
	}

	void navigate() {
		pos = nextPosition();
	}
};

struct PathfinderNPC : public Maze3dNPC {
	Pathfinder pathfinder;
	Maze3dVec2 dest;

	PathfinderNPC(Maze3d* m = 0, Maze3dVec2 p = {0.5f, 0.5f}, float ws = 0.1) : Maze3dNPC(m, p, ws) {
		pathfinder.maze = m;
		dest = p;
	}

	bool isEmpty(Maze3dCell x) {
		if (!maze) return true;
		return !maze->get(x);
	}

	bool isEmpty(Maze3dVec2 x) {
		if (!maze) return true;
		return !maze->get(x);
	}

	// all arguments must be set as instance variables e.g. the walking speed.
	Maze3dVec2 nextPosition() {
		if (!pathfinder.maze) {
			pathfinder.maze = maze;
			dest = pos;
		}
		if (dest == pos) {
			dest = maze->getRandomPosition();
			pathfinder.pathfind(pos, dest, false);
		}

		Maze3dVec2 next = pathfinder.walk(pos, walkingSpeed);
		return next;
	}

	void navigate() {
		pos = nextPosition();
	}
};

#endif