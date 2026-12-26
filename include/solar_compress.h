/*
 * solar_compress.h - public interface of the solarcompress library.
 *
 * Portable C rewrite of a Windows DLL, called "the DLL" here: its functions
 * keep the same parameters and the same results. Added to them, and absent from
 * the DLL, are 161 compression formats of Super Nintendo games (104 to 265),
 * BPS patches (SolarBPSCreate and SolarBPSApply), finding and replacing
 * compressed blocks, PNG images and reading emulator save states.
 *
 * Unless stated otherwise, functions return 0 on failure, sizes are in bytes
 * and "addresses" are positions in the file, copier header included.
 *
 * Like the original DLL, the library has ONE file (or array) open at a time,
 * shared by the whole process: it is therefore not designed for simultaneous
 * calls from several threads. The address and color conversions and the
 * graphics functions use no global state; nor does SolarRecompress, except for
 * the formats that read trees or a dictionary from the open ROM (see below).
 */
#ifndef SOLAR_COMPRESS_H
#define SOLAR_COMPRESS_H

#if defined(SC_SHARED) && defined(_WIN32)
#ifdef SC_BUILD
#define SC_API __declspec(dllexport)
#else
#define SC_API __declspec(dllimport)
#endif
#elif defined(__GNUC__) && __GNUC__ >= 4
#define SC_API __attribute__((visibility("default")))
#else
#define SC_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Compression formats (numbering starts at 0). 50, 51 and 60 are old numbers of
 * SC_LZ17, SC_LZ18 and SC_LZ13.
 *
 * A decompressed block is at most 64 KB. Format2 is 0, except for these
 * formats:
 *   LZ1, LZ2    nonzero: 4bpp tiles compressed as 3bpp; the fourth bitplane is
 *               lost. Requires a whole number of tiles (32 bytes each once
 *               decompressed).
 *   LZ5         when compressing, 1: an absolute copy is preferred to a
 *               relative one as soon as it is one byte longer, instead of two
 *   LZ12        when compressing, 1: same as SC_SMALLEST
 *   LZ16        height of the image in rows of 16 tiles, at most 32. Required
 *               when decompressing; when compressing, 0 = deduced from
 *               DataSize.
 *   LZ21        decompressed size. Required when decompressing.
 *   RLE3, RLE4  decompressed size; 0 = MaxDataSize
 * When compressing to LZ21 and RLE3, a nonzero Format2 replaces DataSize: the
 * source is truncated or padded with zeros. SC_SMALLEST is added to Format2
 * (see below).
 *
 * Other particularities:
 *   LZ6         at most 4096 bytes: the rest is ignored without an error
 *   LZ7, LZ9, LZ11, LZ14   at most 65535 bytes (size stored in 16 bits)
 *   LZ15        is read backwards: AddressToStart is the END of the data, 0 =
 *               end of the file
 *   LZ18        DataSize must be a multiple of 16
 *   RLE2        no end marker: decompression stops at MaxDataSize
 */
/*
 * To be added to Format2 for SolarRecompress: formats 0 to 20 and 100 to 103
 * then look for the smallest result, instead of reproducing that of the DLL
 * byte for byte. The other formats always do so; SolarDecompress ignores this
 * value.
 */
#define SC_SMALLEST 0x80000000u

#define SC_LZ1 0 /* Zelda 3, etc. */
#define SC_LZ2 1 /* Super Mario World, etc. */
#define SC_LZ3 2
#define SC_LZ4 3
#define SC_LZ5 4
#define SC_LZ6 5
#define SC_LZ7 6
#define SC_LZ8 7
#define SC_LZ9 8
#define SC_LZ10 9
#define SC_LZ11 10
#define SC_LZ12 11
#define SC_LZ13 12
#define SC_LZ14 13
#define SC_LZ15 14
#define SC_LZ16 15
#define SC_LZ17 16
#define SC_LZ18 17
#define SC_LZ19 18
#define SC_LZ20 19
#define SC_LZ21 20
#define SC_RLE1 100
#define SC_RLE2 101
#define SC_RLE3 102
#define SC_RLE4 103

/*
 * Formats of Super Famicom games studied by the sfc-comp project. Format2 is 0,
 * unless the size is not stored in the compressed data; it is then the
 * decompressed size, and 0 = MaxDataSize:
 *   SC_OLIVIAS_MYSTERY, SC_SOTSUGYOU_BANGAI_HEN, SC_SUPER_BOMBERMAN_5,
 *   SC_SUPER_JINSEI_GAME, SC_SUPER_SOUKOBAN, SC_WIZARDRY_5_2
 *
 * When compressing, DataSize can be neither zero nor more than 64 KB; the limit
 * is sometimes lower, and some tile formats require a multiple of 32. See
 * docs/FORMATS.md for these limits and the full list of games.
 */
#define SC_ACTION_PACHIO 128 /* Populous 2, Action Pachio, etc. */
#define SC_ADDAMS_FAMILY 129 /* The Addams Family, Alfred Chicken */
#define SC_ASAMESHIMAE_NYANKO 130 /* Asameshimae Nyanko, Araiguma Rascal */
#define SC_ASAMESHIMAE_NYANKO_4BPP 131 /* Asameshimae Nyanko, Araiguma Rascal */
#define SC_ASSAULT_SUITS_VALKEN 132 /* Assault Suits Valken */
#define SC_ASUKA_KENZAN_1 133 /* Asuka Kenzan */
#define SC_ASUKA_KENZAN_2 134 /* Asuka Kenzan */
#define SC_BAHAMUT_LAGOON 135 /* Bahamut Lagoon */
#define SC_BATTLE_CROSS 136 /* Battle Cross */
#define SC_BATTLETECH 137 /* BattleTech */
#define SC_BOUNTY_SWORD 138 /* Bounty Sword */
#define SC_BRANDISH 139 /* Ranma 1/2, Heisei Inu Monogatari Bow, etc. */
#define SC_CANNON_FODDER 140 /* Cannon Fodder */
#define SC_CB_CHARA_WARS 141 /* CB Chara Wars, 46 Okunen Monogatari */
#define SC_DANZARB 142 /* Ryuu Kihei Dan Danzarubu */
#define SC_DEKITATE_HIGH_SCHOOL_1 143 /* Dekitate High School */
/* Mr. Do!, Dekitate High School, Tower Dream */
#define SC_DEKITATE_HIGH_SCHOOL_2 144
#define SC_DER_LANGRISSER 145 /* Shougi Fuurin Kazan, Der Langrisser */
/* Derby Stallion II, Derby Stallion III, etc. */
#define SC_DERBY_STALLION_2 146
#define SC_DIET 147 /* P-Man, Incantation, Lamborghini, etc. */
#define SC_DOKAPON 148 /* Kessen! Dokapon Oukoku 4, Dokapon 3・2・1 */
#define SC_DOOM_1 149 /* Doom */
#define SC_DOOM_2 150 /* Doom, Mortal Kombat 2, Super Star Wars, etc. */
#define SC_DORAEMON 151 /* Doraemon, etc. */
#define SC_DQ12 152 /* Dragon Quest 1 & 2 */
#define SC_DQ5_2 153 /* Dragon Quest V, Desert Strike, etc. */
#define SC_DRAGON_KNIGHT_4 154 /* Dragon Knight 4 */
#define SC_DRAGON_KNIGHT_4_4BPP 155 /* Dragon Knight 4 */
#define SC_FE4 156 /* Panel de Pon, Fire Emblem, etc. */
#define SC_FF5 157 /* Final Fantasy V */
#define SC_FF6 158 /* Final Fantasy VI, Rudra no Hihou */
#define SC_FFUSA 159 /* Final Fantasy USA */
#define SC_FINAL_STRETCH 160 /* Final Stretch, etc. */
#define SC_FLINTSTONES 161 /* The Flintstones, Aoki Densetsu Shoot!, etc. */
#define SC_FRONT_MISSION_2 162 /* Front Mission */
#define SC_GIONBANA 163 /* Super F1 Circus 3, Ginga Eiyuu Densetsu, etc. */
#define SC_GOKINJO_BOUKENTAI 164 /* Gokinjo Bouken Tai */
#define SC_GUN_HAZARD 165 /* Front Mission */
#define SC_HANJUKU_HERO 166 /* Hanjuku Hero, Leading Jockey, etc. */
#define SC_HEBEREKES_POPOON 167 /* Hebereke no Popoon, LaPlace no Ma, etc. */
#define SC_IHATOVO_MONOGATARI 168 /* Ihatovo Monogatari, Cyborg 009, etc. */
#define SC_JURASSIC_PARK 169 /* Cool World, Jurassic Park */
#define SC_KAMEN_RIDER_SD 170 /* Kamen Rider SD */
#define SC_KEIBA_EIGHT_SPECIAL_2 171 /* Keiba Eight Special 2 */
#define SC_KEIRIN_OU 172 /* Nakano Kouichi Kanshuu */
#define SC_KIKI_KAIKAI 173 /* Kiki Kaikai, Zen Nippon Pro-Wrestling, etc. */
#define SC_KNIGHTS_OF_THE_ROUND 174 /* Knights of the Round, Magic Sword */
#define SC_KOEI 175 /* Super Dai Koukai Jidai, etc. */
#define SC_KONAMI_2 176 /* Ganbare Goemon, etc. */
#define SC_KONAMI_2_R 177 /* Tiny Toon Adventures, Batman Returns, etc. */
#define SC_LEGEND 178 /* Legend, Iron Commando */
#define SC_LEMMINGS 179 /* Lemmings, Sugoi Hebereke, Hashire Hebereke, etc. */
#define SC_LENNUS_2 180 /* Lennus 2 */
#define SC_LOVE_QUEST 181 /* Love Quest */
#define SC_MADARA_2 182 /* Mouryou Senki Madara 2 */
#define SC_MAHOUJIN_GURU_GURU 183 /* Mahoujin Guru Guru, Hyper Iria */
#define SC_MAKA_MAKA 184 /* Maka Maka */
#define SC_MARIOS_SUPER_PICROSS 185 /* Mario no Super Picross, etc. */
#define SC_MUJINTOU_MONOGATARI 186 /* Mujintou Monogatari */
#define SC_NBA_JAM 187 /* Side Pocket, NBA Jam, etc. */
#define SC_ODEKAKE_LESTER 188 /* Odekake Lester */
#define SC_OLIVIAS_MYSTERY 189 /* Olivia's Mystery, etc. */
#define SC_OSCAR 190 /* Oscar, Whizz, Realm */
#define SC_PAC_IN_TIME 191 /* Pac-In-Time */
#define SC_PAPUWA 192 /* Nangoku Shounen Papuwa-kun, etc. */
#define SC_PICROSS_NP 193 /* Mini Yonku Let's & Go!!, Picross NP Vol. 1, etc. */
#define SC_POPFUL_MAIL 194 /* Popful Mail, Ys 5 */
#define SC_POWER_PIGGS 195 /* Power Piggs of the Dark Age */
#define SC_RAREWARE 196 /* Donkey Kong Country 2, etc. */
#define SC_RAYEARTH 197 /* Magic Knight Rayearth, etc. */
#define SC_RIDDICK_BOWE 198 /* Riddick Bowe Boxing */
#define SC_ROB_NORTHEN_1 199 /* International Tennis Tour, Putty Moon, etc. */
#define SC_ROB_NORTHEN_2 200 /* Animal Buranden, Cool Spot, etc. */
#define SC_ROYAL_CONQUEST 201 /* Royal Conquest */
#define SC_RS3_1 202 /* Romancing Sa-Ga 3 */
#define SC_SANSARA_NAGA_2 203 /* Sansara Naga 2 */
#define SC_SD_GUNDAM_GNEXT 204 /* SD Gundam GNEXT */
#define SC_SD_GUNDAM_GX 205 /* SD Gundam GX */
#define SC_SD_GUNDAM_X 206 /* Super Gachapon World, Gegege no Kitarou, etc. */
#define SC_SHADOWRUN 207 /* Shadowrun, Choplifter 3, True Lies, etc. */
#define SC_SHIMA_KOUSAKU 208 /* Kachou Shima Kousaku */
/* Majin Tensei, Shin Megami Tensei 2, etc. */
#define SC_SHIN_MEGAMI_TENSEI_2 209
#define SC_SKY_MISSION 210 /* Sky Mission */
#define SC_SLAYERS 211 /* Mahjong Hisshou Den, Slayers, etc. */
#define SC_SMASH_TV 212 /* Smash T.V., NBA All-Star Challenge, etc. */
#define SC_SMURFS 213 /* The Smurfs */
#define SC_SOCCER_KID 214 /* Soccer Kid, etc. */
#define SC_SOTSUGYOU_BANGAI_HEN 215 /* Sotsugyou Bangai Hen, Majuu Ou */
#define SC_SOUL_AND_SWORD 216 /* Soul & Sword, Kidou Butoden G Gundam, etc. */
#define SC_SPIROU 217 /* Spirou, etc. */
#define SC_STARGATE 218 /* Stargate */
#define SC_SUPER_4WD_THE_BAJA 219 /* Super 4WD, Fun 'n Games */
#define SC_SUPER_BOMBERMAN_5 220 /* Super Bomberman 5 */
#define SC_SUPER_DONKEY_KONG 221 /* Donkey Kong Country */
#define SC_SUPER_DUNK_STAR 222 /* Super Dunk Star */
#define SC_SUPER_JINSEI_GAME 223 /* The Game of Life, Best Shot Pro Golf */
#define SC_SUPER_LOOPZ 224 /* Super Loopz */
/* Hero Senki, Dai 3 Ji Super Robot Taisen, etc. */
#define SC_SUPER_ROBOT_WARS 225
/* Super Soukoban, Cyber Knight II, Appleseed, etc. */
#define SC_SUPER_SOUKOBAN 226
#define SC_SYNDICATE 227 /* Syndicate */
#define SC_TACTICS_OGRE_1 228 /* Tactics Ogre */
#define SC_TACTICS_OGRE_2 229 /* Tactics Ogre */
#define SC_TALES_OF_PHANTASIA 230 /* Tales of Phantasia, Star Ocean */
#define SC_TAMOLYMPIC 231 /* Waratte Iitomo! Tamorin Pick */
#define SC_TENCHI_SOUZOU 232 /* Tenchi Souzou */
#define SC_TENCHI_WO_KURAU 233 /* Tenchi wo Kurau, Madara Saga */
#define SC_TIME_COP 234 /* Shaq Fu, Super Dany, Time Cop */
#define SC_WILD_GUNS 235 /* Wild Guns, etc. */
#define SC_WIZARDRY_5_1 236 /* Wizardry V */
#define SC_WIZARDRY_5_2 237 /* Wizardry V */
#define SC_WIZARDRY_6 238 /* Super Family Circuit, Wizardry 6 */
#define SC_YATTERMAN 239 /* New Yatterman */

/*
 * Formats of Super Nintendo games studied by ProtonNoir.
 *   SC_ARDY_LIGHTFOOT  Format2 = 0: one stream preceded by its size; 1: two
 *                      streams, even bytes then odd bytes; otherwise,
 *                      decompressed size of two streams without a header
 *   SC_BUBSY_2         Format2 = decompressed size; 0 = block terminated by
 *                      0x80
 *   SC_SKY_BLAZER      Format2 = decompressed size; 0 = MaxDataSize
 */
#define SC_ARDY_LIGHTFOOT 240 /* Ardy Lightfoot */
#define SC_BUBSY_2 241 /* Bubsy II */
#define SC_BUGS_BUNNY 242 /* Bugs Bunny - Rabbit Rampage */
#define SC_CLAYMATES 243 /* Claymates, Weapon Lord */
#define SC_DOOM_TROOPERS 244 /* Mutant Chronicles: Doom Troopers */
#define SC_GHOUL_PATROL 245 /* Ghoul Patrol */
#define SC_METAL_MARINES 246 /* Metal Marines, etc. */
#define SC_PITFALL 247 /* Pitfall: The Mayan Adventure */
#define SC_SEPARATION_ANXIETY 248 /* Spider-Man & Venom: Separation Anxiety */
#define SC_SKY_BLAZER 249 /* Sky Blazer, Spawn */
#define SC_SMART_BALL 250 /* Smart Ball (Jerry Boy) */
#define SC_SPACE_MEGAFORCE 251 /* Space Megaforce (Super Aleste) */
/*
 * Based on the game's routine: sfc-comp only describes the other format of
 * Front Mission.
 */
#define SC_FRONT_MISSION_TILES 252 /* Front Mission (4bpp tiles) */
/*
 * Texts: their trees and dictionaries are read from the ROM, which must be open
 * even for SolarRecompress. Format2 = position of their bank in the file
 * (0: $F8:0000).
 *   TEXT    menu texts <-> 16-bit little-endian characters
 *   SCRIPT  scripts <-> commands, with the dialogue in clear: same character
 *           encoding, after the commands 0x58, 0x5D, 0x5E, 0x7A and 0x7B, and
 *           0xFFFF at the end
 */
/* Trials of Mana (menus, names, descriptions) */
#define SC_TRIALS_OF_MANA_TEXT 253
#define SC_TRIALS_OF_MANA_SCRIPT 254 /* Trials of Mana (scripts and dialogue) */
/*
 * Continued, in the numbers still free up to 254.
 *   DRAGON_SLAYER         9-bit values <-> 16-bit little-endian
 *   SECRET_OF_MANA_TILES  Format2 = decompressed size; 0 = MaxDataSize
 *   TALES_TILEMAP         size multiple of 8; the game compresses them again as
 *                         SC_TALES_OF_PHANTASIA
 *   TRIALS_OF_MANA_SPRITES  Format2: +1 / +2 = missing bitplane 2 / 3 filled
 *                           with 0xFF instead of 0
 *   SECRET_OF_MANA_MAP    Format2 = decompressed size; 0 = 3072 (two tables of
 *                         192 blocks)
 *   *_MANA_PIECE          width, height, then the cells (Trials: 16-bit
 *                         little-endian)
 *   TRIALS_OF_MANA_LZSS   decompression: Format2 = compressed size, read from
 *                         the table of the game
 *   SNES_BRR              16-bit samples; LOSSY compression, size multiple of
 *                         32; Format2: when compressing, loop block + 1 (0:
 *                         none); when decompressing, blocks to skip, to read a
 *                         sound of more than 64 KB in several calls
 * The following ones read their dictionary from the ROM, which must be open
 * even for SolarRecompress. Format2 = position of this dictionary in the file:
 *   TACTICS_OGRE_3        required: each table of blocks has its own
 *   *_TEXT                0 = usual location; a text stops after its end code
 *                         (0; or 6, Super Mario RPG; $0A, Shadowrun)
 */
#define SC_ARDY_HUFFMAN 104 /* Ardy Lightfoot (levels) */
#define SC_DRAGON_SLAYER 105 /* Dragon Slayer: Eiyuu Densetsu (maps) */
/* Secret of Mana, Trials of Mana (tiles) */
#define SC_SECRET_OF_MANA_TILES 106
#define SC_SECRET_OF_MANA_MAP 107 /* Secret of Mana (tables of 16x16 blocks) */
#define SC_TALES_TILEMAP 108 /* Tales of Phantasia (tilemaps) */
#define SC_TRIALS_OF_MANA_SPRITES 109 /* Trials of Mana (sprites) */
#define SC_SECRET_OF_MANA_PIECE 110 /* Secret of Mana (map pieces) */
#define SC_TRIALS_OF_MANA_LZSS 111 /* Trials of Mana (screens and misc.) */
#define SC_TRIALS_OF_MANA_PIECE 112 /* Trials of Mana (map pieces) */
/* Trials of Mana (tables of 16x16 blocks) */
#define SC_TRIALS_OF_MANA_BLOCKS 113
#define SC_SNES_BRR 114 /* all games (sounds) */
#define SC_TACTICS_OGRE_3 115 /* Tactics Ogre (sprites, tilemaps, misc.) */
#define SC_FF6_TEXT 116 /* Final Fantasy VI (dialogue) */
#define SC_CHRONO_TRIGGER_TEXT 117 /* Chrono Trigger (dialogue) */
#define SC_SUPER_MARIO_RPG_TEXT 118 /* Super Mario RPG (dialogue) */
#define SC_ARDY_ZERO 119 /* Ardy Lightfoot (tiles, screens) */
#define SC_SHADOWRUN_TEXT 120 /* Shadowrun (all texts) */
#define SC_RIVERSE_KIDS 121 /* Riverse Kids (all files, LZARC tool) */
/*
 *   SDD1          data of the S-DD1 chip; Format2 = decompressed size,
 *                 0 = MaxDataSize
 *   SPC7110       data of the SPC7110 chip; Format2 = mode (0: 1 bitplane,
 *                 1: 2 bitplanes, 2: 4 bitplanes) + 4 * decompressed size;
 *                 size 0 = MaxDataSize
 *   MEGA_MAN_X2   Format2 = decompressed size, 0 = MaxDataSize
 */
#define SC_SDD1 122 /* Star Ocean, Street Fighter Alpha 2 (graphics) */
#define SC_SPC7110 123 /* Tengai Makyou Zero, etc. (graphics) */
#define SC_MEGA_MAN_X2 124 /* Mega Man X2 (graphics) */
/* texts: like the *_TEXT above; end code 0x7F */
#define SC_ZELDA_TEXT 125 /* Zelda 3, American version (dialogue) */
/*
 *   DRAGON_QUEST_TEXT  16-bit little-endian characters, read with the tree of
 *                      the open ROM; $00AC or $00AE ends a message.
 *                      Format2 = first bit (0 to 7, 0 = high bit) + 8 for
 *                      Dragon Quest VI + 16 * number of messages (0 = 1)
 */
#define SC_DRAGON_QUEST_TEXT 126 /* Dragon Quest III and VI (all texts) */
/*
 *   DRAGON_QUEST_5  Format2 = 1 for the monsters: code $7F moves on to the next
 *                   bank there; 0 for the rest
 */
#define SC_DRAGON_QUEST_5 127 /* Dragon Quest V (monsters, screens) */
/*
 * Continued, from 256 (255 remains free). RATF_FORMAT has only 8 bits: for
 * these formats, give the RAT functions the size of the data rather than
 * RATF_COMPRESSED.
 *   BREATH_OF_FIRE         Format2 = decompressed size, multiple of 16;
 *                          0 = MaxDataSize
 *   BREATH_OF_FIRE_2       same; + SC_BOF2_MARKED if bit 22 of the pointer is
 *                          1
 *   BREATH_OF_FIRE*_TEXT   Format2 = position of the words, 0 = usual
 *                          location; $01 ends a text
 *   DRAGON_QUEST_5_TEXT    like DRAGON_QUEST_TEXT, bits read from the low bit
 *                          up. Format2 = first bit (0 = low bit) + 8 for the
 *                          names + 16 * number of messages. $1001, $1010 or
 *                          $1018 ends a message; $E7, $EF or $FE, a name
 *   DRAGON_QUEST_5_MAP     drawing commands <-> 16-bit little-endian words,
 *                          described in docs/FORMATS.md
 *   TRIALS_OF_MANA_XOR     Format2 = decompressed size, multiple of 32;
 *                          0 = MaxDataSize
 *   TRIALS_OF_MANA_FRAME   list of pieces, described in docs/FORMATS.md
 */
#define SC_BREATH_OF_FIRE 256 /* Breath of Fire (graphics) */
#define SC_BREATH_OF_FIRE_2 257 /* Breath of Fire II (graphics) */
#define SC_BOF2_MARKED 0x10000
#define SC_BREATH_OF_FIRE_TEXT 258 /* Breath of Fire (dialogue) */
#define SC_BREATH_OF_FIRE_2_TEXT 259 /* Breath of Fire II (dialogue) */
#define SC_DRAGON_QUEST_5_TEXT 260 /* Dragon Quest V (dialogue, names) */
#define SC_DRAGON_QUEST_5_MAP 261 /* Dragon Quest V (maps) */
#define SC_TRIALS_OF_MANA_XOR 262 /* Trials of Mana (large images) */
#define SC_TRIALS_OF_MANA_FRAME 263 /* Trials of Mana (sprite images) */
#define SC_TRIALS_OF_MANA_CHAIN 264 /* Trials of Mana (scenery, animations) */
#define SC_FF6_JAPAN_TEXT 265 /* Japanese Final Fantasy VI (dialogue) */

/*
 * SolarExpandROM: sizes in Mbit above 32.
 *   EXHIROM     HiROM ROM, or LoROM ROM of at most 8 Mbit (rearranged)
 *   EXHIROM_1   also copies the upper half-banks into the added part
 *   EXLOROM_1   LoROM ROM: moves the old contents beyond the first 4 MB
 *   EXLOROM_2   leaves them in place; EXLOROM_3 duplicates them
 *   EXPCHIP     SA-1, S-DD1 or SuperFX: simply makes the file longer
 */
#define SC_48_EXHIROM 48
#define SC_48_EXHIROM_1 (0x100 | 48)
#define SC_64_EXHIROM 64
#define SC_64_EXHIROM_1 (0x100 | 64)
#define SC_48_EXLOROM_1 (0x1000 | 48)
#define SC_48_EXLOROM_2 (0x2000 | 48)
#define SC_48_EXLOROM_3 (0x4000 | 48)
#define SC_64_EXLOROM_1 (0x1000 | 64)
#define SC_64_EXLOROM_2 (0x2000 | 64)
#define SC_64_EXLOROM_3 (0x4000 | 64)
#define SC_48_EXPCHIP (0x10000 | 48)
#define SC_64_EXPCHIP (0x10000 | 64)

/* Open modes. */
#define SC_READONLY 0x00
#define SC_READWRITE 0x01
#define SC_CREATEREADWRITE 0x02
#define SC_LOCKARRAYSIZE 0x04 /* never exceed the size of the array */
#define SC_LOCKARRAYSIZE_2 0x08 /* same, except for SolarExpandROM */
#define SC_CREATEARRAY 0x10 /* load a file into an internal array */
#define SC_SAVEONCLOSE 0x20 /* write that file back on close */
#define SC_UTF8 0x40 /* no effect: names are passed to fopen */

#define SC_NOSEEK 0x00
#define SC_SEEK 0x01

/* ROM types for the address conversions. */
#define SC_NOBANK 0x00
#define SC_LOROM 0x01
#define SC_HIROM 0x02
#define SC_EXHIROM 0x04
#define SC_EXROM 0x04
#define SC_EXLOROM 0x08
#define SC_LOROM_2 0x10
#define SC_HIROM_2 0x20
#define SC_SUPERFXROM 0x40
#define SC_SUPERFXROM_2 0x80

#define SC_NOHEADER 0
#define SC_HEADER 1

/*
 * Options of the IPS and BPS functions. Only SC_IPSQUIET and SC_IPS_CONSOLE
 * apply to BPS.
 */
/* SolarIPSApply: log file "patch.log" next to the patch */
#define SC_IPSLOG 0x80000000u
#define SC_IPSQUIET 0x40000000u /* no messages */
/* report added areas that are left undefined */
#define SC_IPSEXTRA_WARNINGS 0x20000000u
#define SC_IPSFORCEFILE_SAVEAS 0x10000000u /* no effect: no dialog box */
#define SC_IPS_CONSOLE 0x08000000u /* messages on stdout */
#define SC_IPS_ALLOW_MENU 0x04000000u /* no effect: no dialog box */
/*
 * Copier header (512 bytes): add it if missing, or remove it.
 * Beware, the ROM is modified; SolarIPSCreate even modifies BOTH ROMs.
 */
#define SC_IPS_ADD_HEADER 0x02000000u
#define SC_IPS_REMOVE_HEADER 0x01000000u

/* Graphics formats. */
#define SC_1BPP 1
#define SC_2BPP 2
#define SC_3BPP 3
#define SC_4BPP 4
#define SC_5BPP 5
#define SC_6BPP 6
#define SC_7BPP 7
#define SC_8BPP 8
#define SC_4BPP_GBA 0x14
#define SC_MODE7_8BPP 0x28 /* one byte per pixel; rejected by the DLL */

/*
 * To be combined with the color: conversion of the older versions, without fine
 * rounding.
 */
#define SC_RGB_OLD 0x80000000u

/* Options of SolarRender8x8. */
#define SC_INVERT_TRANSPARENT 0x01
#define SC_INVERT_OPAQUE 0x02
#define SC_INVERT (SC_INVERT_TRANSPARENT | SC_INVERT_OPAQUE)
#define SC_RED_TRANSPARENT 0x04
#define SC_RED_OPAQUE 0x08
#define SC_RED (SC_RED_TRANSPARENT | SC_RED_OPAQUE)
#define SC_GREEN_TRANSPARENT 0x10
#define SC_GREEN_OPAQUE 0x20
#define SC_GREEN (SC_GREEN_TRANSPARENT | SC_GREEN_OPAQUE)
#define SC_BLUE_TRANSPARENT 0x40
#define SC_BLUE_OPAQUE 0x80
#define SC_BLUE (SC_BLUE_TRANSPARENT | SC_BLUE_OPAQUE)
#define SC_TRANSLUCENT 0x0100
#define SC_HALF_COLOR 0x0200
#define SC_SCREEN_ADD 0x0400
#define SC_SCREEN_SUB 0x0800
#define SC_PRIORITY_0 0x1000
#define SC_PRIORITY_1 0x2000
#define SC_PRIORITY_2 0x4000
#define SC_PRIORITY_3 0x8000
#define SC_DRAW (SC_PRIORITY_0 | SC_PRIORITY_1 | SC_PRIORITY_2 | SC_PRIORITY_3)
#define SC_OPAQUE 0x010000
#define SC_SPRITE 0x020000
#define SC_SPRITE_TRANSLUCENT 0x040000
#define SC_2BPP_GFX 0x080000
#define SC_TILE_16 0x100000
#define SC_TILE_32 0x200000
#define SC_TILE_64 0x400000

/* Options of the RAT functions. */
#define RATF_FORMAT 0x000000FF /* mask: SC_xxx format of the data */
#define RATF_LOROM 0x00000100 /* fit in a 32 KB bank */
#define RATF_HIROM 0x00000200 /* fit in a 64 KB bank */
#define RATF_EXHIROM 0x00000400 /* same, avoiding RAM (banks 7E-7F) */
#define RATF_EXROM 0x00000400
/* without a tag, measure by decompressing */
#define RATF_COMPRESSED 0x00000800
#define RATF_NOERASERAT 0x00001000 /* do not erase the tag */
#define RATF_NOWRITERAT 0x00002000 /* do not write a tag */
#define RATF_NOERASEDATA 0x00004000 /* do not erase the data */
#define RATF_NOWRITEDATA 0x00008000 /* do not write the data */
#define RATF_EXLOROM 0x00010000 /* 32 KB bank, avoiding RAM */
/* expand the ROM (up to 32 Mbit) if needed */
#define RATF_EXPANDROM 0x00020000
/* do not look for tags in the data */
#define RATF_NOSCANDATA 0x00040000
#define RATF_NOWRITE 0x00080000 /* find a place without writing anything */
/* banks may be crossed, except RAM and 4 MB */
#define RATF_EXHIROM_RANGE 0x00100000
#define RATF_EXLOROM_RANGE 0x00200000
/*
 * Write nothing to "RATS.log" (current directory), where missing or nested tags
 * are reported. A tag found in the data to write is reported there despite this
 * option, as in the DLL; add RATF_NOSCANDATA to avoid it.
 */
#define RATF_NOERRORLOG 0x00400000

/* Interface version: 110 for 1.10. */
SC_API unsigned int SolarVersion(void);
/* Easter egg of the original DLL: prints a message and returns 1. */
SC_API unsigned int SolarSilverStarStory(void);

/* ----------------------------- current file ------------------------------ */

/* Opens a file (after closing the previous one). 1 on success. */
SC_API int SolarOpenFile(const char *FileName, unsigned int FileMode);
/*
 * Uses an array as the file: `data` is the array, of `size` bytes, or, with
 * SC_CREATEARRAY, the name of a file to load (`size` = minimum size). Without
 * SC_LOCKARRAYSIZE, a write can go past `size`: the array supplied must then be
 * large enough. Returns the address of the array, or NULL.
 */
SC_API unsigned char *SolarOpenRAMFile(void *data, unsigned int FileMode,
				       unsigned int size);
/*
 * Saves the array opened by SolarOpenRAMFile. FileName NULL: writes back the
 * file loaded by SC_CREATEARRAY. Flags is ignored.
 */
SC_API unsigned int SolarSaveRAMFile(const char *FileName);
SC_API unsigned int SolarSaveRAMFileEx(const char *FileName,
				       unsigned int Flags);
/* 0 if nothing was open, or if saving failed. */
SC_API int SolarCloseFile(void);
SC_API unsigned int SolarGetFileSize(void);
/*
 * Nonzero if all the data could be read / written. Seek = SC_SEEK: starting at
 * Address; SC_NOSEEK: following on from the previous access.
 */
SC_API unsigned int SolarReadFile(void *Destination, unsigned int Size,
				  unsigned int Address, unsigned int Seek);
SC_API unsigned int SolarWriteFile(const void *Source, unsigned int Size,
				   unsigned int Address, unsigned int Seek);
/*
 * value = free byte 1 | free byte 2 << 8 | erase byte << 16.
 * Default 0: only byte 0 is free, and erasing sets to zero.
 */
SC_API unsigned int SolarSetFreeBytes(unsigned int value);

/* ------------------------------- addresses ------------------------------- */

/*
 * ROMType: SC_LOROM, SC_HIROM...; Header: SC_HEADER if the file has a copier
 * header. Return 0 for an unknown type; the address itself is not checked.
 */
SC_API unsigned int SolarSNEStoPC(unsigned int Pointer, unsigned int ROMType,
				  unsigned int Header);
SC_API unsigned int SolarPCtoSNES(unsigned int Pointer, unsigned int ROMType,
				  unsigned int Header);

/*
 * Layout of the open ROM, read from its internal header (absent from the DLL):
 * SC_LOROM, SC_HIROM, SC_EXHIROM, SC_EXLOROM or SC_SUPERFXROM; SC_NOBANK if the
 * header cannot be found.
 */
SC_API unsigned int SolarGetROMType(void);

/* ------------------------------ compression ------------------------------ */

/*
 * Decompresses from the current file. Returns the decompressed size (0 on
 * failure), which can exceed MaxDataSize: in that case, only MaxDataSize bytes
 * were copied. *LastROMPosition receives the position that follows the
 * compressed data. Destination and LastROMPosition can be NULL.
 * Format2: see the list of formats.
 */
SC_API unsigned int SolarDecompress(void *Destination,
				    unsigned int AddressToStart,
				    unsigned int MaxDataSize,
				    unsigned int Format, unsigned int Format2,
				    unsigned int *LastROMPosition);
/*
 * Compresses Source (DataSize bytes). Returns the compressed size, 0 on
 * failure; here too, at most MaxDataSize bytes are copied.
 */
SC_API unsigned int SolarRecompress(const void *Source, void *Destination,
				    unsigned int DataSize,
				    unsigned int MaxDataSize,
				    unsigned int Format, unsigned int Format2);

/* ---------------------------- free space, ROM ---------------------------- */

/*
 * Fills the area with the erase byte. 0 if the file is not open for writing; as
 * in the DLL, an incomplete write still returns 1.
 */
SC_API int SolarEraseArea(unsigned int Address, unsigned int Size);
/* Expands the ROM; returns its size in Mbit, 0 on failure. */
SC_API unsigned int SolarExpandROM(unsigned int Mbits);
/*
 * Recomputes and writes the checksum of the open ROM, to be done after any
 * change (absent from the DLL). Returns it, or 0 if the internal header cannot
 * be found or is protected.
 */
SC_API unsigned int SolarFixChecksum(void);
/*
 * Looks for Size consecutive free bytes (see SolarSetFreeBytes) in
 * [AddressStart, AddressEnd), without crossing a bank of type BankType
 * (SC_NOBANK: no constraint). Returns their address, 0 if nothing fits.
 */
SC_API unsigned int SolarVerifyFreeSpace(unsigned int AddressStart,
					 unsigned int AddressEnd,
					 unsigned int Size,
					 unsigned int BankType);

/*
 * Areas protected by a "STAR" tag (RAT) of 8 bytes placed just before them.
 * Addresses refer to the data, not to the tag.
 *
 * SolarWriteRatArea looks for a free place in [MinRange, MaxRange), first from
 * PreferredAddress on, and writes the tag and the data there. Returns the
 * address, 0 on failure. TheData can be NULL: only the tag is written.
 *
 * SolarEraseRatArea erases an area and its tag. Size is only used if the tag is
 * missing. Areas protected by another tag are spared. Returns the size erased.
 *
 * SolarGetRatAreaSize returns the size of the area, 0 if it is unknown.
 */
SC_API unsigned int SolarWriteRatArea(const void *TheData, unsigned int Size,
				      unsigned int PreferredAddress,
				      unsigned int MinRange,
				      unsigned int MaxRange,
				      unsigned int Flags);
SC_API unsigned int SolarEraseRatArea(unsigned int Address, unsigned int Size,
				      unsigned int Flags);
SC_API unsigned int SolarGetRatAreaSize(unsigned int Address,
					unsigned int Flags);

/* --------------------------- finding blocks ------------------------------ */

/*
 * Functions absent from the DLL. A block found: it occupies bytes Address to
 * End - 1 and gives Size bytes once decompressed. Score goes from 0 to 100:
 * estimated odds, in percent, that this is the right format.
 */
typedef struct SolarBlock {
	unsigned int Address, End, Format, Size, Score;
} SolarBlock;
/*
 * Tries all formats at an address and stores in Results, from most to least
 * likely, at most MaxResults possibilities. Returns their number.
 * This is an estimate: look at the first few answers, especially for a block of
 * less than 100 bytes. Not tried are the formats that require a Format2, LZ15,
 * sounds (SNES_BRR), texts, and those of the chips.
 */
SC_API unsigned int SolarDetect(unsigned int Address, SolarBlock *Results,
				unsigned int MaxResults);
/*
 * Called from time to time during SolarScan: progress from 0 to 100, number of
 * blocks found, and User. Return 0 to stop. Must not call any function of the
 * library.
 */
typedef int SolarScanProgress(unsigned int Percent, unsigned int NumBlocks,
			      void *User);
#define SC_SCAN_EVERY_BYTE 1
/*
 * Looks for the compressed blocks between Start and End (0 = end of the file)
 * and stores them by address in Results, at most MaxResults. Returns their
 * number, which can be larger.
 *   Formats   the formats to look for, NumFormats in all. NULL: first find
 *             those of the game, with the same limits as SolarDetect
 *   Flags     0: try the addresses given by the tables of 3-byte pointers, the
 *             starts of banks, the ends of padding, and the end of each block
 *             found. SC_SCAN_EVERY_BYTE: also try all the others; much slower
 *   Progress  can be NULL
 * The blocks returned do not overlap. The list is an estimate: blocks may be
 * missing, and a few may be wrong.
 */
SC_API unsigned int SolarScan(unsigned int Start, unsigned int End,
			      const unsigned int *Formats,
			      unsigned int NumFormats, unsigned int Flags,
			      SolarBlock *Results, unsigned int MaxResults,
			      SolarScanProgress *Progress, void *User);
/* Name of a format, such as "SC_LZ2"; NULL if it is unknown. */
SC_API const char *SolarGetFormatName(unsigned int Format);
/*
 * Writes the NumBlocks blocks found by SolarScan or SolarDetect to a file, or
 * to standard output if FileName is NULL. Returns 0 on failure. If the ROM is
 * still open and its layout recognized, the SNES address of each block is
 * added. Type:
 *   SC_BLOCKS_TEXT  aligned columns, one line per block
 *   SC_BLOCKS_JSON  one object: "count", "rom_type", and the array "blocks"
 *   SC_BLOCKS_C     .h file to include: array solar_blocks of SolarBlock, and
 *                   their number, SOLAR_BLOCKS_COUNT
 *   SC_BLOCKS_CSV   for a spreadsheet, separated by commas
 */
#define SC_BLOCKS_TEXT 0
#define SC_BLOCKS_JSON 1
#define SC_BLOCKS_C 2
#define SC_BLOCKS_CSV 3
SC_API int SolarSaveBlocks(const SolarBlock *Blocks, unsigned int NumBlocks,
			   const char *FileName, unsigned int Type);

/* --------------------------- replacing a block --------------------------- */

/*
 * Functions absent from the DLL.
 *
 * Positions in the file of the bytes of a pointer: they are consecutive, or in
 * separate tables. Bank = SC_NO_BANK_BYTE for a 16-bit pointer.
 */
#define SC_NO_BANK_BYTE 0xffffffffu
typedef struct SolarPointer {
	unsigned int Low, High, Bank;
} SolarPointer;
/*
 * Looks in the open ROM for the sequences of 3 bytes that give the SNES address
 * of Address. Returns their number, and stores at most MaxResults of them
 * (Results can be NULL). A sequence found may be due to chance; 16-bit pointers
 * and separate tables are not searched for. ROMType 0: see SolarGetROMType.
 */
SC_API unsigned int SolarFindPointers(unsigned int Address,
				      unsigned int ROMType,
				      SolarPointer *Results,
				      unsigned int MaxResults);
/*
 * Compresses Source and puts it in place of the block located at Address. If it
 * is too large, puts it in free space (see SolarSetFreeBytes) with a RAT tag,
 * and makes the given pointers lead to it. Recomputes the checksum.
 *   Format2      to read the old block; NewFormat2: to write and read back the
 *                new one (most often, the same value)
 *   OldSize      compressed size of the old block; 0 = measure it
 *   ROMType      0 = SolarGetROMType
 *   Pointers     must all lead to Address. None: the block is never moved.
 *                A 16-bit pointer forces it to stay in the same bank
 *   MinRange, MaxRange   where to look for a place; MaxRange 0 = end of the
 *                file
 *   Flags        RATF_EXPANDROM, RATF_NOERASEDATA (leave what remains of the
 *                old block), RATF_NOWRITERAT, and RATF_xROM to replace the bank
 *                rule deduced from ROMType
 *   PackedSize   receives the compressed size, even if there is no room
 * Returns the address of the new block. On failure, 0 and the ROM is left as
 * before, except that it may have grown. The block is read back before the
 * pointers are changed: a lossy format (SNES_BRR) is therefore rejected, as is
 * LZ15, which is read backwards. After a move, the old block is erased only if
 * no 3-byte pointer leads to it any more.
 */
typedef struct SolarReplacement {
	const void *Source;
	unsigned int DataSize;
	unsigned int Address, OldSize;
	unsigned int Format, Format2, NewFormat2;
	unsigned int ROMType;
	const SolarPointer *Pointers;
	unsigned int NumPointers;
	unsigned int MinRange, MaxRange;
	unsigned int Flags;
	unsigned int PackedSize;
} SolarReplacement;
SC_API unsigned int SolarReplaceBlock(SolarReplacement *Replacement);

/* ---------------------------- texts of Shadowrun ------------------------- */

/*
 * Compresses all the texts of the game with a tree made for them: much smaller
 * than SC_SHADOWRUN_TEXT one by one, which keeps the tree of the game. It takes
 * a few seconds.
 *
 * Texts: the texts one after the other, each ended by $0A; characters $01 to
 * $7F. Destination receives the tree, then the texts, on 64 KB at most; it must
 * go to the start of a 32 KB bank of a LoROM ROM, $9D:8000 in the game, and may
 * be NULL to know the size. Starts, NULL or an array of one item per text,
 * receives what the pointers of the game hold: the distance from the tree.
 * A text may start in the last byte of another, in any order; identical texts
 * have the same place. Every pointer of the game must therefore be changed.
 * Returns the size, or 0 on failure.
 */
SC_API unsigned int SolarPackShadowrunTexts(const void *Texts,
					    unsigned int TextSize,
					    void *Destination,
					    unsigned int MaxSize,
					    unsigned int *Starts);

/* ---------------------------------- IPS ---------------------------------- */

/*
 * `hwnd` is ignored (no graphical interface); the names are required.
 * Return 1 if the file was written, even with a warning.
 *
 * SolarIPSCreate: ROMFileName is the original, ROM2FileName the modified
 * version. Beyond 16 MB, the format cannot describe anything: use BPS.
 * SolarIPSApply modifies ROMFileName in place, without being able to check that
 * it is the right one.
 */
SC_API unsigned int SolarIPSCreate(void *hwnd, const char *IPSFileName,
				   const char *ROMFileName,
				   const char *ROM2FileName,
				   unsigned int Flags);
SC_API unsigned int SolarIPSApply(void *hwnd, const char *IPSFileName,
				  const char *ROMFileName, unsigned int Flags);

/* ---------------------------------- BPS ---------------------------------- */

/*
 * Same parameters as for IPS, and same options SC_IPSQUIET and SC_IPS_CONSOLE
 * (the others are ignored). These two functions do not exist in the DLL.
 *
 * SolarBPSCreate accepts files of at most SC_BPS_SIZE_MAX bytes.
 * SolarBPSApply verifies the checksums of the patch, of the original file and
 * of the result; ROMFileName is modified only if everything matches.
 */
#define SC_BPS_SIZE_MAX 0x3fffffffu
SC_API unsigned int SolarBPSCreate(void *hwnd, const char *BPSFileName,
				   const char *ROMFileName,
				   const char *ROM2FileName,
				   unsigned int Flags);
SC_API unsigned int SolarBPSApply(void *hwnd, const char *BPSFileName,
				  const char *ROMFileName, unsigned int Flags);

/* -------------------------------- graphics ------------------------------- */

/*
 * SNES tiles -> one byte per pixel (64 bytes per tile), and the reverse.
 * Source and Destination must be distinct. 0 if GFXType is unknown.
 */
SC_API int SolarCreatePixelMap(const void *Source, void *Destination,
			       unsigned int NumTiles, unsigned int GFXType);
SC_API int SolarCreateBppMap(const void *Source, void *Destination,
			     unsigned int NumTiles, unsigned int GFXType);
/* 15-bit SNES colors <-> 0x00RRGGBB. */
SC_API unsigned int SolarSNEStoPCRGB(unsigned int SNESColor);
SC_API unsigned int SolarPCtoSNESRGB(unsigned int PCColor);
/*
 * Draws a tile in an image of TheWidth x TheHeight 0x00RRGGBB pixels.
 *   PixelMap    tiles produced by SolarCreatePixelMap, arranged in rows of 16
 *   PCPalette   0x00RRGGBB, 16 colors per palette (4 with SC_2BPP_GFX): 8
 *               palettes for a layer, 16 for a sprite (SC_SPRITE), of which
 *               only the last 8 are used
 *   Map8Tile    layer : tile bits 0-9, palette 10-12, priority 13
 *               sprite: tile bits 0-8, palette 9-11, priority 12-13
 *               horizontal flip bit 14, vertical bit 15
 *   Extra       options above; at least the priority of the tile is needed, or
 *               SC_DRAW
 * Returns 0 if there is nothing to draw.
 */
SC_API int SolarRender8x8(unsigned int *TheMapBits, int TheWidth, int TheHeight,
			  int DisplayAtX, int DisplayAtY,
			  const unsigned char *PixelMap,
			  const unsigned int *PCPalette, unsigned int Map8Tile,
			  unsigned int Extra);

/*
 * Whole screens (functions absent from the DLL).
 *   TileMap   Columns x Rows cells in the format of the console, row by row:
 *             two bytes (tile, palette, priority, flips), or only one with
 *             SC_MODE7_8BPP. Video memory stores maps of 64 columns as screens
 *             of 32: process them one by one
 *   PixelMap  tiles from SolarCreatePixelMap; the first one is tile 0 of the
 *             cells
 *   GFXType   SC_2BPP, SC_3BPP, SC_4BPP, SC_8BPP or SC_MODE7_8BPP
 *   Extra     options of SolarRender8x8; SC_DRAW draws all priorities
 */
SC_API int SolarRenderTileMap(unsigned int *TheMapBits, int TheWidth,
			      int TheHeight, int DisplayAtX, int DisplayAtY,
			      const void *TileMap, unsigned int Columns,
			      unsigned int Rows, const unsigned char *PixelMap,
			      const unsigned int *PCPalette,
			      unsigned int GFXType, unsigned int Extra);
/*
 * Mode 7 plane with its rotation and zoom. The fields hold the values of the
 * registers.
 */
typedef struct SolarMode7 {
	short A, B, C, D; /* $211B to $211E: matrix, 0x100 = 1 */
	short CenterX, CenterY; /* $211F, $2120 */
	short ScrollX, ScrollY; /* $210D, $210E */
	unsigned char Select; /* $211A: flips, and what surrounds the plane */
} SolarMode7;
/*
 * Draws NumLines lines of the screen starting at FirstLine (0 = first visible
 * line). A game that changes the matrix during display (perspective) requires
 * one call per line.
 *   TileMap   128 x 128 cells of one byte: the even bytes of video memory
 *   PixelMap  256 SC_MODE7_8BPP tiles: the odd bytes
 *   Extra     SC_OPAQUE to draw color 0 as well; 0 otherwise
 */
SC_API int SolarRenderMode7(unsigned int *TheMapBits, int TheWidth,
			    int TheHeight, int FirstLine, int NumLines,
			    const SolarMode7 *Registers, const void *TileMap,
			    const unsigned char *PixelMap,
			    const unsigned int *PCPalette, unsigned int Extra);
/*
 * The reverse: modifies TileMap and PixelMap so that they give the image
 * TheMapBits, that of a single layer drawn over the color PCPalette[0]. Only
 * the cells that changed are touched. They reuse an identical tile, or take one
 * that the map no longer uses, among the first NumTiles.
 *   Reserved  one byte per tile, NumTiles in all, or NULL; nonzero = do not
 *             modify. To be filled in with the tiles used by the other layers
 *             and the sprites: nothing in TileMap indicates them
 * Returns the number of cells that cannot be rendered (colors that no palette
 * has together, or no free tile left), 0 if all is well, 0xFFFFFFFF if a
 * parameter is incorrect.
 */
SC_API unsigned int
SolarUpdateTileMap(const unsigned int *TheMapBits, int TheWidth, int TheHeight,
		   int DisplayAtX, int DisplayAtY, void *TileMap,
		   unsigned int Columns, unsigned int Rows,
		   unsigned char *PixelMap, const unsigned int *PCPalette,
		   unsigned int GFXType, unsigned int NumTiles,
		   const unsigned char *Reserved);

/* ---------------------------------- PNG ---------------------------------- */

/*
 * Functions absent from the DLL. Palette: NumColors 0x00RRGGBB colors, at most
 * 256. Images that were loaded must be freed with SolarFreeImage.
 *
 * An "indexed" image keeps the color numbers of the tiles, and not only the
 * colors: this is the form to give to an image editor.
 */
#define SC_PNG_TRANSPARENT 1 /* color 0 is transparent in the file */
/*
 * SolarSavePNG writes an indexed image: one byte per pixel, row by row.
 * SolarSavePNG24 writes 0x00RRGGBB pixels, those of the drawing functions.
 * Return 0 on failure.
 */
SC_API int SolarSavePNG(const char *FileName, const unsigned char *Pixels,
			unsigned int Width, unsigned int Height,
			const unsigned int *Palette, unsigned int NumColors,
			unsigned int Flags);
SC_API int SolarSavePNG24(const char *FileName, const unsigned int *TheMapBits,
			  unsigned int Width, unsigned int Height);
/*
 * SolarLoadPNG only reads indexed, non-interlaced images. Palette receives 256
 * colors, and *NumColors the number of those in the file; both can be NULL.
 * SolarLoadPNG24 reads all images, and ignores transparency. Return NULL on
 * failure.
 */
SC_API unsigned char *SolarLoadPNG(const char *FileName, unsigned int *Width,
				   unsigned int *Height, unsigned int *Palette,
				   unsigned int *NumColors);
SC_API unsigned int *SolarLoadPNG24(const char *FileName, unsigned int *Width,
				    unsigned int *Height);
SC_API void SolarFreeImage(void *Image);
/*
 * A tile sheet: the tiles of PixelMap (see SolarCreatePixelMap), with Columns
 * tiles per row. Returns 0 on failure.
 */
SC_API int SolarSaveTiles(const char *FileName, const unsigned char *PixelMap,
			  unsigned int NumTiles, unsigned int Columns,
			  const unsigned int *Palette, unsigned int NumColors,
			  unsigned int Flags);
/*
 * Reads back a modified sheet and stores at most NumTiles tiles in PixelMap.
 * Returns their number, 0 on failure. Palette is the one that was used to write
 * it: if the editor changed the order of the colors, or converted the image,
 * each pixel gets back the number of its color (the lowest, if two are equal).
 * Fails if a color is not in the palette, or if the sides of the image are not
 * multiples of 8.
 */
SC_API unsigned int SolarLoadTiles(const char *FileName,
				   unsigned char *PixelMap,
				   unsigned int NumTiles,
				   const unsigned int *Palette,
				   unsigned int NumColors);

/* ------------------------- emulator save states -------------------------- */

/*
 * Functions absent from the DLL. What the console contains at the time of the
 * save: this is the simplest way to know the real palettes.
 * Addresses are in bytes in Vram.
 */
#define SC_STATE_MESEN 1 /* Mesen 2, .mss files */
#define SC_STATE_SNES9X 2 /* Snes9x 1.52 and later, .000, .frz... files */

typedef struct SolarLayer {
	unsigned int TileMap, Tiles; /* addresses */
	unsigned int Columns, Rows; /* cells: 32 or 64 */
	unsigned int LargeTiles; /* cells of 16 x 16 pixels */
	unsigned int ScrollX, ScrollY;
	/* SC_2BPP, SC_4BPP, SC_8BPP, SC_MODE7_8BPP, or 0: unused layer */
	unsigned int GFXType;
	unsigned int FirstColor; /* of its palette 0; nonzero in mode 0 */
} SolarLayer;

typedef struct SolarState {
	unsigned int Emulator; /* SC_STATE_xxx */
	unsigned int Mode; /* 0 to 7 */
	unsigned int Layer3Priority; /* mode 1: layer 3 above all the rest */
	unsigned int Brightness; /* 0 to 15; 0 if the screen is off */
	/* bits 0 to 3: layers 1 to 4; bit 4: sprites */
	unsigned int MainScreen, SubScreen;
	SolarLayer Layers[4];
	SolarMode7 Mode7;
	/* sprites: first tiles, those from 256 to 511, and size code */
	unsigned int SpriteTiles, SpriteTiles2, SpriteSizes;
	unsigned char Vram[0x10000];
	unsigned char Cgram[0x200]; /* 256 colors, see SolarSNEStoPCRGB */
	unsigned char Oam[0x220]; /* 128 sprites */
	unsigned char Wram[0x20000]; /* $7E0000 to $7FFFFF */
} SolarState;
/*
 * Reads a save state of a Super Nintendo game; the format is recognized.
 * Returns 0 if the file is unreadable. SolarState takes 200 KB: avoid the
 * stack.
 */
SC_API int SolarLoadState(const char *FileName, SolarState *State);
/* Converts the 256 colors. The screen brightness is not applied. */
SC_API void SolarGetStatePalette(const SolarState *State,
				 unsigned int *PCPalette);
/*
 * Draws a layer, from 0 to 3, as video memory describes it: pixel (X, Y) of the
 * plane lands at the top left of the image, and the plane repeats. For the part
 * visible on screen, give ScrollX and ScrollY + 1.
 *   Extra   options of SolarRender8x8; SC_DRAW draws all priorities
 * In mode 7, X and Y are ignored and the matrix of the save state is applied.
 * Modes 5 and 6 have pixels half as wide. Offset per tile (modes 2, 4 and 6)
 * and changes made while the screen is drawn are not rendered.
 * Returns 0 if the mode does not have this layer.
 */
SC_API int SolarRenderLayer(unsigned int *TheMapBits, int TheWidth,
			    int TheHeight, const SolarState *State,
			    unsigned int Layer, int X, int Y,
			    unsigned int Extra);

#ifdef __cplusplus
}
#endif

#endif
