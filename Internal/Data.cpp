#include "pch.h"
#include <Windows.h>
#include <cstdio>
#include <cstdint>
#include "InternalMemory.h"
#include "Offsets.h"


static uint64_t il2cpp_base = 0xb1a82000;

static uint32_t FollowChain() {

	uint32_t base = 0;
	if (!Mem::Read<uint32_t>(il2cpp_base + Offsets::initbase, base) || base == 0) {
		return 0;
	}

	uint32_t facade = 0;
	if (!Mem::Read<uint32_t>(base, facade) || facade == 0) {
		return 0;
	}

	uint32_t statics = 0;
	if (!Mem::Read<uint32_t>(facade + Offsets::StaticClass, statics) || statics == 0) {
		return 0;
	}

	uint32_t game = 0;
	if (!Mem::Read<uint32_t>(statics + 0x0, game) || game == 0) {
		return 0;
	}

	uint32_t match = 0;
	if (!Mem::Read<uint32_t>(game + Offsets::CurrentMatch, match) || match == 0) {
		return 0;
	}

	uint32_t Player = 0;
	if (!Mem::Read<uint32_t>(game + Offsets::LocalPlayer, Player) || Player == 0) {
		return 0;
	}

	return Player;
}


static uint16_t ReadHealth(uint32_t Player) {

	
	uint32_t data = 0;
	if (!Mem::Read<uint32_t>(Player + Offsets::Player_data, data) || data == 0) {
		return 0;
	}
	
	uint32_t poolobj = 0;
	if (!Mem::Read<uint32_t>( data + 0x8, poolobj) || poolobj == 0) {
		return 0;
	}

	uint32_t pool = 0;
	if (!Mem::Read<uint32_t>(poolobj + 0x10, pool) || pool == 0) {
		return 0;
	}

	uint16_t health = 0;
	if (!Mem::Read<uint16_t>(pool + 0x10, health)) {
		return 0;
	}

	return health;

}


namespace data {

	void Work() {
		printf("welcome \n");
		printf("working\n");
		printf("waiting for match\n");
		uint16_t lasthealth = -999;

		while (true) {
			uint32_t player = FollowChain();

			if (player != 0) {
				
				uint16_t health = ReadHealth(player);
				
				if (health != lasthealth) {
					
					printf("player= 0x%X || health = %d\n", player,  health);
					lasthealth = health;
				}

			
			}

			Sleep(100);


		}

	}

}
