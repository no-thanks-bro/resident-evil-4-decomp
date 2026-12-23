# What the numbered files are

Most of the game's own file names are a kind and a number. This table says what stands behind each number, and how that is known:
from a class or function name of the symbol table, from what the code does, or from a text of the disc (in quotation marks). Names
from anywhere else are not used; where the game does not tell, it says "not clear".

| files | what the number is |
| --- | --- |
| `emNN` | a kind of enemy: `cEm::id`. The module `emNN.rel` holds its code. Below 0x10 are the player and who goes with him, from 0x50 on things of a room (`EM_ID`) |
| `rNNN` | a room: the stage and the number in it, `GLOBAL_WORK::room_no`. All rooms of a part of the game are one module (`stN_N.rel`) |
| `pl_wepNN` | the weapon module `wepNN.rel`; which one a player loads for a weapon stands in the tables `wep_data_...` of `src/read.cpp` |
| `plNN` | a module for a player or a companion |
| `objNN` | a kind of object: `cObjMgr::ID` |
| `espNN` | a kind of effect: `cEsp`, made by `EspNN_Create` |
| `espgenNN` | a kind of effect generator |
| `lightNN` | how a light changes: `LightNN_Move` |
| `filterNN` | a filter over the whole picture |

## Enemies

"Lists" are the rooms in which the lists of enemies on the disc (`emleon..`, `omake..`) have this number.

| file | what it is | evidence |
| --- | --- | --- |
| `em09` | Something that turns to the player, runs at him and strikes with its hands and feet; which creature it is, is not clear. | states and blows of `cEm09`; in none of the lists of Leon's game |
| `em10` | The class of the villagers, cultists and soldiers, which the game calls Ganado. The modules em10-em17, em19-em20 and em40-em4f are built from it, each with its own `emNN_set.cpp`. | `IsGanado()`, class `cEm10` |
| `em10_light` | All that is left of a second file behind em10: functions of the headers. | its inline functions |
| `em10_set` | The villagers of em10: kinds 0, 1, 3, 4 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em11_set` | The cultists of em11: kinds 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 117, 202, 203, 206, 207, 20c, 20d, 212, 217, 222, 226, 328 |
| `em12_set` | The villagers of em12: kinds 0, 1, 3, 4 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 100, 103, 106, 107, 10a, 10c, 11a, 200, 505, 507 |
| `em13_set` | The villagers of em13: kinds 0, 1, 3, 4, 6 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 104, 10f, 11c, 225, 508 |
| `em14_set` | The cultists of em14: kinds 6, 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 204, 20f, 211, 214, 227, 510 |
| `em15_set` | The villagers of em15: kinds 0, 3, 4, 11 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 101, 105, 21a, 21b, 500, 504, 506 |
| `em16_set` | The villagers of em16: kinds 3, 4, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 11d, 223, 400, 501, 503, 50b |
| `em17_set` | The villagers of em17: kinds 0, 1, 3, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 108, 111, 113, 118 |
| `em18` | The merchant: opens his coat, sells, and dies when he is shot. | text "Merchant"; the states of `cEm18`; rooms with the merchant |
| `em19_set` | The cultists of em19: kinds 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 20d |
| `em1a_set` | The cultists of em1a: kinds 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 208, 209, 214 |
| `em1b_set` | The cultists of em1b: kinds 7, 8, 10 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 201, 20c, 50d, 50e, 50f |
| `em1c_set` | The cultists of em1c: kinds 7, 9, 10, 13 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 218, 402 |
| `em1d_set` | The soldiers of em1d: kinds 2, 14, 15, 16, 17, 18, 19, 20, 21 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 300, 320, 327, 403, 405, 40f, 411, 514, 518, 51b |
| `em1e_set` | The soldiers of em1e: kinds 6, 14, 15, 23, 25 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 301, 303, 305, 30e, 315, 316, 31d, 516 |
| `em1f_set` | The soldiers of em1f: kinds 14, 15, 16, 24 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 304, 30b, 30c, 30f, 311, 321, 330, 334, 406, 40a, 40b, 40d, 410, 512, 519, 51e |
| `em20_set` | The soldiers of em20: kinds 14, 15, 16, 17, 18, 19, 20, 21, 22 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 404, 513 |
| `em21` | The dog: caught in a trap, freed by the player, helps him against the giant. | states of `cEm21`; it looks for the giant (em2b); lists: 100, 103, 119, 505 |
| `em22` | The wolf: jumps at the player, tentacles come out of its back. | states of `cEm22`; rooms 118, 11b, 20b |
| `em23` | The crow: sits, takes off when somebody comes near, flies around. | states of `cEm23`: sits, takes off, flies, lands; lists: 100, 105, 108, 109, 20a, 30a, 502, 506 |
| `em24` | The snake: lies in wait, jumps at the player, leaves an egg behind. | states of `cEm24`: it lies as the ground does between its head and its tail; lists: 10a |
| `em25` | The parasite that sits on the neck of an enemy or walks on its own. | text "Las Plagas"; `cEm25` is made by `cEm10`; lists: 20c, 20d, 20f, 214, 217, 21a, 228, 304, 30c, 50d, 50e, 50f, 510 |
| `em26` | A large farm animal: it stands about and kicks when it is hurt; things can stand on its back. A cow fits, but no text names it. | states of `cEm26`; rooms 101, 103, 500, 505 (the village) |
| `em27` | The fish: swims away, jumps, can be taken when it drifts on the water. | states of `cEm27`; texts "Black Bass"; lists: 107, 10e, 11b |
| `em28` | The hen: picks at the ground, runs away, lays eggs. | states of `cEm28`; items "Chicken Egg"; lists: 101, 103, 400, 500, 504, 505, 506 |
| `em29` | The bats: many at once, hang under the ceiling, fly around the player and bite. | states of `cEm29`; lists: 10e, 229 |
| `em2a` | The bear trap and the mine with a wire. | states of `cEm2a`; the dog's trap; lists: 100, 105, 106, 107, 10a, 111, 113, 21a, 505, 507 |
| `em2b` | The giant, "El Gigante" in the texts: throws rocks and trees, holds the player; a parasite on its back. | text of `ss_file`; room 224 "I have to kill those giants"; lists: 119, 11e, 224, 50a |
| `em2c` | The boss of room 221: hides, strikes with a long tail and from the ceiling; can be frozen. | room 221: `appearBoss`, shutter, cold gas tanks; its name is not in the texts; lists: 221 |
| `em2d` | The flying insect that walks on walls and spits acid. The texts call such a creature Novistador, without the number. | states of `cEm2d`; rooms 205, 20a, 213, 21d |
| `em2e` | A small winged insect that sits on the floor or a wall. | states of `cEm2e`; not in the lists of Leon's game |
| `em2f` | The monster of the lake, "Del Lago" in the texts. | room 10b (boat), text of `ss_file`; states of `cEm2f`; lists: 10b |
| `em30` | Something with three parasites on its back that goes to the player or his partner; what it is, is not clear. | states of `cEm30`; only in list 8, which holds test values |
| `em31` | The boss of room 332, the last one: a body on legs with claws and eyes on them, and another half that belongs to it; the room calls it Saddler. | states of `cEm31`; room 332; lists: 332, 51e |
| `em32` | The boss of room 31b, who fights with long arms and a tail. | room 31b (container blocks); states of `cEm32`; lists: 31b |
| `em34` | An enemy with two cloths that goes to the player or his partner; what it is, is not clear. | states of `cEm34`; not in the lists of Leon's game |
| `em35` | Mendez, the chief of the village: first the whole man, then his upper half on the beams of the barn. | room 11f; text "Chief, Bitores Mendez"; lists: 11f |
| `em36` | The Regenerator: grows again, five parasites in its body that only the infrared scope shows. | text of `ss_file` (Luis' Memo 3); states of `cEm36`; lists: 306, 307, 308, 309, 30d, 310, 326, 51b |
| `em38` | Salazar in the wall: a body with a head that bites and one eye, two arms behind covers, and he himself behind a shell. | states of `cEm38`; room 228; lists: 228 |
| `em39` | Krauser: knife, guns, bow, and the arm that becomes a blade. | room 31c text "Krauser... What happened to you?"; `cEm39`; lists: 31c, 40e, 51c |
| `em3a` | The robots: two kinds fly and shoot, one walks on legs and explodes near the player. | states of `cEm3a`; room 31c; lists: 31c |
| `em3b` | Something large that walks along its way, with a rider or without, burns, falls and explodes, and crushes who stands where it treads; what it is, is not clear. | states of `cEm3b`; rooms 118, 11d, 200, 301, 502 |
| `em3c` | The living armour, a parasite in it: some stand at the wall and strike when the player goes past. | states of `cEm3c`; rooms 20e, 216; text "Four Knights shall clear the path" (212) |
| `em3d` | The helicopter that helps the player; its pilot speaks. | states of `cEm3d`; room 320; text "Mike... I'll make sure they pay!" (321); lists: 320, 518 |
| `em3f` | The boss of room 51d in Ada's story, with a long arm and a parasite; the code calls it Saddler, no text ties the name to the number. | states of `cEm3f`; lists: 51d |
| `em40_set` | The villagers and cultists of em40: kinds 0, 1, 3, 4, 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em41_set` | The villagers and cultists of em41: kinds 0, 1, 3, 4, 7, 8, 9 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em42_set` | The villagers of em42: kinds 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 502 |
| `em43_set` | The soldiers of em43: kind 14 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 51c |
| `em44_set` | The villagers of em44: kinds 0, 4, 11, 26 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; lists: 504, 511 |
| `em45_set` | The villagers of em45: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em46_set` | The villagers of em46: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em47_set` | The villagers of em47: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em48_set` | The villagers of em48: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em49_set` | The villagers of em49: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em4a_set` | The villagers of em4a: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em4b_set` | The villagers of em4b: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em4c_set` | The villagers of em4c: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em4d_set` | The villagers of em4d: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |
| `em4e` | The gun turret with an enemy at it: 0 = gatling gun, 1 = cannon. | states of `cEm4e`; room 513; lists: 513 |
| `em4f_set` | The villagers of em4f: kinds 0, 1, 3, 11, 12 of `cEm10`, with their models, weapons and sounds. | class `cEm10`, switch over `type`; in none of the lists |

The kinds of `cEm10` (`type`): 0, 1, 3, 4, 11, 12 and 26 are villagers, 7 to 10 and 13 cultists, 14 to 25 and 2 soldiers, by the rooms
in which they stand and by their weapons. 10 and 13 have a chain at each arm. Kind 6 has a model of its own; who it is, is not clear.

| file | what it is | evidence |
| --- | --- | --- |
| `emmark` | The figures of the shooting range, which stand up and fall when they are hit. | `cEmMark`; room 22c text "Shooting Range" |
| `em_ctrl` | Ways of leading an enemy: over a list of places, on patrol, on guard. | `cEmControl` and what comes from it |
| `em_wrap` | The enemies as the rooms use them: every call checks first whether the enemy is still there. | `cEmWrap` |

## Rooms

### Stage 1: the village

Evidence for the stage: the item "Treasure Map (Village)".

| room | what it is | evidence | module |
| --- | --- | --- | --- |
| `r100` | The first house by the road, the police car, the broken bridge. | text "The bridge is out" | st1_0 |
| `r101` | The village: a fight that ends when a bell rings; a tower from which the player is driven down. | text "They must be pressing against it"; `fightTask`, `bellTask` | st1_1 |
| `r102` | A place with lamps that go out when they are shot. | `lampTask` | st1_1, st1_3 |
| `r103` | The farm with the treasure and the ten dead villagers. | text "a stinkin' pool of manure"; `treasureTask` | st1_1, st1_3 |
| `r104` | A door with an indentation for a hexagonal emblem; three enemies come back when all are dead. | text "hexagonal indentation"; `reserveTask` | st1_1 |
| `r105` | A house whose locked door is opened by turning a crystal ball. | text "It's a large crystal ball" | st1_1 |
| `r106` | The way on which the rock rolls after the player. | `rockTask` | st1_1 |
| `r107` | A hut with a shelf, beside the water with the fish. | `setWaterTask`, `openShelf` | st1_1 |
| `r108` | The graveyard at the church: the dial with the insignias, the bell. | text "3 family insignias" | st1_1, st1_3 |
| `r109` | A gate behind which something growls. | text "I can hear something growling" | st1_1 |
| `r10a` | The church lake: enemies on the shore. | text "Church Lake" | st1_1 |
| `r10b` | The lake: the fight against its monster from the boat. | `bossTask`, `setFish` | st1_1 |
| `r10c` | The waterfall: the lever that stops the water, boxes on ropes, the hole behind it. | `waterTask`; text "current is too strong" | st1_2 |
| `r10d` | A store of the merchant. | text "Where'd he get all this artillery?" | st1_2 |
| `r10e` | A second store of the merchant. | text "enough weapons here" | st1_2 |
| `r10f` | The cable cars out of the village, and the lift. | `rideTask`, `gondolaEmTask` | st1_3 |
| `r111` | The village at night: the gate is boarded up. | text "gate's been boarded" | st1_3 |
| `r112` | Room 102 again, in the thunderstorm. | `thunderTask`, `lampTask` | st1_3 |
| `r113` | The farm at night: Ashley climbs over and opens the door. | `doorAshleyTask` | st1_3 |
| `r117` | The church inside: the three coloured lights that make a picture. | `lightTask`; text "What color light" | st1_3 |
| `r118` | The graveyard at the church at night. | text "3 family insignias"; `lightningOn` | st1_3 |
| `r119` | The giant that breaks the huts, with the dog that helps. | `bossTask`, `helperTask`, `breakHut` | st1_2 |
| `r11a` | The shore of the lake at night: enemies who come again. | text "Church Lake" | st1_2 |
| `r11b` | The boat over the lake at night. | `boatTask`, `emSceneTask` | st1_2 |
| `r11c` | The house in which Luis helps the player against the villagers. | `fightTask`; text "Which gate will you open?" | st1_3 |
| `r11d` | The way with two gates, where Ashley can hide. | text Ashley, "that hag's neck must be the key" | st1_3 |
| `r11e` | The way on which two walls must be broken while a giant is there; two rocks to shoot down. | `breakTask`, `rockTask`; text "Maybe the key's around here somewhere" | st1_3 |
| `r11f` | The burning barn in which the player fights Mendez (em35). | `setFire`, `bossTask`, `upperTask` | st1_3 |
| `r120` | The opening: only the film and the start of the game. | `R120Event` | st1_0 |

### Stage 2: the castle

Evidence for the stage: the item "Treasure Map (Castle)".

| room | what it is | evidence | module |
| --- | --- | --- | --- |
| `r200` | The castle for the first time: the bridge goes up, a torch lights the barrels. | text "Going back to the village"; `gateLook` | st2_0 |
| `r201` | The prison and the wall with the picture in three parts. | text "A prison perhaps?"; `pieceTask` | st2_0 |
| `r202` | The way under the catapults, with a tower and a handle. | `catapultTask`, `towerTask`, `handleTask` | st2_0 |
| `r203` | The hall where the player finds Ashley again. | `ashleyEvent`, `gatherTask` | st2_0 |
| `r204` | The hall with the praying enemies and the two ropes. | `viewTask`, `gateTask` | st2_1 |
| `r205` | The corridor with the blades and the water that drains. | `bladeTask`, `drainWater` | st2_1 |
| `r206` | The room where Ashley is held by three shackles that Leon shoots off; then the player plays Ashley. | `ashleyTask`, `changePlayer` | st2_1 |
| `r207` | The hall with the golden and the platinum sword in the plates. | text "mounted on the gold plate" | st2_0 |
| `r208` | The bridge with the two handles that Ashley turns while enemies come. | text "Who will operate?" | st2_0 |
| `r209` | The great hall with the lifting walls, the leader and the gallery key. | text "You used the Gallery Key"; `leaderTask` | st2_1 |
| `r20a` | The wall over which Ashley is lifted. | `doorEvent` | st2_1 |
| `r20b` | The hall of two moons: the case for the crest. | text "Two Moons Make One" | st2_1 |
| `r20c` | A hall with a grating that goes up and down and the bell to ring. | text "Bread begins the meal of life"; `targetTask` | st2_1 |
| `r20d` | The part that Ashley plays, with low passages, grating and lanterns; the turning statue. | text "Turn the dais?"; `crawlTask` | st2_1 |
| `r20e` | The picture of eight stones that Ashley pushes to their places. | `puzzleEvent`; text "symbol of some sort" | st2_1 |
| `r20f` | The gate with the wheel; enemies as the player goes on. | `turnValve`, `enemyTask` | st2_1 |
| `r210` | The lift on a wheel that Ashley and the player use together. | `liftUp`, `doorPush` | st2_0 |
| `r211` | The door with the two grails. | text "A toast to our Royal Majesty" | st2_2 |
| `r212` | The room of four knights: switches in the floor, the ceiling that comes down, the drill. | text "Four Knights shall clear the path" | st2_2 |
| `r213` | The turning bridge that hangs on chains, with a nest above it. | `chainDamage`, `nestTask`; text "It's a lever for the bridge" | st2_2 |
| `r214` | The hall with the catapults and the lever that turns the bridge. | text "lever to rotate the brigde" | st2_2 |
| `r215` | The trap in which the button has to be pressed in time. | `escapeOk` | st2_2 |
| `r216` | The enemies on turning poles that guard the Queen's Grail. | text "wrath of evil"; `battleTask` | st2_2 |
| `r217` | The clock tower whose gears are jammed. | text "Something's jammed in the gears" | st2_2 |
| `r218` | A room with bells in which the player is locked in with two enemies. | `bellTask`, `closeTask` | st2_2 |
| `r219` | A door that the two push open together. | `doorPush` | st2_2 |
| `r21a` | The offering to the lion: the trap with the ceiling that crushes. | text "Up ahead rests the offering to the lion" | st2_3 |
| `r21b` | A train that stops on its way, with two switches. | `stopTask`, `switchTask` | st2_3 |
| `r21d` | The mirrors that turn a light, the block with spikes, the lift. | text "The two lights shall shine" | st2_3 |
| `r220` | The lift with a door of two halves. | `liftTask` | st2_3 |
| `r221` | The elevator shaft and its power, with a boss (em2c) that can be frozen. | text "It's a power unit"; `bossBgmTask` | st2_3 |
| `r222` | The cage and the gates over the bridge with chains, which the player shoots. | `chainTask`, `fallCage` | st2_0 |
| `r223` | The trolley and the rock that has to be blown up. | text "lever to move the trolley" | st2_3 |
| `r224` | The pit where the two giants fall in. | text "kill those giants"; `dropGiant` | st2_3 |
| `r225` | The lion's sacrifice: the wheel door and the small lift. | text "Offer the sacrifice to the lion" | st2_3 |
| `r226` | The giant statue that walks after the player over the bridge. | `startRobo`, `bridgeTask` | st2_3 |
| `r227` | The lift that is too heavy, and the barrel that rolls. | text "over the load capacity" | st2_3 |
| `r228` | The fight against Salazar. | `bossTask`; em38 | st2_3 |
| `r229` | The room with the lava; a radio message. | `radioTask`, `setTexBlend` | st2_3 |
| `r22a` | The ladder at the end of the chapter. | `ladderTask`, `SceSetChapterEnd` | st2_3 |
| `r22b` | A short way at the end of the chapter. | end of the chapter | st2_3 |
| `r22c` | The shooting range of the merchant, with the bottle caps to win. | text "Shooting Range" | st2_4 |

### Stage 3: the island

Evidence for the stage: the item "Treasure Map (Island)".

| room | what it is | evidence | module |
| --- | --- | --- | --- |
| `r300` | The island: the beam that is turned over mirrors. | text "reflector rotates" | st3_0 |
| `r301` | The gate of the first yard, opened from behind. | `openGateTask`, `breakWallTask` | st3_0 |
| `r303` | A room with rotten meat, a locker, and an enemy who throws something over. | text "This meat's rotten"; `openLocker`, `fallTask` | st3_0 |
| `r304` | A room with a camera and a locker, where two enemies wait. | text "They've turned off the camera" | st3_0 |
| `r305` | The shutter from behind which enemies shoot. | `shutterTask` | st3_0 |
| `r306` | The doors with the card keys, one of them the freezer. | text "card key"; freezer | st3_0 |
| `r307` | The laboratory with the panel of lamps. | text "autopsy"; `panelTask` | st3_0 |
| `r308` | The freezer room: the frozen bodies and the machine. | text "cryogenic device" | st3_0 |
| `r309` | A room in which an enemy breaks out who carries a key on his back. | `startTask`, `keyTask` | st3_0 |
| `r30a` | A lift; the radio signal is jammed. | text "The radio signal's being jammed"; `moveLift` | st3_0 |
| `r30b` | The waste dump with the crane. | text "operating the overhead crane" | st3_0 |
| `r30c` | The place where Ashley is locked in. | text "get her out of here"; `meetEvent` | st3_0 |
| `r30d` | The heavy door with two cranks for two people. | text "levers on both sides of the door" | st3_1 |
| `r30e` | A room with other enemies on the way back than at first. | `setEnemies` | st3_0 |
| `r30f` | The ride on the bulldozer that Ashley drives. | text "hurry back to the bulldozer" | st3_1 |
| `r310` | The boxes that the two push over the edge. | `pushBox0`, `hideLid0` | st3_1 |
| `r311` | The wrecking ball that breaks the wall. | text "control panel for the wrecking ball" | st3_1 |
| `r312` | The second door with two cranks. | text "levers on both sides of the door" | st3_1 |
| `r315` | The place where Leon and Ashley land after the fall. | text "This thing's totaled"; `playerLand`, `ashleyLand` | st3_2 |
| `r316` | A yard in the rain and the house beside it. | `insideTask`, `ambushTask` | st3_2 |
| `r317` | The meeting with Krauser: the fight of buttons. | `pushButton0` | st3_2 |
| `r318` | The passage with the laser beams. | `laserTask` | st3_2 |
| `r31a` | The lift that comes from room 318. | `R31aInit` | st3_2 |
| `r31b` | The three blocks that fall down one after the other, with the boss em32. | text "container-rig"; `bossTask` | st3_2 |
| `r31c` | The ruins: the last fight against Krauser. | text "Krauser... What happened to you?" | st3_2 |
| `r31d` | A place with a view of a door on the other side. | text "door in the distance" | st3_2 |
| `r320` | The way with the helicopter: guns, tower and gates. | `moveHeliTarget`; em3d | st3_3 |
| `r321` | What is left behind after a scene: a moving object and its effect. | text "Mike... I'll make sure they pay!"; `eventS00` | st3_3 |
| `r325` | A scene; then the player goes on from another place. | `R325EventS00` | st3_3 |
| `r326` | A place with a body that begins to move when it is touched. | text "What the hell is this thing...?"; `objTask` | st3_3 |
| `r327` | The electronic locks with the card key. | text "release the 2 electronic locks" | st3_3 |
| `r328` | A room with nothing of its own; what it is is not clear. | only an empty `Init` and `Main` | st3_3 |
| `r329` | A room with an event that moves one object. | text "What were they going to do to her?" | st3_3 |
| `r330` | A machine with a number and lines on its screen. | text "I have no idea how this thing works" | st3_3 |
| `r331` | A room with two events. | `eventS00` | st3_3 |
| `r332` | The last fight (em31), on floors that open, with cranes. | text "The emergency system has been deactivated"; `craneTask`, `hatchTask` | st3_3 |
| `r333` | The way out on the jet-ski, and the end of the game. | text "Jet-ski Key"; `rideOn`, `ending` | st3_3 |
| `r334` | The second half of the ride on the bulldozer. | `bullTask` | st3_1 |

### Stage 4: the Mercenaries (400 to 404), then Ada's mission for the five samples

| room | what it is | evidence | module |
| --- | --- | --- | --- |
| `r400` | The Mercenaries, first place. | text "The Mercenaries"; `src/mercenaries.cpp` | st4_0 |
| `r402` | The Mercenaries, second place, with the gate. | `gateTask`; `src/mercenaries.cpp` | st4_0 |
| `r403` | The Mercenaries, third place, with the rope to slide down. | `src/mercenaries.cpp` | st4_0 |
| `r404` | The Mercenaries, fourth place. | `src/mercenaries.cpp` | st4_0 |
| `r405` | The start of Ada's mission: collect five samples. | text "Collect 5 Plaga Samples" | st4_0 |
| `r406` | The part with the locked door and the wall that only an explosion breaks. | text "another way into the complex" | st4_0 |
| `r40a` | The room after 406, to which the player falls. | `playerLand` | st4_0 |
| `r40b` | A room with one item and three enemies. | `lookItem` | st4_0 |
| `r40c` | A room with a locked box. | `openLockBox` | st4_0 |
| `r40d` | The control room with the locks of the doors. | text "security control panel" | st4_0 |
| `r40e` | The place where Ada calls the chopper; a boss, and the end of her mission. | text "I can contact my evac chopper"; `bossTask`, `escape` | st4_0 |
| `r40f` | The gate with the control panel. | text "control panel for the door" | st4_0 |
| `r410` | A room with an open box. | `openedBox` | st4_0 |
| `r411` | The room whose door opens when the first enemy is dead. | `waitEnemies` | st4_0 |

### Stage 5: Ada's story "Separate Ways"

| room | what it is | evidence | module |
| --- | --- | --- | --- |
| `r500` | The village at the start of Ada's story. | text "Do the cows actually drink"; `startTask` | st5_0 |
| `r501` | The way to the church. | text "I have to get to the church" | st5_0 |
| `r502` | The church and the graveyard with the dial, by night. | text "3 family insignias" | st5_0 |
| `r503` | The church inside with the coloured lights and turning dials. | text "What color light" | st5_0 |
| `r504` | The village again, with villagers, then soldiers. | `villagerTask`, `soldierTask` | st5_0 |
| `r505` | The farm with the pit. | text "The stench is overpowering" | st5_0 |
| `r506` | A house whose locked door is opened by turning a crystal ball, as room 105. | text "It's a large crystal ball" | st5_0 |
| `r507` | A place with a barn and enemies who come again. | `checkBarnEm` | st5_0 |
| `r508` | The gondolas that need a key. | text "lift needs a key" | st5_0 |
| `r509` | A room that ends the mission at one place. | `missionEnd` | st5_0 |
| `r50a` | The fight against the giants. | `breakTask`, `bgmTask` | st5_0 |
| `r50b` | A room with an enemy who carries the item. | `setCarrier` | st5_0 |
| `r50c` | A room that ends the mission; a voice of the one who waits. | `missionEnd`, `voiceTask` | st5_0 |
| `r50d` | A room with an item and enemies that change. | `itemTask`, `setEnemies` | st5_0 |
| `r50e` | A hall whose door opens when few enemies are left and the player has the four items. | `enemyTask`, `doorTask` | st5_0 |
| `r50f` | The room with the grating, as room 20c, and the box with an indentation. | text "Bread begins the meal of life" | st5_0 |
| `r510` | The place where Leon fights in the distance. | `leonTask` | st5_0 |
| `r511` | A room with nothing of its own but the enemies of the list. | text "radio signal's being jammed" | st5_0 |
| `r512` | A room with waves of enemies. | `enemyTask0` | st5_0 |
| `r513` | The two gun batteries and their activation keys. | text "gun battery" | st5_0 |
| `r514` | A room with waves of enemies and a door. | `enemyTask0`, `doorLook` | st5_0 |
| `r515` | The place with the broken bulldozer. | text "bulldozer is broken" | st5_0 |
| `r516` | A room to which the player falls, with a box. | `playerTask` | st5_0 |
| `r517` | A room with an escape by button. | `escapeOk` | st5_0 |
| `r518` | The levers that move the walls, and the rope to swing on. | `ropeTask`, `lever1Task` | st5_0 |
| `r519` | A room with one effect and three enemies. | `enemyTask` | st5_0 |
| `r51a` | Room 325 again, with the door shut behind. | `R325EventS00` | st5_0 |
| `r51b` | The dead body that must not be touched. | text "No way I'm touching that!" | st5_0 |
| `r51c` | Three fights one after the other against the same man. | `battleTask` | st5_0 |
| `r51d` | The fight against the boss em3f. | `startTask`, `endTask` | st5_0 |
| `r51e` | The last two minutes: the bomb, the boss, the way out. | text "time bomb"; `countTask` | st5_0 |
| `r51f` | The film browser: the scenes by category. | `browserTask` | st5_0 |
| `r530` | A room with nothing of its own; what it is is not clear. | only an empty `Init` and `Main` | st5_0 |
| `r531` | A room with nothing of its own; what it is is not clear. | only an empty `Init` and `Main` | st5_0 |
| `r532` | The gondolas that go past, with enemies on them. | `rideTask` | st5_0 |
| `r533` | A room with nothing of its own; what it is is not clear. | only an empty `Init` and `Main` | st5_0 |
| `r534` | A room with nothing of its own; what it is is not clear. | only an empty `Init` and `Main` | st5_0 |

## Weapons

Item numbers are those of the texts of `Core.dat`; `weaponTbl` in `src/item.cpp` ties them to the weapon numbers.

| file | what it is | evidence |
| --- | --- | --- |
| `pl_wep00` | Leon without a weapon: his empty hand. | `cObjHand` |
| `pl_wep01` | The Punisher in Leon's hand. | `ID_FN57`, item 0x21 |
| `pl_wep02` | The Handgun in Leon's hand; the module also holds the Red9 and its stock. | `ID_RUGER`, items 0x23 and 0x25 |
| `pl_wep03` | The Red9 with nothing of its own in the hand; this file is in a module that nobody loads. | `obj_mauser` is in wep02 |
| `pl_wep04` | The Blacktail in Leon's hand. | `cObjXd9`, item 0x27 |
| `pl_wep05` | The Broken Butterfly in Leon's hand. | `cObjCivilian`, item 0x29 |
| `pl_wep06` | The Killer7 in Leon's hand. | `cObjGovernment`, item 0x2A |
| `pl_wep07` | The Shotgun in Leon's hand. | `cObjShotgun`, item 0x2C |
| `pl_wep08` | The Striker in Leon's hand. | `cObjStriker`, item 0x2D |
| `pl_wep09` | The Rifle in Leon's hand. | `obj_sniper`, item 0x2E |
| `pl_wep10` | The semi-automatic Rifle in Leon's hand. | `obj_hksniper`, item 0x2F |
| `pl_wep11` | The TMP in Leon's hand. | `ID_MACHINEGUN`, item 0x30 |
| `pl_wep12` | The Chicago Typewriter in Leon's hand. | `ID_TOMPSON`, item 0x34 |
| `pl_wep13` | The Rocket Launcher in Leon's hand. | `ID_LAUNCHER`, item 0x35 |
| `pl_wep14` | The Mine Thrower in Leon's hand: how he aims, shoots and reloads it. | `obj_mine`, item 0x36 |
| `pl_wep15` | The Handcannon in Leon's hand. | `cObjMagnum`, item 0x37 |
| `pl_wep16` | The knife in Leon's hand. | `cObjKnife`, item 0x38 |
| `pl_wep17` | The Matilda in Leon's hand: how he aims, shoots and reloads it. | `obj_vp70`, item 0x03 |
| `pl_wep19` | What Leon throws: grenades and eggs. | `cObjHandGre`, items 0x01, 0x02, 0x0E, 0x08 to 0x0A |
| `pl_wep26` | A second knife; the table of the weapon files does not use it. | `cObjKnife`, `src/read.cpp` |
| `pl_wep27` | A machine gun of its own; the table of the weapon files does not use it. | `cObjMachinegun`, `src/read.cpp` |
| `pl_wep28` | Krauser's Bow. | `cObjBow`, item 0x52, `wep_data_klauser` |
| `pl_wep29` | The TMP in the hand of Hunk or Wesker. | `ID_MACHINEGUN`, `wep_data_hunk`, `wep_data_wesker` |
| `pl_wep30` | What Ada throws: grenades and eggs. | `cObjHandGre`, `wep_data_ada` |
| `pl_wep33` | The Riot Gun in Leon's hand. | `cObjShotgun`, item 0x94 |
| `pl_wep34` | Ada without a weapon: her empty hand. | `cObjHand`, `wep_data_ada` |
| `pl_wep35` | Hunk without a weapon: his empty hand. | `cObjHand`, `wep_data_hunk` |
| `pl_wep36` | Krauser without a weapon: his empty hand. | `cObjHand`, `wep_data_klauser` |
| `pl_wep37` | Wesker without a weapon: his empty hand. | `cObjHand`, `wep_data_wesker` |
| `pl_wep38` | The Punisher in Ada's hand; the class of the weapon is that of the Handgun. | `cObjRuger`, `wep_data_ada` 1 |
| `pl_wep39` | The TMP in Ada's hand. | `cObjMachinegun`, `wep_data_ada` |
| `pl_wep40` | The semi-automatic Rifle in Ada's hand. | `cObjHkSniper`, `wep_data_ada` |
| `pl_wep41` | What Hunk and Wesker throw: grenades and eggs. | `cObjHandGre`, `wep_data_hunk`, `wep_data_wesker` |
| `pl_wep42` | What Krauser throws: the Flash Grenade. | `cObjHandGre`, `wep_data_klauser` 0x17 |
| `pl_wep43` | The Handgun in Wesker's hand. | `ID_RUGER`, `wep_data_wesker` |
| `pl_wep44` | The Killer7 in Wesker's hand. | `cObjGovernment`, `wep_data_wesker` |
| `pl_wep45` | A grenade of Wesker's own; the table puts it at the number of the Blacktail. | `cObjHandGre`, `wep_data_wesker` 4 |
| `pl_wep46` | A Rocket Launcher as pl_wep13; no table of the weapon files uses it. | `ID_LAUNCHER`, `src/read.cpp` |
| `pl_wep47` | A semi-automatic Rifle of Wesker's; the table puts it at the number of the Broken Butterfly. | `cObjHkSniper`, `wep_data_wesker` 5 |
| `pl_wep48` | The Shotgun in Ada's hand. | `cObjShotgun`, `wep_data_ada` |
| `pl_wep49` | The Chicago Typewriter in Ada's hand. | `cObjTompsonAda`, `wep_data_ada` |
| `pl_wep50` | Ada's Bowgun: the bow, the arrow, and how she aims and shoots. | `cObjAdaBow`, item 0x10 |
| `pl_wep51` | The P.R.L. 412 in Leon's hand. | `ID_LASER`, item 0x41 |
| `pl_wep54` | The Blacktail in Ada's hand. | `cObjXd9`, `wep_data_ada` |

| file | what it is | evidence |
| --- | --- | --- |
| `pl_handgun` | What the player does with a handgun in the hand: takes it up, aims, shoots, reloads. | modules wep01, 02, 04, 05, 06, 15, 38, 43, 44, 54 |
| `pl_shotgun` | What the player does with a shotgun in the hand. | modules wep07, 08, 33, 48 |
| `pl_rifle` | What the player does with a rifle in the hand, with the view through the scope. | modules wep09, 10, 40, 47 |
| `pl_machine` | What the player does with a machine gun in the hand. | modules wep11, 12, 27, 29, 39, 49 |
| `pl_rocket` | What the player does with the rocket launcher in his hands. | modules wep13, 46 |
| `pl_grenade` | What the player does with a grenade or an egg in the hand: lifts the arm, throws. | modules wep19, 30, 41, 42, 45 |
| `pl_knife` | What the player does with the knife in the hand. | modules wep16, 26 |
| `pl_bow` | What Krauser does with his bow. | module wep28 |
| `pl_adabow` | What Ada does with her bow. | module wep50 |
| `pl_laser` | What Leon does with the P.R.L. 412: charges it and shoots. | module wep51 |
| `obj_fn57` | The Punisher as an object: its models, its motions, its shots. | `cObjFn57`, module wep01 |
| `obj_ruger` | The Handgun as an object, with its silencer. | `cObjRuger`, item 0x23 |
| `obj_mauser` | The Red9 as an object, with its stock. | `cObjMauser`, item 0x25 |
| `obj_civilian` | The Broken Butterfly as an object. | `cObjCivilian`, item 0x29 |
| `obj_sniper` | The Rifle as an object. | `cObjSniper`, item 0x2E |
| `obj_hksniper` | The semi-automatic Rifle as an object. | `cObjHkSniper`, item 0x2F |
| `obj_machinegun` | The TMP as an object. | `cObjMachinegun`, item 0x30 |
| `obj_tompson` | The Chicago Typewriter as an object. | `cObjTompson`, item 0x34 |
| `obj_mine` | The Mine Thrower as an object. | `cObjMine`, item 0x36 |
| `obj_vp70` | The Matilda as an object. | `cObjVp70`, item 0x03 |
| `obj_laser` | The P.R.L. 412 as an object. | `cObjLaser`, item 0x41 |

## Players and companions

| file | what it is | evidence |
| --- | --- | --- |
| `pl_ada` | Ada as the player (module pl02). | `cPlAda` |
| `pl_hunk` | Hunk as the player (module pl06). | `cPlHunk` |
| `pl_klauser` | Krauser as the player, whose left arm turns into a blade for a while (module pl0a). | `cPlKlauser`; room 400 text "Transform Krauser's arm" |
| `pl_blade` | What Krauser does with the blade of his arm. | module pl0a |
| `pl_wesker` | Wesker as the player (module pl0d); room 400 text "Albert Wesker has returned". | `cPlWesker` |
| `pl03` | Somebody who runs after the player; who it is, is not clear. No other part of the game asks for it by name. | `cPl03` |
| `pl0e` | The jet-ski and who sits on it (room 333). | room 333, item 0x88 "Jet-ski Key"; emleon07 has 0x0E there |
| `pl0f` | The boat and who sits in it (rooms 10b, 10d, 10e, 11b). | emleon00, emleon01 have 0x0F there |
| `pl_luis` | Luis, who fights at the player's side in room 11c. | room 11c; module pl14 |
| `pl_subleon` | Leon as a companion who fights by himself (module pl1a). | module pl1a |
| `sub_leon` | Leon as the partner (module pl10). | `cSubLeon` |
| `sub_ashley` | Ashley as the partner (module pl11). | `cSubAshley` |
| `sub_ada` | Ada as the partner (module pl12). | `cSubAda` |

## Objects

The kinds are made in `cObjMgr::construct` (`src/obj.cpp`); what each one does is its `move()`.

| file | what it is |
| --- | --- |
| `obj00` | A thing in a hand or on a body: an event or an enemy lets it fall. |
| `obj01` | What an enemy throws or lets fall. |
| `obj02` | A part of the scenery that turns or swings. |
| `obj03` | A model whose parts go round along a path, one behind the other, like a chain. |
| `obj04` | A model as an effect. |
| `obj05` | A model as an effect that breaks into its parts. |
| `obj06` | A box as an object; it does nothing by itself. |
| `obj08` | Something that an enemy throws or shoots. |
| `obj09` | A box that falls, rolls, swims and is pushed away by the player. |
| `obj10` | What a weapon throws off: grenades, magazines, cartridges. |
| `obj12` | What an enemy holds in its hand; it is thrown or falls when the enemy dies. |
| `obj13` | The ladder: the player climbs it, pushes it over and puts it up again. |
| `obj14` | The bell that swings on its frame when it is hit. |
| `obj15` | The gatling gun on a stand that an enemy shoots with. |
| `obj16` | The parasite that comes out of the neck of an enemy. |
| `obj18` | A model of an event: a person or a thing in a hand. |
| `obj19` | An item that lies in the room. |
| `obj1b` | The spear of the boat: held, thrown, in a body, or on the ground. |
| `obj1c` | An island that floats on the water; it slides away after a crash. |
| `obj1d` | A chain between two parts of an enemy. |
| `obj20` | A model that only an enemy's collision needs. |
| `obj26` | A model that grows when it appears and shrinks and fades when it vanishes; it may follow another model. |
| `obj41` | An arm of em3f, or what it throws with it. |
| `obj_bull` | The bulldozer that Ashley drives in rooms 30f and 334. |
| `obj_missile` | The missile of a helicopter or robot. |
| `obj_pillar` | A stone pillar that a giant enemy breaks, or throws at the player. |
| `obj_subwep` | What the player throws: grenades, fire bottles, flashes and eggs. |
| `obj_yagura` | The tower of wood that shakes when something hits it. |

## Effects

What an effect does is its `move()`, its `Trans` and the work that `SetFreeWork` fills from the effect file.

| file | what it is |
| --- | --- |
| `esp00` | A plain sprite: moves by its values and shows its picture. |
| `esp01` | A strip along the way of something that was thrown. |
| `esp02` | A flat sprite with a direction of its own. |
| `esp03` | A line along the way the effect has gone. |
| `esp04` | A picture that covers the screen. |
| `esp05` | An effect that floats, like dust. |
| `esp06` | An effect that moves along a path. |
| `esp07` | An effect that falls and jumps up from the ground, like a cartridge case. |
| `esp08` | A square whose picture is repeated and moves. |
| `esp09` | Something bright that leaves a trace. |
| `esp0a` | A light with a trace. |
| `esp0b` | Shakes, like the air around a flame. |
| `esp0c` | An effect that starts another effect on the ground, or on the water. |
| `esp0d` | An effect that does nothing. |
| `esp0e` | The flare of a lamp. |
| `esp0f` | An effect that does nothing. |
| `esp10` | An effect that is put on the ground, or on the water. |
| `esp11` | An effect whose work is set but that draws nothing of its own. |
| `esp12` | A sprite that draws a band behind it. |
| `esp13` | An effect that does nothing. |
| `esp14` | A reflection on the ground, long towards the camera. |
| `esp15` | Snow or dust everywhere around the camera. |
| `esp16` | A string that hangs down from a place, or between two. |
| `esp17` | An effect that stays in front of the camera. |
| `esp18` | Air that shimmers, drawn from the picture behind it. |
| `esp19` | A line to a point, like the one of a laser sight. |
| `esp1a` | An effect that comes out of the line between two parts of a model. |
| `esp1b` | A sprite whose work holds a number from 2 to 64 and three vectors; what they are for is not clear. |
| `esp3f` | Memory for other effects: a sprite that is not drawn, with more of them behind it. |
| `esp40` | An effect that floats on the water. |
| `esp41` | An effect that is pushed away by the player. |
| `esp42` | An effect that does nothing and cannot be made. |
| `esp43` | An effect that does nothing and cannot be made. |
| `esp44` | An effect that calls a sound of the room. |
| `esp45` | A light that spreads over the picture. |
| `esp46` | The glare filter. |
| `esp47` | A sprite in screen coordinates that comes back on the other side. |
| `esp48` | An effect that swings. |
| `esp49` | An effect that fades just below the surface of the water, and ends there. |
| `esp4a` | An effect that shakes the camera. |
| `esp4b` | An effect that begins with a given picture, or with any. |
| `esp4c` | The surface of the water (espgen45) with other colors and sizes. |
| `esp4d` | Waves on the water. |
| `esp4e` | A flag or a curtain that moves in the wind. |
| `esp4f` | An effect that disappears in an area of the room. |

## Effect generators

From `EspgenNN_Move`.

| file | what it is |
| --- | --- |
| `espgen00` | Makes the effect of one line of an effect file again and again. |
| `espgen01` | The reflections of a light in the lens. |
| `espgen02` | Makes an effect again and again along a path. |
| `espgen10` | Makes the effects of a table one after the other. |
| `espgen40` | A kind of generator that does nothing. |
| `espgen42` | A surface of water. |
| `espgen43` | A surface of sand. |
| `espgen44` | Turns a filter on as long as it lives: rain, or one that does nothing any more. |
| `espgen45` | The water around the player or the camera, with waves. |

## Lights

From `LightNN_Move`.

| file | what it is |
| --- | --- |
| `light01` | A light that flickers. |
| `light02` | A light that swells and fades like a wave. |
| `light03` | A light whose direction turns by a fixed angle every frame. |
| `light04` | A kind of light that never moves. |
| `light05` | A light whose brightness follows a path. |
| `light06` | A light that fades in or out. |
| `light07` | A far light whose direction turns. |
| `light08` | A spot light that follows a part of an enemy. |
| `light10` | A light that dies away after some time. |

## Filters

From `Draw()` of each class `FILTERNN`.

| file | what it is |
| --- | --- |
| `filter00` | Blurs the picture with the one before, spreads it from a point, or changes its contrast. |
| `filter01` | Blurs what is far from the camera. |
| `filter03` | The glare: spreads the bright parts of the picture. |
| `filter05` | A filter that does nothing any more. |
| `filter06` | Rain in front of the camera. |
| `filter07` | The heat sight: the brightness of the picture turned into colours. |
| `filter09` | Lays an older picture of the screen over the new one. |
| `filter0a` | Blurs the picture where a mask texture says so. |
| `filter0c` | The fog, by the depth of each point. |
| `filter0d` | Lays a picture of the screen, taken once and blurred, over the new ones. |
