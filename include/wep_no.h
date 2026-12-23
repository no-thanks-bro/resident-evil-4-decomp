#ifndef WEP_NO_H
#define WEP_NO_H

/* The weapons: GLOBAL_WORK::wep_no, and cDmgInfo::kind = what hit. A name is that of the weapon's class (cObjRuger); behind it
   the item. From 26 on most numbers only say what hit, they are those of the modules pl_wepNN. */
enum WEP_NO {
    WEP_NONE = 0,
    WEP_FN57 = 1,               /* Punisher */
    WEP_RUGER = 2,              /* Handgun */
    WEP_MAUSER = 3,             /* Red9 */
    WEP_XD9 = 4,                /* Blacktail */
    WEP_CIVILIAN = 5,           /* Broken Butterfly */
    WEP_GOVERNMENT = 6,         /* Killer7 */
    WEP_SHOTGUN = 7,
    WEP_STRIKER = 8,
    WEP_SNIPER = 9,             /* Rifle */
    WEP_HK_SNIPER = 10,         /* Rifle (semi-auto) */
    WEP_MACHINEGUN = 11,        /* TMP */
    WEP_TOMPSON = 12,           /* Chicago Typewriter */
    WEP_LAUNCHER = 13,          /* the rocket itself; what it does around it is WEP_BLAST */
    WEP_MINE = 14,              /* Mine Thrower */
    WEP_MAGNUM = 15,            /* Handcannon */
    WEP_KNIFE = 16,
    WEP_VP70 = 17,              /* Matilda */
    WEP_BLAST = 18,             /* a large explosion, or something heavy that rolls over everything */
    WEP_HAND_GRE = 19,          /* Hand Grenade, and other small explosions */
    WEP_KICK = 20,
    WEP_SPEAR = 21,             /* the harpoon of the boat */
    WEP_GRE_FIRE = 22,          /* Incendiary Grenade */
    WEP_GRE_LIGHT = 23,         /* Flash Grenade */
    WEP_ENEMY = 24,             /* an attack of an enemy, or a door that is kicked open */
    WEP_EGG = 25,
    WEP_KNIFE_26 = 26,
    WEP_KLAUSER_MACHINEGUN = 27,
    WEP_KLAUSER_BOW = 28,       /* Krauser's Bow */
    WEP_HUNK_MACHINEGUN = 29,
    WEP_ADA_HAND_GRE = 30,
    WEP_EGG_BROWN = 31,
    WEP_EGG_GOLD = 32,
    WEP_RIOT_GUN = 33,
    WEP_ADA_HAND = 34,
    WEP_HUNK_HAND = 35,
    WEP_ROUND_KICK = 36,        /* the kick of Krauser */
    WEP_WESKER_BLOW = 37,       /* what Wesker does in place of the kick */
    WEP_ADA_RUGER = 38,
    WEP_ADA_MACHINEGUN = 39,
    WEP_ADA_HK_SNIPER = 40,
    WEP_HUNK_HAND_GRE = 41,
    WEP_KLAUSER_GRE_LIGHT = 42,
    WEP_WESKER_RUGER = 43,
    WEP_WESKER_GOVERNMENT = 44,
    WEP_KLAUSER_BLADE = 45,     /* his arm */
    WEP_LASER = 46,             /* P.R.L. 412 */
    WEP_ADA_BOW = 48,           /* Bowgun */
    WEP_NUM = 49                /* the size of the tables by weapon */
};

#endif
