#ifndef MAZE3D_WORLD_NORMALEXISTING_WIOGQEHGOQPGBOIYGUQOHDEBI
#define MAZE3D_WORLD_NORMALEXISTING_WIOGQEHGOQPGBOIYGUQOHDEBI

#include "maze3dutils.h"
#include "maze3d.h"
#include "pathfinding.h"
#include "maze3dnpc.h"
#include <vector>
#include <memory>

// A stronger Maze3d struct to deal with NPC behavior.

struct Maze3dWorld {
	Maze3d maze;
	std::vector<std::unique_ptr<Maze3dNPC>> npcs;

	Maze3dWorld() {
		maze = Maze3d(4, 4);
	}
	Maze3dWorld(Maze3d mz) {
		maze = mz;
	}

	void addNPC(Maze3dCharacter c, NPCType npcType = NPCType::Pathfinder, float walkingSpeed = 0.1) {
		std::unique_ptr<Maze3dNPC> npc(new PathfinderNPC());
		if (npcType == NPCType::Random) npc = std::unique_ptr<Maze3dNPC>(new Maze3dNPC());

		npc->pos = c.pos;
		npc->maze = &maze;
		npc->walkingSpeed = walkingSpeed;

		maze.characters.push_back(c);
		npcs.push_back(std::move(npc));
	}

	void updateNPCs() {
		for (int i = 0; i < npcs.size() && i < maze.characters.size(); i++) {
			npcs[i]->navigate();
			maze.characters[i].pos = npcs[i]->pos;
		}
	}
};

#endif