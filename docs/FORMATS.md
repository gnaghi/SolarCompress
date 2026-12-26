# Compression formats and related games

The library supports 186 compression formats, mostly used by Super Famicom / Super Nintendo games:

| Origin | Numbers | Formats |
|---|---|---:|
| Base formats (those of the original DLL) | 0 to 20, 100 to 103 | 25 |
| Routines of the games and cartridge chips, studied directly | 104 to 127, 252 to 254, 256 to 265 | 37 |
| [sfc-comp](https://github.com/sfc-comp/sfc-comp) | 128 to 239 | 112 |
| [SNES-decompression-tools](https://github.com/ProtonNoir/SNES-decompression-tools) by ProtonNoir | 240 to 251 | 12 |

Formats are grouped by principle. To find the one used by a game, see the [game index](#game-index). For 47 games, the
address of every known compressed block is listed in [games/](games/README.md).

## Reading the tables

- **Constant**: value for the `Format` parameter of `SolarDecompress` and `SolarRecompress`.
- **Limit**: maximum decompressed size in bytes, when compressing; empty = 65536.
- **Games**: at least part of the game's data uses this format. A game may use several, or store other data
  uncompressed. "(unused?)": the decompressor is in the ROM but does not seem to be used.

Two ideas come up everywhere. **LZ** replaces a sequence already seen by a copy (length and distance). **RLE** replaces a
repeated byte by a repeat count. The rest is a matter of coding: whole bytes, one-bit flags, variable-length prefixes or
Huffman codes.

## Base formats

Those of the original DLL. Exact descriptions: [formats/solar.md](formats/solar.md).

| Constant | No. | Principle | Limit | Games |
|---|---:|---|---|---|
| `SC_LZ1` | 0 | 3-bit type, 5-bit length; literals, one or two repeated bytes, increasing run, copy from an absolute address |  | Zelda no Densetsu - Kamigami no Triforce; Super Mario World; Super Mario World (Japanese version) |
| `SC_LZ2` | 1 | same as LZ1; only the byte order of the copy address differs |  | Zelda no Densetsu - Kamigami no Triforce; Super Mario World; Super Mario World 2 - Yoshi's Island |
| `SC_LZ3` | 2 | LZ2 with relative, bit-reversed and backward copies |  | Pokemon Gold; Pokemon Silver |
| `SC_LZ4` | 3 | 0x00-0xEF are literals, sixteen specialised commands |  | Live A Live; Super Mario RPG - Legend of the Seven Stars |
| `SC_LZ5` | 4 | LZ1 with relative and complemented copies |  | Sim City; Super Mario Kart; Space Bazooka; Super Scope 6; Metal Combat - Falcon's Revenge; Fire Emblem - Monshou no Nazo; Super Metroid |
| `SC_LZ6` | 5 | sparse tiles: mask and non-zero bytes, 16-byte blocks | 4096 | Sailor Moon (GB); Sailor Moon R (GB) |
| `SC_LZ7` | 6 | six ways to split bits between length and distance | 65535 | Seiken Densetsu 2; Seiken Densetsu 3; Secret of Mana; Trials of Mana |
| `SC_LZ8` | 7 | LZSS; ending pictures |  | Super Mario RPG - Legend of the Seven Stars |
| `SC_LZ9` | 8 | bytes < 0x80 need no flag | 65535 | Estpolis Denki; Hat Trick Hero 2; Estpolis Denki II; Chaos Seed - Fuusui Kairouki; Energy Breaker |
| `SC_LZ10` | 9 | bit stream, 256-byte window |  | ActRaiser; Soul Blader; ActRaiser 2 - Chinmoku heno Seisen; Gaia Gensouki; Slap Stick |
| `SC_LZ11` | 10 | 2 KB window | 65535 | Bokujou Monogatari; Chouaniki - Bakuretsu Rantou Hen; Gambler Jiko Chuushinha - Mahjong Kouisen; Gambler Jiko Chuushinha 2: Dorapon Quest; Joushou Mahjong Tenpai; Poko Nyan! Henpokorin Adventure; Monstania; Sengoku no Hasha - Tenka Nuno bu he no Michi |
| `SC_LZ12` | 11 | byte commands, 1 KB window |  | Gradius III; Akumajo Dracula; Contra Spirits; Axelay |
| `SC_LZ13` | 12 | chained blocks with a variable number of flags |  | Chrono Trigger |
| `SC_LZ14` | 13 | LZSS in groups of eight items | 65535 | Dragon Ball Z - Super Saiya Densetsu; Super Cup Soccer; Yokoyama Mitsuteru - Sangokushi; Super Professional Baseball 2; SD Kidou Senshi Gundam - V Sakusen Shidou; Volleyball Twin; SD Gundam Gaiden 2 - Entaku no Kishi; Super Tetris 2 + Bombliss; Namco Open; Oda Nobunaga - Haou no Gundan; USA Ice Hockey; Dragon Ball Z - Super Butoden; Yoshi no Road Hunting; Destructive; SD Kidou Senshi Gundam 2 (unused?); Super 3D Baseball; Nobuhiro Takeda no Super Cup Soccer; Dragon Ball Z - Super Butouden 2; Yokoyama Mitsuteru - Sangokushi 2; Kidou Senshi V Gundam; From TV Animation Slam Dunk - Shikyou Gekitotsu!!; Rokudenashi Blues - Taiketsu! Tokyo Shitennou; Yuu Yuu Hakusho 2 - Kakutou no Shou; Tetris Flash; Dragon Ball Z - Super Butouden 3; Hana no Keiji: Kumo no Kanata ni; Takeda Nobuhiro no Super League Soccer; Super Tetris 3; Super Moero!! Pro Yakyuu; From TV Animation Slam Dunk 2 - IH Yosen Kanzenban!!; Dragon Ball Z - Super Gokuu Den - Totsugeki Hen; Natsuki Crisis Battle; Ruin Arm; Dragon Ball Z - Super Gokuu Den - Kakusei Hen; From TV Animation Slam Dunk - SD Heat Up!!; Dragon Ball Z - Hyper Dimension; Famicom Tantei Club Part II: Ushiro ni Tatsu Shoujo; From TV Animation Slam Dunk - Shuueisha Limited |
| `SC_LZ15` | 14 | read backwards; decompressed by the Super FX chip |  | Vortex - The FX Robot Battle; Wild Trax; Star Fox; Star Fox 2 |
| `SC_LZ16` | 15 | 4bpp picture 128 pixels wide, runs of colour; Super FX |  | Super Mario World 2 - Yoshi's Island |
| `SC_LZ17` | 16 | 16-bit flag words, three kinds of copies |  | Honoo no Doukyuuji - Dodge Danpei; Shinseiki GPX Cyber Formula; Bishoujo Senshi Sailor Moon; Bishoujo Senshi Sailor Moon R; Bishoujo Senshi Sailor Moon S - Jousai Rantou! Shuyaku Shudatsusen; Bishoujo Senshi Sailor Moon - Another Story; Bishoujo Senshi Sailor Moon S - Kondo ha Puzzle de Oshioki yo; Go Go Ackman 2; Go Go Ackman 3; Libble Rabble; Ongaku Tsukuru Kanadeeru; Shin Nippon Pro Wrestling '94 - Battlefield in Tokyo Dome; Popoitto Hebereke; Stardust Suplex; Zero 4 Champ RR-Z; Hourai Gakuen no Bouken! - Tenkousei Scramble |
| `SC_LZ18` | 17 | sparse tiles of 16, 32 or 64 bytes | multiple of 16 | Bishoujo Senshi Sailor Moon R |
| `SC_LZ19` | 18 | simplified LZ3, absolute copies |  | Jumbo Ozaki no Hole in One; Hyper Zone; Card Master - Rimusaria no Fuuin; Alcahest; Mother 2 - Gyiyg no Gyakushuu; Kirby Bowl; Hoshi no Kirby Super Deluxe; Itoi Shigesato no Bass Tsuri No.1; Hoshi no Kirby 3; Kirby no Kirakira Kids; Othello World; Okamoto Ayako to Match Play Golf - Ko Olina Golf Club In Hawaii; Las Vegas Dream In Golden Paradise; Sim City 2000; Kirby's Adventure (NES) |
| `SC_LZ20` | 19 | LZ2 with 16-bit lengths |  | Marvelous - Mouhitotsu no Takarajima |
| `SC_LZ21` | 20 | 1 KB window; size given in Format2 |  | Dragon Quest VI - Maboroshi no Daichi; Dragon Quest III - Soshite Densetsu he... |
| `SC_RLE1` | 100 | literals and runs, ends with FF FF; level layouts |  | Super Mario World |
| `SC_RLE2` | 101 | same as RLE1 without an end mark; overworld map |  | Super Mario World |
| `SC_RLE3` | 102 | groups of 8: the most frequent byte and the exceptions |  | Mega Man X |
| `SC_RLE4` | 103 | a doubled byte is followed by the repeat count |  | Radical Dreamers |

## Formats taken from the games

None of the projects quoted above describes these. They were written from the 65816 code of the games. Exact descriptions:
[formats/games.md](formats/games.md), and [formats/tiles.md](formats/tiles.md) for `SC_FRONT_MISSION_TILES`.

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_ARDY_HUFFMAN` | 104 | Huffman, the tree precedes the data |  | Ardy Lightfoot (levels) |
| `SC_DRAGON_SLAYER` | 105 | 9-bit values, two usual ones, repeat bits | multiple of 2 | Dragon Slayer - Eiyuu Densetsu (maps) |
| `SC_SECRET_OF_MANA_TILES` | 106 | one bit per byte: new, or same as two bytes earlier |  | Secret of Mana, Trials of Mana (tiles) |
| `SC_SECRET_OF_MANA_MAP` | 107 | tilemap cells coded from the previous one | multiple of 2 | Secret of Mana (tables of 16x16 blocks) |
| `SC_TALES_TILEMAP` | 108 | low bytes by groups of four, high bytes in RLE | 65528, multiple of 8 | Tales of Phantasia (tilemaps) |
| `SC_TRIALS_OF_MANA_SPRITES` | 109 | tiles without their empty planes, then SC_SECRET_OF_MANA_TILES | 32736, multiple of 32 | Trials of Mana (sprites, map tiles) |
| `SC_SECRET_OF_MANA_PIECE` | 110 | rectangles; copies from the left or from the rows above | 128 x 128 cells | Secret of Mana (maps) |
| `SC_TRIALS_OF_MANA_LZSS` | 111 | LZSS, 2 KB window; the block holds no size |  | Trials of Mana (files of table `$FE:91E4`) |
| `SC_TRIALS_OF_MANA_PIECE` | 112 | same idea as 110, with 16-bit cells | 64 x 255 cells | Trials of Mana (maps) |
| `SC_TRIALS_OF_MANA_BLOCKS` | 113 | tile numbers from patterns, attributes in RLE | exactly 2048 | Trials of Mana (tables of 16x16 blocks) |
| `SC_SNES_BRR` | 114 | sound samples: 16 samples in 9 bytes, **lossy** | multiple of 32 | every game of the console |
| `SC_TACTICS_OGRE_3` | 115 | copies from a dictionary shared by many blocks | 65535 | Tactics Ogre (tiles, tilemaps, sprites) |
| `SC_FF6_TEXT` | 116 | one byte for a pair of characters |  | Final Fantasy VI (dialogue) |
| `SC_CHRONO_TRIGGER_TEXT` | 117 | one byte for a word |  | Chrono Trigger (dialogue) |
| `SC_SUPER_MARIO_RPG_TEXT` | 118 | one byte for a word |  | Super Mario RPG (dialogue) |
| `SC_ARDY_ZERO` | 119 | runs of zeros only |  | Ardy Lightfoot (tiles, small tables) |
| `SC_SHADOWRUN_TEXT` | 120 | Huffman, one tree for all texts, leaves of one or two characters |  | Shadowrun (all texts) |
| `SC_RIVERSE_KIDS` | 121 | LZSS with three kinds of copies | 65535 | Riverse Kids (all files) |
| `SC_SDD1` | 122 | S-DD1 chip: each bit predicted from its neighbours, adaptive Golomb codes |  | Star Ocean, Street Fighter Alpha 2 (tiles) |
| `SC_SPC7110` | 123 | SPC7110 chip: each pixel predicted from its neighbours, arithmetic coding |  | Tengai Makyou Zero, Momotarou Dentetsu Happy, Super Power League 4 (tiles) |
| `SC_MEGA_MAN_X2` | 124 | LZSS, 1 KB window, relative distances |  | Mega Man X2 (tiles) |
| `SC_ZELDA_TEXT` | 125 | one byte for a word |  | The Legend of Zelda - A Link to the Past (dialogue) |
| `SC_DRAGON_QUEST_TEXT` | 126 | Huffman, one tree for all texts, 16-bit characters | multiple of 2 | Dragon Quest III, Dragon Quest VI (dialogue) |
| `SC_DRAGON_QUEST_5` | 127 | literals and runs |  | Dragon Quest V (monsters, screens) |
| `SC_BREATH_OF_FIRE` | 256 | groups of 16 bytes: a common byte, a mask, the other bytes | multiple of 16 | Breath of Fire (graphics) |
| `SC_BREATH_OF_FIRE_2` | 257 | same idea, two variants | multiple of 16 | Breath of Fire II (graphics) |
| `SC_BREATH_OF_FIRE_TEXT` | 258 | two bytes for a word |  | Breath of Fire (dialogue) |
| `SC_BREATH_OF_FIRE_2_TEXT` | 259 | two bytes for a word |  | Breath of Fire II (dialogue) |
| `SC_DRAGON_QUEST_5_TEXT` | 260 | Huffman, one tree for the dialogue, one for the names | multiple of 2 | Dragon Quest V (dialogue, names) |
| `SC_DRAGON_QUEST_5_MAP` | 261 | drawing commands packed to the bit | multiple of 2 | Dragon Quest V (maps) |
| `SC_TRIALS_OF_MANA_XOR` | 262 | tiles; each line XOR the one above, zeros left out | multiple of 32 | Trials of Mana (large pictures) |
| `SC_TRIALS_OF_MANA_FRAME` | 263 | list of 16x16 pieces, in three streams; tiles by 5-bit runs | 1 to 15 pieces | Trials of Mana (frames of the sprites) |
| `SC_TRIALS_OF_MANA_CHAIN` | 264 | close to SC_BAHAMUT_LAGOON: chained blocks with a variable number of flags |  | Trials of Mana (scenery, animated tiles) |
| `SC_FF6_JAPAN_TEXT` | 265 | one byte for a word |  | Final Fantasy VI, Japanese version (dialogue) |

## Families

The same routine, or a close variant, was recognised in several games by searching the ROMs for its instructions:

| Family | Games checked |
|---|---|
| `SC_LZ7`, `SC_SECRET_OF_MANA_TILES` (Square) | Secret of Mana, Trials of Mana |
| `SC_SECRET_OF_MANA_PIECE`, `SC_TRIALS_OF_MANA_PIECE` (same principle, other codes) | Secret of Mana; Trials of Mana |
| `SC_LZ14` (same code) | the three From TV Animation Slam Dunk games: 2 - IH Yosen Kanzen Ban!!, SD Heat Up!!, Shuueisha Limited |
| `SC_KONAMI_2`, `SC_KONAMI_2_R` (Konami; extends `SC_LZ12`, used by Gradius III) | Batman Returns, The Adventures of Batman & Robin, Tiny Toon Adventures, Ganbare Goemon 3 |
| `SC_LZ1` / `SC_LZ2` (Nintendo) | Super Mario All-Stars, Super Mario World, A Link to the Past |
| `SC_LZ21`, `SC_DRAGON_QUEST_TEXT` (same code, other addresses) | Dragon Quest III, Dragon Quest VI |
| `SC_TALES_OF_PHANTASIA` | Tales of Phantasia, Star Ocean |
| `SC_PITFALL` | The Lost Vikings, The Lost Vikings 2 |

Two games of one series do not always share a format: Dragon Slayer - Eiyuu Densetsu has its own, the second episode uses
LHA; Front Mission and Gun Hazard also differ, and so do Mega Man X
and X2. Dragon Quest I & II, III and V use three different schemes. Breath of Fire and Breath of Fire II have the same ideas, but not the same codes. `SC_SNES_BRR` is the only format common to all the games: the sound chip imposes it.

## LZSS with flags, 16-bit copies

A flag byte announces eight items: a literal byte, or a 16-bit copy holding length and distance. It is the most
common scheme; many games reuse the LZSS of Haruhiko Okumura (4 KB circular window, copies of 3 to 18 bytes, prefilled
buffer). The formats mainly differ in the header, the layout of the 16 bits and the initial content of the buffer.
Exact descriptions: [formats/lzss.md](formats/lzss.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_ACTION_PACHIO` | 128 | Okumura, buffer filled with spaces; decompressed then compressed size first | 32768 | Populous 2 - Trials of the Olympian Gods; Action Pachio; Super Back To The Future 2; Higashio Osamu Kanshuu - Super Pro Yakyuu Stadium; Keiba Eight Special - Hi Baken Kounyuu Jutsu; Keiba Eight Special 2 - Hi Baken Kounyuu Jutsu; Galaxy Wars; The Pirates of Dark Water |
| `SC_KEIBA_EIGHT_SPECIAL_2` | 171 | same as ACTION_PACHIO; a different part of the buffer is usable | 32768 | Keiba Eight Special 2 - Hi Baken Kounyuu Jutsu |
| `SC_DEKITATE_HIGH_SCHOOL_1` | 143 | same as ACTION_PACHIO; a different part of the buffer is usable | 32768 | Dekitate High School |
| `SC_DEKITATE_HIGH_SCHOOL_2` | 144 | same as ACTION_PACHIO; a different part of the buffer is usable | 32768 | Mr. Do!; Dekitate High School; Tower Dream |
| `SC_KEIRIN_OU` | 172 | same as ACTION_PACHIO; a different part of the buffer is usable | 32768 | Nakano Kouichi Kanshuu - Keirin Ou |
| `SC_SUPER_DUNK_STAR` | 222 | same as ACTION_PACHIO; a different part of the buffer is usable | 32768 | Super Dunk Star |
| `SC_LOVE_QUEST` | 181 | same as DEKITATE_HIGH_SCHOOL_2; raw data when both sizes are equal | 32768 | Love Quest |
| `SC_LEMMINGS` | 179 | Okumura, buffer of zeros; compressed size first |  | Lemmings; Sugoi Hebereke; Hashire Hebereke; Deae Tonosama Appare Ichiban; Ouchan no Oekaki Logic |
| `SC_MAKA_MAKA` | 184 | same as LEMMINGS; maximum distance 0xFFF | 32768 | Maka Maka |
| `SC_GIONBANA` | 163 | same as LEMMINGS; 24-bit compressed size | 32768 | Super F1 Circus 3; Ginga Eiyuu Densetsu - Gionbana; Kouryaku Casino Bar; Mahjong Hanjouki; Nichibutsu Collection 1; Nichibutsu Collection 2 |
| `SC_FINAL_STRETCH` | 160 | Okumura, buffer of zeros; both sizes first | 65535 | Final Stretch; Drift King Shutokou Battle '94; Bike Daisuki - Hashiri ya Tamashii; Drift King Shutokou Battle 2 - Tsuchiya Keiichi & Bandou Masaaki; Bakutou Dodgers - Bumps-Shima wa Oosawagi; GP-1 Part II; Super Adventure Island II |
| `SC_DQ12` | 152 | Okumura, buffer of zeros; big-endian decompressed size |  | Dragon Quest 1 & 2 |
| `SC_DQ5_2` | 153 | Okumura, buffer of zeros; little-endian decompressed size |  | Dragon Quest V - Tenkuu no Hanayome; Desert Strike - Return to the Gulf; Shin Nippon Pro Wrestling - Chou Senshi in Tokyo Dome; Hatayama Hachi no Pro Yakyuu News Jitsmeiban; Nakajima Satoru Kanshuu F-1 Hero '94; The Amazing Spider-Man - Lethal Foes; Kagakusha Harley no Haran Banjou; Doraemon 4 - Nobita to Tsuki no Oukoku |
| `SC_ODEKAKE_LESTER` | 188 | same as DQ5_2; maximum distance 0xFFF | 65535 | Odekake Lester - Lelele no Le (^^; |
| `SC_IHATOVO_MONOGATARI` | 168 | Okumura, buffer of zeros; 32-bit decompressed size |  | Ihatovo Monogatari; Cyborg 009; Thoroughbred Breeder 2; Hissatsu Pachinko Collection; Hissatsu Pachinko Collection 2; Simulation Pro Yakyuu; Hissatsu Pachinko Collection 3; Furuta Atsuya no Simulation Pro Yakyuu 2 (unused?); Thoroughbred Breeder 3 |
| `SC_SUPER_JINSEI_GAME` | 223 | Okumura, buffer of zeros, no header |  | The Game of Life - Super Jinsei Game; The Game of Life - Super Jinsei Game 2; Best Shot Pro Golf; The Game of Life - Super Jinsei Game 3 |
| `SC_HANJUKU_HERO` | 166 | Okumura; the buffer starts with useful sequences; two 32-bit sizes |  | Hanjuku Hero - Hanjuku Eiyuu Aa, Sekai yo Hanjuku Nare...!!; Leading Jockey; Leading Jockey 2; Ace o Nerae!; Tenshi no Uta: Shiroki Tsubasa no Inori; Zan 3 Spirits; Magical Pop'n; Zan 2 Spirits; Sangokushi Seishi - Tenbu Spirits; Hiouden - Mamono-tachi Tono Chikai |
| `SC_FF5` | 157 | 2 KB window, copies of 3 to 34 bytes; decompressed size |  | Final Fantasy V |
| `SC_FF6` | 158 | 2 KB window, copies of 3 to 34 bytes; compressed size |  | Final Fantasy VI; Rudra no Hihou |
| `SC_MARIOS_SUPER_PICROSS` | 185 | 4 KB window; length in the low bits |  | Mario no Super Picross; Mini Yonku Let's & Go!! - Power WGP 2 |
| `SC_PICROSS_NP` | 193 | same as MARIOS_SUPER_PICROSS; buffer filled from its start | 65535 | Mini Yonku Let's & Go!! - Power WGP 2; Picross NP Vol. 1; Picross NP Vol. 2; Picross NP Vol. 3; Picross NP Vol. 4; Picross NP Vol. 5; Picross NP Vol. 6; Picross NP Vol. 7; Picross NP Vol. 8 |
| `SC_RS3_1` | 202 | relative distances (4 KB); compressed size |  | Romancing Sa-Ga 3 |
| `SC_TENCHI_WO_KURAU` | 233 | relative distances (4 KB); decompressed size |  | Tenchi wo Kurau - Sangokushi Gunyuuden; Madara Saga - Youchien Senki Madara |
| `SC_WIZARDRY_5_2` | 237 | 1 KB window, copies of 3 to 66 bytes, no header |  | Wizardry V - Heart of the Maelstrom |
| `SC_WIZARDRY_6` | 238 | 2 KB window, copies of 3 to 34 bytes; compressed size |  | Super Family Circuit; Wizardry 6 - Bane of the Cosmic Forge |
| `SC_DOKAPON` | 148 | the 16 bits are split between distance and length as chosen by the block, from 15 + 1 to 8 + 8 | 32768 | Kessen! Dokapon Oukoku 4 - Densetsu no Yusha Tachi; Dokapon 3・2・1 - Arashi o Yobu Yuujou |
| `SC_SUPER_SOUKOBAN` | 226 | same idea with a circular buffer; type 4 = raw data | 65535 | Super Soukoban; Cyber Knight II - Chikyuu Teikoku no Yabou; Appleseed - Prometheus no Shintaku; Dear Boys; Illvanian no Shiro - Ruins of Illvanian; Super Pachinko Taisen; Super Gussun Oyoyo; Logos Panic GO.A.I.SA.TU.; Lodoss Tou Senki; Super Gussun Oyoyo 2 |
| `SC_DRAGON_KNIGHT_4` | 154 | LZSS; a negative size announces raw data | 32768 | Dragon Knight 4 |
| `SC_DRAGON_KNIGHT_4_4BPP` | 155 | same as DRAGON_KNIGHT_4, for 4bpp tiles | 32768, multiple of 32 | Dragon Knight 4 |
| `SC_KIKI_KAIKAI` | 173 | a type byte (0 or 1) before the size |  | Kiki Kaikai - Nazo no Kuro Manto; Zen Nippon Pro-Wrestling; Ghost Sweeper Mikami - Joreishi ha Nice Body; Zen Nippon Pro-Wrestling Dash - Sekai Saikyou Tag; The Ninja Warriors Again; Fortune Quest - Dice wo Korogase; Kiki Kaikai - Tsukiyo Soushi; Zen Nippon Pro-Wrestling Fight da Pon!; Mighty Morphin Power Rangers |
| `SC_WILD_GUNS` | 235 | same as KIKI_KAIKAI, plus type 2: RLE on 16-bit words |  | Wild Guns; Shimono Masaki no Fishing To Bassing; Saibara Reiko no Mahjong Hourouki; Zen Nippon Pro-Wrestling 2 - 3-4 Budoukan; Ohmono Black Bass Fishing - Jinzouko Hen; Heian Fuuunden; Shin Kidou Senki Gundam Wing - Endless Duel; Gekisou Sentai Car Rangers; Casper |
| `SC_GHOUL_PATROL` | 245 | Okumura, buffer filled with spaces; compressed size |  | Ghoul Patrol |
| `SC_PITFALL` | 247 | 4 KB window filled from its start; decompressed size | 65535 | Pitfall - The Mayan Adventure; The Lost Vikings; The Lost Vikings 2 |
| `SC_DOOM_TROOPERS` | 244 | no size: a copy made of two zero bytes marks the end |  | Mutant Chronicles - Doom Troopers |

## Flags and varied commands

One bit still separates a literal from a command, but the command has several forms or a variable size.
Exact descriptions: [formats/flags.md](formats/flags.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_MUJINTOU_MONOGATARI` | 186 | copies of 3 bytes or more, length extended by one byte | 65535 | Mujintou Monogatari |
| `SC_CB_CHARA_WARS` | 141 | the header gives the minimum length and whether long copies exist | 32768 | CB Chara Wars - Ushinawareta Gag; 46 Okunen Monogatari - Harukanaru Eden he |
| `SC_ASUKA_KENZAN_1` | 133 | a byte < 0x80 needs no flag |  | Asuka Kenzan |
| `SC_SUPER_ROBOT_WARS` | 225 | short copies (2 to 5 bytes, distance 0x100) or long ones (distance 0x2000) |  | Hero Senki - Project Olympus; Dai 3 Ji Super Robot Taisen; Super Robot Taisen EX; Ghost Chaser Densei; Dai 4 Ji Super Robot Taisen; Super Robot Taisen Gaiden - Masou Kishin - The Lord Of Elemental |
| `SC_TACTICS_OGRE_2` | 229 | variant of SUPER_ROBOT_WARS |  | Tactics Ogre - Let Us Cling Together |
| `SC_TENCHI_SOUZOU` | 232 | variant of SUPER_ROBOT_WARS |  | Tenchi Souzou |
| `SC_TALES_OF_PHANTASIA` | 230 | type 0x80: raw data; 0x81: copies; 0x83: copies and runs |  | Tales of Phantasia; Star Ocean |
| `SC_SD_GUNDAM_GNEXT` | 204 | 4 KB circular buffer, odd lengths only | 32768 | SD Gundam GNEXT |
| `SC_FRONT_MISSION_2` | 162 | the header gives the number of commands | 65535 | Front Mission |
| `SC_FLINTSTONES` | 161 | two of the commands take their distance from a table |  | The Flintstones - The Treasure of Sierra Madrock; Aoki Densetsu Shoot!; Sim City Jr. |
| `SC_LENNUS_2` | 180 | signature `YP` or `YQ`; lengths taken from a table |  | Lennus 2 - Fuuin no Shito |
| `SC_KAMEN_RIDER_SD` | 170 | table of repeated bytes; a header of 0x20 or 0x40 selects a table of the game | 65535 | Kamen Rider SD - Shutsugeki!! Rider Machine |
| `SC_KNIGHTS_OF_THE_ROUND` | 174 | two streams; four frequent bytes in the header | 65535 | Knights of the Round; Magic Sword |
| `SC_SOTSUGYOU_BANGAI_HEN` | 215 | same as LZ10 without the size; 256-byte buffer filled with spaces |  | Sotsugyou Bangai Hen - Nee Mahjong Shiyo!; Majuu Ou |
| `SC_BAHAMUT_LAGOON` | 135 | close to LZ13: chained blocks with a variable number of flags |  | Bahamut Lagoon |

## Byte-aligned commands

No bit stream: the first byte gives the type of the command and part of its length. Decompression is fast, and these
formats handle the repetitions found in tiles and maps well. Exact descriptions: [formats/bytes.md](formats/bytes.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_KONAMI_2` | 176 | same as LZ12, with long runs of zeros | 32768 | Ganbare Goemon - Yuki Hime Kyuushutsu Emaki; Parodius Da! Shinwa kara Owarai he; Teenage Mutant Ninja Turtles - Turtles In Time; Tiny Toon Adventures - Buster Busts Loose; Batman Returns; Pop'n Twinbee; Teenage Mutant Ninja Turtles: Mutant Warriors; Ganbare Goemon 2 - Kiteretsu Shougun Magginesu; Twinbee - Rainbow Bell Adventure; Jikkyou Powerful Pro Yakyuu '94; Lethal Enforcers; Shin Mahjong; Sparkster; Tiny Toon Adventures - Dotabata Dai Undoukai; Jikkyou World Soccer - Perfect Eleven; Tsuyoshi Shikkarai Shinasai: Taisen Puzzle Dama; Gokujou Parodius - Kako no Eikou o Motomete; Ganbare Goemon 3 - Shishi Juuroku Hyoue no Karakuri Manjigatame; Jikkyou Powerful Pro Yakyuu 2; Akumajou Dracula XX; Jikkyou World Soccer 2 - Fighting Eleven; NBA Jikkyou Basket - Winning Dunk; Chibi Maruko Chan - Mezase! Minami no Island!!; Jikkyou Oshaberi Parodius - Forever With Me; Ganbare Goemon 4 - Kirakira Douchuu - Boku ga Dancer ni Natta Riyuu; Tokimeki Memorial - Densetsu no Ki no Shita de; Jikkyou Powerful Pro Yakyuu 3; Jikkyou Keiba Simulation Stable Star; Soreyuke Ebisumaru Karakuri Meiro - Kieta Goemon no Nazo!!; Jikkyou Powerful Pro Yakyuu '96 - Kaimaku Ban; Jikkyou Power Pro Wrestling '96 - Max Voltage; Animaniacs; Jikkyou Powerful Pro Yakyuu 3 - '97 Haru; Jikkyou Powerful Pro Yakyuu - Basic Ban '98 |
| `SC_KONAMI_2_R` | 177 | same as KONAMI_2, even and odd bytes separated in each block of 16 | 32768, multiple of 16 | Tiny Toon Adventures - Buster Busts Loose; Batman Returns; Pop'n Twinbee; Ganbare Goemon 2 - Kiteretsu Shougun Magginesu; Jikkyou Powerful Pro Yakyuu '94; Lethal Enforcers; Shin Mahjong; Tiny Toon Adventures - Dotabata Dai Undoukai; Jikkyou World Soccer - Perfect Eleven; Tsuyoshi Shikkarai Shinasai: Taisen Puzzle Dama; Gokujou Parodius - Kako no Eikou o Motomete; Ganbare Goemon 3 - Shishi Juuroku Hyoue no Karakuri Manjigatame; Jikkyou Powerful Pro Yakyuu 2; Akumajou Dracula XX; Jikkyou World Soccer 2 - Fighting Eleven; NBA Jikkyou Basket - Winning Dunk; Chibi Maruko Chan - Mezase! Minami no Island!!; Jikkyou Oshaberi Parodius - Forever With Me; Ganbare Goemon 4 - Kirakira Douchuu - Boku ga Dancer ni Natta Riyuu; Tokimeki Memorial - Densetsu no Ki no Shita de; Jikkyou Powerful Pro Yakyuu 3; Jikkyou Keiba Simulation Stable Star; Soreyuke Ebisumaru Karakuri Meiro - Kieta Goemon no Nazo!!; Jikkyou Powerful Pro Yakyuu '96 - Kaimaku Ban; Jikkyou Power Pro Wrestling '96 - Max Voltage; Animaniacs; Jikkyou Powerful Pro Yakyuu 3 - '97 Haru; Jikkyou Powerful Pro Yakyuu - Basic Ban '98 |
| `SC_MADARA_2` | 182 | copies, runs, constant nibbles, every other byte constant |  | Mouryou Senki Madara 2 |
| `SC_SHIN_MEGAMI_TENSEI_2` | 209 | literals, copies, runs, runs of zeros, every other byte zero |  | Majin Tensei; Shin Megami Tensei 2; Shin Megami Tensei if...; Majin Tensei 2 - Spiral Nemesis |
| `SC_PAPUWA` | 192 | literals, and five kinds of copies depending on length and distance | 65535 | Nangoku Shounen Papuwa-kun; Kindai Mahjong Special |
| `SC_POPFUL_MAIL` | 194 | a 7-byte copy is extended by bytes 0x60 to 0x7F |  | Popful Mail; Ys 5 - Ushinawareta Suna no Miyako Kefin; Ys 5 - Ushinawareta Sunano Miyako Kefin - Expert |
| `SC_SANSARA_NAGA_2` | 203 | signature `P2`; literals and three kinds of copies | 65535 | Sansara Naga 2 |
| `SC_TACTICS_OGRE_1` | 228 | close to SANSARA_NAGA_2 | 65535 | Tactics Ogre - Let Us Cling Together |
| `SC_FE4` | 156 | many commands; some refer to bytes already read from the compressed stream |  | Panel de Pon; Fire Emblem - Seisen no Keifu; Super Famicom Wars; Fire Emblem - Thracia 776 (ROM Version) |
| `SC_SUPER_BOMBERMAN_5` | 220 | 3-bit type, 5-bit length: raw, increasing run, or copy at a fixed distance | 33024 | Super Bomberman 5 |
| `SC_RAYEARTH` | 197 | 6-bit length, 10-bit distance, extended by one byte when needed | 65535 | Magic Knight Rayearth - Mahou Kishi; Gakkou de Atta Kowai Hanashi |
| `SC_FFUSA` | 159 | literals stored apart, after the commands |  | Final Fantasy USA - Mystic Quest |
| `SC_SUPER_DONKEY_KONG` | 221 | 6-bit lengths, and a table of 64 byte pairs |  | Donkey Kong Country |
| `SC_RAREWARE` | 196 | works on nibbles; 39-byte header with the frequent values |  | Donkey Kong Country 2 - Diddy's Kong Quest; Donkey Kong Country 3 - Dixie Kong's Double Trouble |
| `SC_HEBEREKES_POPOON` | 167 | header of 14 frequent distances and 15 frequent lengths |  | Hebereke no Popoon; LaPlace no Ma; Game no Tetsujin - The Shanghai; Hissatsu Pachinko Collection 4 |

## Fixed variable-length codes

Lengths and distances use prefixes chosen once and for all by the game: common values take few bits.
Exact descriptions: [formats/codes.md](formats/codes.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_ADDAMS_FAMILY` | 129 | literals and copies in a single bit stream |  | The Addams Family; Alfred Chicken |
| `SC_JURASSIC_PARK` | 169 | same as ADDAMS_FAMILY, bytes swapped in pairs |  | Cool World; Jurassic Park |
| `SC_SKY_MISSION` | 210 | literals and copies in a single bit stream |  | Sky Mission |
| `SC_RIDDICK_BOWE` | 198 | same as SKY_MISSION, literals stored apart |  | Riddick Bowe Boxing |
| `SC_KOEI` | 175 | three interleaved streams: flags, literals, codes |  | Super Dai Koukai Jidai; Super Mahjong Taikai; Teitoku no Ketsudan; Super Royal Blood; Sangokushi III; Europe Sensen; Leading Company; Super Aoki Ookami to Shiroki Meshika - Genchou Hishi; Air Management 2 - Koukuu Ou wo Mezase; Taikou Risshiden; Super Nobunaga no Yabou Zen Koku Ban; Nobunaga no Yabou - Haouden; Top Management 2; Dai Koukai Jidai 2; Dokuritsu Sensou - Liberty Or Death; Kouryuuki; Super Sangokushi; Angelique; Mahjong Taikai 2; Sangokushi 4; Teitoku no Ketsudan II; Winning Post 2; EMIT Vol. 1 - Toki no Maigo; EMIT Vol. 2 - Inochigake no Tabi; EMIT Vol. 3 - Watashi ni Sayonara wo; Angelique - Premium Box; Sangokushi Eiketsuden; Nobunaga no Yabou - Tenshouki; Angelique Voice Fantasy; Winning Post 2 - Program '96; Sutobasu Yarou Show - 3 On 3 Basketball; Miracle Casino Paradise; J. League Excite Stage '94; Doraemon 2 - Nobita no Toys Land Daibouken; Lupin Sansei - Densetsu no Hihou o Oe; J. League Excite Stage '95; Donald Duck - Mahou no Boushi; Alice no Paint Adventure; St. Andrews - Eikou to Rekishi no Old Course; J. League Excite Stage '96; Ultra Seven; Mahjong Gokuu Tenjiku; Human Grand Prix; Super Fire Pro Wrestling 2; Dragon's Earth; Septentrion; Super Formation Soccer 2; Human Baseball; Human Grand Prix 2; Super Fire Pro Wrestling 3: Final Bout; Super Fire Pro Wrestling 3 Easy Type; Super Formation Soccer 94 - World Cup Final Data; Taekwon-Do; Fire Pro Joshi - All Star Dream Slam; Super Final Match Tennis; The Firemen; Super Formation Soccer 94 - World Cup Final Data; Human Grand Prix 3 - F1 Triple Battle; Tadaima Yuusha Boshuuchuu Okawari; Super Fire Pro Wrestling Special; Waku Waku Ski Wonder Shoot; Super Formation Soccer 95 - della Series A; Super Fire Pro Wrestling Queen's Special; Human Grand Prix IV - F1 Dream Battle; Clock Tower; Super Fire Pro Wrestling X; Super Fire Pro Wrestling X Premium; Super Formation Soccer 96 World Club Edition |
| `SC_BATTLE_CROSS` | 136 | same as KOEI, the three streams kept apart |  | Battle Cross |
| `SC_DERBY_STALLION_2` | 146 | bytes on one side, bits on the other |  | Derby Stallion II; Derby Stallion III (unused?); Derby Stallion 96 (unused?); Derby Stallion '98 (unused?) |
| `SC_LEGEND` | 178 | eight bits of the distance as a byte, the rest in the bits |  | Legend; Iron Commando - Kotetsu no Senshi |
| `SC_ASUKA_KENZAN_2` | 134 | reversed prefixes; two-byte copies have their own distances |  | Asuka Kenzan |
| `SC_DER_LANGRISSER` | 145 | 4-bit or 8-bit distance |  | Shougi Fuurin Kazan; Der Langrisser |
| `SC_POWER_PIGGS` | 195 | copies given by address; address 0 ends the block | 32768 | Power Piggs of the Dark Age |
| `SC_WIZARDRY_5_1` | 236 | a zero byte takes 5 bits; copies: 4-bit length, 9-bit distance |  | Wizardry V - Heart of the Maelstrom |
| `SC_OSCAR` | 190 | the bit count of the distance comes first; 0 announces literals |  | Oscar (US); Whizz (US); Realm (US) |
| `SC_SOUL_AND_SWORD` | 216 | runs of literals and copies |  | Soul & Sword; Kidou Butoden G Gundam; Yam Yam; Magic Knight Rayearth - Mahou Kishi; Gakkou de Atta Kowai Hanashi; Bakumatsu Korinden Oni |
| `SC_DANZARB` | 142 | address written with just enough bits for the current position |  | Ryuu Kihei Dan Danzarubu |
| `SC_SMASH_TV` | 212 | literals on one side, bits on the other; numbers written bit by bit with a stop bit |  | Smash T.V.; NBA All-Star Challenge; Super High Impact |
| `SC_BATTLETECH` | 137 | same as SMASH_TV, with one more word first |  | BattleTech |
| `SC_STARGATE` | 218 | close to SMASH_TV; literals are always followed by a copy | 65535 | Stargate |
| `SC_SHADOWRUN` | 207 | same as STARGATE with inverted bits | 65535 | Shadowrun; Choplifter 3 - Rescue Survive; True Lies; Trump Island |
| `SC_ASAMESHIMAE_NYANKO` | 130 | groups of literals alternate with groups of copies | 65535 | Asameshimae Nyanko; Araiguma Rascal |
| `SC_ASAMESHIMAE_NYANKO_4BPP` | 131 | the same, for 4bpp tiles | 65504, multiple of 32 | Asameshimae Nyanko (unused?); Araiguma Rascal (unused?) |
| `SC_MAHOUJIN_GURU_GURU` | 183 | codes for the zero byte, runs of zeros and the byte repeated at distance two | 65535 | Mahoujin Guru Guru; Hyper Iria |
| `SC_SYNDICATE` | 227 | field sizes given by the header; the length field adapts |  | Syndicate |
| `SC_CANNON_FODDER` | 140 | the length and distance fields change size along the way |  | Cannon Fodder |

## Compressors from the PC

Bit stream read by 16-bit words or by bytes, with whole bytes in between: DIET by Teddy Matsumoto, ProPack by Rob
Northen, and their relatives. Exact descriptions: [formats/pack.md](formats/pack.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_DIET` | 147 | 17-byte header with signature `dlz` and CRC-16 |  | P-Man; Incantation (US); Lamborghini - American Challenge (US); Micro Machines (US); Prince of Persia 2 - The Shadow & The Flame (US); Sink or Swim (US) |
| `SC_TAMOLYMPIC` | 231 | relative of DIET, no header | 65535 | Waratte Iitomo! Tamorin Pick |
| `SC_PAC_IN_TIME` | 191 | three methods (signatures 0x3439, 0xA44A, 0xA55A), including the DIET one |  | Pac-In-Time |
| `SC_ROB_NORTHEN_2` | 200 | ProPack, method 2 |  | Animal Buranden - Brutal; Cool Spot; Donald no Maui Mallard; Dragon's Magic; Earthworm Jim; Frank Thomas' Big Hurt Baseball; The Jungle Book; Mickey Mania - The Timeless Adventures of Mickey Mouse; NFL Quarterback Club '96; Pink Panther In Pink Goes To Hollywood; Pinocchio; Revolution X; Rise Of The Robots; Stone Protectors; Street Racer; Super James Pond 2; Putty Moon; Super Snakey; Disney's Toy Story; World Class Rugby; World Class Rugby 2 - Kokunai Gekitou Hen '93; World Cup Striker; World Soccer |
| `SC_SMURFS` | 213 | variant of ROB_NORTHEN_2 |  | The Sumrfs |
| `SC_SPIROU` | 217 | variant of ROB_NORTHEN_2 |  | Spirou; The Adventures of Tintin: Prisoners of the Sun; Lucky Luke |

## Texts with Huffman codes and a dictionary

Trees and words are shared by the whole game and stay in the ROM. The encoder looks for the shortest sequence of
characters and words. Exact descriptions: [formats/games.md](formats/games.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_TRIALS_OF_MANA_TEXT` | 253 | menu texts, as 16-bit characters | multiple of 2 | Trials of Mana |
| `SC_TRIALS_OF_MANA_SCRIPT` | 254 | scripts, with their dialogue in clear |  | Trials of Mana |

## Huffman or Shannon-Fano codes

The codes are computed for each block and sent with it. These are the most compact and the slowest formats.
Exact descriptions: [formats/huffman.md](formats/huffman.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_DORAEMON` | 151 | LHA -lh5- archive with its header |  | Doraemon - Nobita to Yousei no Kuni; Conveni Wars Barcode Battler Senki - Super Senshi Shutsugeki Seyo!; Dragon Slayer - Eiyuu Densetsu 2 |
| `SC_OLIVIAS_MYSTERY` | 189 | LHA -lh5- without a header |  | Olivia's Mystery; Touge Densetsu Saisoku Battle (unused?); GT Racing (unused?) |
| `SC_SHIMA_KOUSAKU` | 208 | LHA with only the size first; symbol codes of 12 bits at most |  | Kachou Shima Kousaku |
| `SC_TIME_COP` | 234 | LHA with a checksum; slices of 0x7FFF |  | Shaq Fu; Super Dany; Time Cop |
| `SC_YATTERMAN` | 239 | LHA with one size first; symbol codes of 13 bits at most |  | New Yatterman - Nan Dai Kan Dai Yajirobee |
| `SC_ROB_NORTHEN_1` | 199 | ProPack, method 1: three codes (literals, distance, length) |  | International Tennis Tour; Putty Moon; Space Ace; Super Troll Islands; Bugs Bunny Hachamecha Daibouken; Jurassic Park; Beauty and The Beast; Genocide 2 (G2); Lemmings 2 - The Tribes; Mr. Nutz; Street Racer; Ski Paradise with Snowboard; Yogi Bear; Wolverine - Adamantium Rage; Mickey Mania - The Timeless Adventures of Mickey Mouse; Batman Forever; Judge Dredd; Frank Thomas Big Hurt Baseball; NFL Quarterback Club '96; Disney's Toy Story; Pinocchio |
| `SC_GOKINJO_BOUKENTAI` | 164 | three methods: Huffman, runs of bytes, runs of words | 65535 | Gokinjo Bouken Tai |
| `SC_BOUNTY_SWORD` | 138 | Huffman only, like the first method of GOKINJO_BOUKENTAI | 65535 | Bounty Sword |
| `SC_ROYAL_CONQUEST` | 201 | LZ and Huffman; the tree precedes the data | 65535 | Royal Conquest |
| `SC_SD_GUNDAM_X` | 206 | LZ and Huffman; tree described level by level | 65535 | Super Gachapon World - SD Gundam X; Gegege no Kitarou - Fukkatsu! Tenma Daiou; Super Bikkuriman |
| `SC_SD_GUNDAM_GX` | 205 | LZ and Shannon-Fano: group number, then rank in the group | 65535 | SD Gundam GX |
| `SC_SLAYERS` | 211 | same as SD_GUNDAM_GX, other distances | 65535 | Mahjong Hisshou Den - Shin Naki no Ryuu; Slayers; Turf Memories; Captain Tsubasa J - The Way to World Youth |

## Formats read backwards

The block is read and written from its end, which allows decompression in place. In this library the address to give is
still the **start** of the block: the end is deduced from the header. `SC_LZ15` is the exception (see below).
Exact descriptions: [formats/backwards.md](formats/backwards.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_SUPER_4WD_THE_BAJA` | 219 | fixed prefixes, everything in the bit stream | 65535 | Super 4WD - The Baja; Fun 'n Games (US) |
| `SC_SOCCER_KID` | 214 | same prefixes as SUPER_4WD_THE_BAJA | 65535 | Soccer Kid; Manchester United Championship Soccer |
| `SC_DOOM_1` | 149 | three methods, number first; the third separates even and odd bytes | 65535 | Doom |
| `SC_DOOM_2` | 150 | methods 2 and 3 of DOOM_1, without the number | 65535 | Doom; Mortal Kombat 2 - Kyuukyoku Shinken; Super Star Wars - Return of the Jedi; Tecmo Super Baseball; Virtual Bart; WWF WrestleMania - The Arcade Game |
| `SC_SUPER_LOOPZ` | 224 | signature and sizes first; runs of literals and copies | 65535 | Super Loopz |
| `SC_NBA_JAM` | 187 | literals and copies alternate; a copy never overlaps its source | 65535 | Side Pocket; NBA Jam; NBA Jam Tournament Edition; NFL Quarterback Club '95; Frank Thomas' Big Hurt Baseball (unused?); NFL Quarterback Club '96 |

## Several methods for tiles

One header (method, size) and up to seven methods: repeated pixels, empty plane parts with colour permutation, LZSS,
and so on. The encoder tries them all. Exact descriptions: [formats/tiles.md](formats/tiles.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_ASSAULT_SUITS_VALKEN` | 132 | 4 methods |  | Assault Suits Valken |
| `SC_BRANDISH` | 139 | 5 methods |  | Ranma 1/2 - Bakuretsu Rantou Hen; Heisei Inu Monogatari Bow - Pop'n Smash!!; Brandish; Power Of The Hired; Shiki Eiyuuden; Brandish 2 - The Planet Buster; Princess Maker - Legend of Another World; Brandish 2 - Expert |
| `SC_GUN_HAZARD` | 165 | 7 methods |  | Front Mission - Gun Hazard |
| `SC_FRONT_MISSION_TILES` | 252 | 6 methods per tile, pixels by rows or by columns | 8192, multiple of 32 | Front Mission |

## RLE and simple formats

Runs, repeated pairs or frequent bytes. Exact descriptions: [formats/simple.md](formats/simple.md).

| Constant | No. | Details | Limit | Games |
|---|---:|---|---|---|
| `SC_ARDY_LIGHTFOOT` | 240 | RLE; one or two streams, with or without their size, depending on Format2 |  | Ardy Lightfoot |
| `SC_BUBSY_2` | 241 | one-byte commands: run, literals, near or far copy |  | Bubsy II |
| `SC_BUGS_BUNNY` | 242 | even bytes, 0xC0, odd bytes, 0xC0 |  | Bugs Bunny - Rabbit Rampage |
| `SC_CLAYMATES` | 243 | literals, and copies of 16 bytes at most (distance 0x7FF) |  | Claymates; Weapon Lord |
| `SC_METAL_MARINES` | 246 | at most seven commands per flag byte |  | Metal Marines; 90 Minutes - European Prime Goal |
| `SC_SEPARATION_ANXIETY` | 248 | two bytes absent from the data announce a repeated pair |  | Spider-Man & Venom - Separation Anxiety |
| `SC_SMART_BALL` | 250 | same as SEPARATION_ANXIETY, count before the pair |  | Smart Ball |
| `SC_SKY_BLAZER` | 249 | two bits per byte: three frequent values, or another one |  | Sky Blazer; Spawn |
| `SC_SPACE_MEGAFORCE` | 251 | rows of 16 bytes, split into even and odd bytes |  | Space Megaforce |

## Good to know

### Formats that do not store their size

The game supplies the size itself. `Format2` is then the decompressed size (0 = `MaxDataSize`) for
`SC_OLIVIAS_MYSTERY`, `SC_SOTSUGYOU_BANGAI_HEN`, `SC_SUPER_BOMBERMAN_5`, `SC_SUPER_JINSEI_GAME`, `SC_SUPER_SOUKOBAN`,
`SC_WIZARDRY_5_2`, `SC_SKY_BLAZER`, `SC_SECRET_OF_MANA_TILES`, `SC_SDD1`,
`SC_MEGA_MAN_X2`, `SC_BREATH_OF_FIRE`, `SC_BREATH_OF_FIRE_2`, `SC_TRIALS_OF_MANA_XOR`, `SC_RLE3` and `SC_RLE4`. `SC_SPC7110` adds the mode of the chip to it. For `SC_LZ21` it is mandatory when
decompressing. For `SC_RLE2`, `MaxDataSize` is what counts.

Some games expect the **compressed** size instead: Super Jinsei Game, Best Shot Pro Golf, Wizardry V and the Super
Soukoban family (sometimes minus 1). It must be corrected in the ROM when data is put back.

`SC_TRIALS_OF_MANA_LZSS` also needs the compressed size, but the library takes it in `Format2` when decompressing.

### Smallest result (`SC_SMALLEST`)

Formats 0 to 20 and 100 to 103 reproduce the output of the original DLL byte for byte. Add `SC_SMALLEST` to `Format2` in
`SolarRecompress` to get the smallest block instead; it is never bigger. All other formats always work that way. Gains on
a sample of real blocks (at most 72 per format):

| Format | Game | DLL choices | `SC_SMALLEST` |
|---|---|---:|---:|
| `SC_LZ1` | Super Mario All-Stars | 95.7 % | 94.3 % |
| `SC_LZ2` | Super Mario World | 94.9 % | 93.4 % |
| `SC_LZ4` | Super Mario RPG | 99.1 % | 95.5 % |
| `SC_LZ5` | Super Metroid | 69.6 % | 67.4 % |
| `SC_LZ5` | Super Mario Kart | 94.1 % | 91.6 % |
| `SC_LZ5` | SimCity | 84.5 % | 82.3 % |
| `SC_LZ7` | Secret of Mana, Trials of Mana | 100.0 % | 98.9 % |
| `SC_LZ8` | Super Mario RPG | 100.0 % | 99.6 % |
| `SC_LZ10` | ActRaiser | 94.5 % | 93.7 % |
| `SC_LZ11` | Harvest Moon | 97.2 % | 96.5 % |
| `SC_LZ12` | Gradius III | 112.7 % | 92.6 % |
| `SC_LZ13` | Chrono Trigger | 97.3 % | 96.9 % |
| `SC_LZ14` | Slam Dunk (three games) | 100.0 % | 98.7 % |
| `SC_LZ21` | Dragon Quest III | 99.5 % | 97.3 % |
| `SC_LZ21` | Dragon Quest VI | 99.7 % | 97.4 % |
| `SC_RLE1` | Super Mario World | 96.5 % | 96.5 % |
| `SC_RLE2` | Super Mario World | 95.7 % | 94.5 % |

100 % is the size of the block in the game. The routines of these games read samples of the resulting blocks correctly.
For `SC_LZ3`, `SC_LZ9`, `SC_LZ15`, `SC_LZ17`, `SC_LZ19` and `SC_LZ20` no ROM was available: only the
library read them back. `SC_LZ6`, `SC_LZ16`, `SC_LZ18`, `SC_RLE3` and `SC_RLE4` give the same result with or without it.

### Other details

- `SC_ARDY_LIGHTFOOT`: each stream is preceded by its 32-bit compressed size. `Format2` = 0 reads a single stream; 1
  reads two consecutive streams, even bytes then odd bytes; any other value is the decompressed size of two streams
  without headers (0x1000 for the maps of table `$8A:8000`). The tiles of tables `$8E:8000`, `$92:8000` and `$98:8000`
  need `Format2` = 1, the tilemaps of table `$97:A0DA` `Format2` = 0.
- `SC_BUBSY_2`: the game knows the decompressed size; give it in `Format2`. With `Format2` = 0 the block must end with
  0x80, which the game's data does not do.
- `SC_LZ16`: `Format2` is the height of the picture, in rows of 16 tiles.
- `SC_LZ15` is read backwards: the address to give is the **end** of the block.
- `SC_LZ4`: in Live A Live and Super Mario RPG a 0x01 byte precedes the block; start at the next byte.
- `SC_LZ8`: in Super Mario RPG, sfc-comp puts 6 bytes before what the DLL reads (32-bit decompressed size, then upper half
  of the compressed size); give the address of the block + 6.
- `SC_LZ7`: the size is in bytes 2-3 of the header, high byte first. The Secret of Mana routine confirms it; sfc-comp puts
  it in bytes 1-2.
- `SC_TRIALS_OF_MANA_TEXT` and `SC_TRIALS_OF_MANA_SCRIPT` read their trees and words from the ROM, which must stay open,
  even for `SolarRecompress`. See [Texts of Trials of Mana](formats/games.md#texts-of-trials-of-mana).
- `SC_TACTICS_OGRE_3`, `SC_FF6_TEXT`, `SC_FF6_JAPAN_TEXT`, `SC_CHRONO_TRIGGER_TEXT`, `SC_SUPER_MARIO_RPG_TEXT`, `SC_SHADOWRUN_TEXT`,
  `SC_ZELDA_TEXT`, `SC_DRAGON_QUEST_TEXT`, `SC_BREATH_OF_FIRE_TEXT`, `SC_BREATH_OF_FIRE_2_TEXT` and `SC_DRAGON_QUEST_5_TEXT` also need
  an open ROM to compress.
- Formats 256 and up do not fit in `RATF_FORMAT`, which has 8 bits: give the size of the data to the RAT functions instead of using
  `RATF_COMPRESSED`. Number 255 is not used.
- `SC_TACTICS_OGRE_1`: command `00` continues reading at the start of the next bank. The decoder follows it; the encoder
  never writes it, so a recompressed block must fit in one bank.
- `SC_LZ17`: Hourai Gakuen no Bouken! seems to end its blocks with `00 00 00` rather than `00 F0 00`.
- `SC_DOKAPON`: according to sfc-comp, the decompressor of Kessen! Dokapon Oukoku 4 seems to have a defect, fixed in
  Dokapon 3-2-1.
- `SC_KNIGHTS_OF_THE_ROUND`: for Magic Sword, the first 16-bit word must be changed from relative to absolute.
- `SC_LZ21`: the size must be exact. In Dragon Quest III and VI it is not written anywhere near the block; see their documents.
- `SC_LENNUS_2`: the game's decompressor may write a few bytes too many.

## Reliability

- The 25 base formats are compared byte for byte with the results of the DLL.
- For formats 128 to 239, data produced by sfc-comp is read back by our decoders. The only known exception is
  `SC_PAC_IN_TIME`, where sfc-comp omits a bit before the end mark of method 0xA55A; about one such block in sixteen is
  then rejected.
- Formats 240 to 251 were written from the reading of ProtonNoir's tools, then checked with a second, independent decoder.
- The table below lists the formats tried on real ROMs. For each block counted, the game's own decompression routine, run
  by a small 65816 emulator, and the library give the same bytes. The blocks recompressed by the library were also read
  back correctly by the same routine, except as noted.
- The other formats were not tried on real ROMs. Game lists and addresses come from the projects quoted and were not
  checked, apart from the games in the table.

| Game | Format | Blocks checked |
|---|---|---:|
| ActRaiser (Europe) | `SC_LZ10` | 177 |
| Adventures of Batman & Robin, The (USA) | `SC_KONAMI_2` | 1116 |
| Adventures of Batman & Robin, The (USA) | `SC_KONAMI_2_R` | 545 |
| Ardy Lightfoot (Europe) | `SC_ARDY_HUFFMAN` | 25 |
| Ardy Lightfoot (Europe) | `SC_ARDY_ZERO` | 15 |
| Ardy Lightfoot (Europe) | `SC_ARDY_LIGHTFOOT` | 159 |
| Batman Returns (USA) | `SC_KONAMI_2` | 244 |
| Batman Returns (USA) | `SC_KONAMI_2_R` | 225 |
| Breath of Fire (USA) | `SC_BREATH_OF_FIRE` | 243 |
| Breath of Fire II (Europe) | `SC_BREATH_OF_FIRE_2` | 500 |
| Bubsy II (Europe) | `SC_BUBSY_2` | 13 |
| Chrono Trigger (USA) | `SC_LZ13` | 1458 |
| Dragon Quest I & II (Japan) | `SC_DQ12` | 465 |
| Dragon Quest III - Soshite Densetsu e... (Japan) | `SC_LZ21` | 1651 |
| Dragon Quest III - Soshite Densetsu e... (Japan) | `SC_DRAGON_QUEST_TEXT` | 506 |
| Dragon Quest V - Tenkuu no Hanayome (Japan) | `SC_DRAGON_QUEST_5` | 338 |
| Dragon Quest V - Tenkuu no Hanayome (Japan) | `SC_DQ5_2` | 2 |
| Dragon Quest V - Tenkuu no Hanayome (Japan) | `SC_DRAGON_QUEST_5_TEXT` | 228 |
| Dragon Quest V - Tenkuu no Hanayome (Japan) | `SC_DRAGON_QUEST_5_MAP` | 346 |
| Dragon Quest VI - Maboroshi no Daichi (Japan) | `SC_LZ21` | 1959 |
| Dragon Quest VI - Maboroshi no Daichi (Japan) | `SC_DRAGON_QUEST_TEXT` | 870 |
| Dragon Slayer - Eiyuu Densetsu (Japan) | `SC_DRAGON_SLAYER` | 284 |
| Dragon Slayer - Eiyuu Densetsu II (Japan) | `SC_DORAEMON` | 249 |
| Final Fantasy III (USA) | `SC_FF6` | 654 |
| Final Fantasy VI (Japan) | `SC_FF6` | 653 |
| From TV Animation Slam Dunk - SD Heat Up!! (Japan) | `SC_LZ14` | 117 |
| From TV Animation Slam Dunk - Shuueisha Limited (Japan) | `SC_LZ14` | 243 |
| From TV Animation Slam Dunk 2 - IH Yosen Kanzen Ban!! (Japan) | `SC_LZ14` | 1448 |
| Front Mission (Japan) | `SC_FRONT_MISSION_2` | 1600 |
| Front Mission (Japan) | `SC_FRONT_MISSION_TILES` | 102 |
| Front Mission Series - Gun Hazard (Japan) | `SC_GUN_HAZARD` | 1112 |
| Ganbare Goemon 3 - Shishi Juurokubee no Karakuri Manjigatame (Japan) | `SC_KONAMI_2` | 1092 |
| Ganbare Goemon 3 - Shishi Juurokubee no Karakuri Manjigatame (Japan) | `SC_KONAMI_2_R` | 222 |
| Gradius III (USA) | `SC_LZ12` | 233 |
| Harvest Moon (Europe) | `SC_LZ11` | 144 |
| Legend of Zelda, The - A Link to the Past (USA) | `SC_LZ1` | 209 |
| Legend of Zelda, The - A Link to the Past (USA) | `SC_LZ2` | 248 |
| Legend of Zelda, The - A Link to the Past (USA) | `SC_ZELDA_TEXT` | 397 |
| Lost Vikings 2 (USA) | `SC_PITFALL` | 303 |
| Lost Vikings, The (Europe) | `SC_PITFALL` | 343 |
| NBA Jam - Tournament Edition (Europe) | `SC_NBA_JAM` | 21 |
| Pac-In-Time (Europe) | `SC_PAC_IN_TIME` | 249 |
| Riverse Kids | `SC_RIVERSE_KIDS` | 19 |
| Rockman X (Japan) | `SC_RLE3` | 169 |
| Rockman X2 (Japan) | `SC_MEGA_MAN_X2` | 165 |
| Secret of Mana (France) | `SC_LZ7` | 1 |
| Secret of Mana (France) | `SC_SECRET_OF_MANA_TILES` | 35 |
| Secret of Mana (France) | `SC_SECRET_OF_MANA_MAP` | 33 |
| Secret of Mana (France) | `SC_SECRET_OF_MANA_PIECE` | 821 |
| Shadowrun (Europe) | `SC_SHADOWRUN_TEXT` | 1606 |
| Shadowrun (Europe) | `SC_SHADOWRUN` | 237 |
| SimCity (France) | `SC_LZ5` | 81 |
| Skyblazer (Europe) | `SC_SKY_BLAZER` | 16 |
| Star Ocean (Japan) | `SC_TALES_OF_PHANTASIA` | 1498 |
| Super Mario All-Stars and Super Mario World (Europe) | `SC_LZ1` | 52 |
| Super Mario Kart (USA) | `SC_LZ5` | 83 |
| Super Mario RPG - Legend of the Seven Stars (USA) | `SC_LZ4` | 943 |
| Super Mario RPG - Legend of the Seven Stars (USA) | `SC_LZ8` | 6 |
| Super Mario World (Europe) | `SC_LZ2` | 52 |
| Super Mario World (Europe) | `SC_RLE1` | 17 |
| Super Mario World (Europe) | `SC_RLE2` | 2 |
| Super Metroid (Japan, USA) (En,Ja) | `SC_LZ5` | 377 |
| Tactics Ogre - Let Us Cling Together (Japan) | `SC_TACTICS_OGRE_3` | 15127 |
| Tactics Ogre - Let Us Cling Together (Japan) | `SC_TACTICS_OGRE_1` | 133 |
| Tactics Ogre - Let Us Cling Together (Japan) | `SC_TACTICS_OGRE_2` | 1 |
| Tales of Phantasia (Japan) | `SC_TALES_TILEMAP` | 120 |
| Tales of Phantasia (Japan) | `SC_TALES_OF_PHANTASIA` | 1144 |
| Tiny Toon Adventures - Buster Busts Loose! (USA) | `SC_KONAMI_2` | 326 |
| Tiny Toon Adventures - Buster Busts Loose! (USA) | `SC_KONAMI_2_R` | 165 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_LZ7` | 42 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_SECRET_OF_MANA_TILES` | 7 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_SPRITES` | 345 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_LZSS` | 45 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_PIECE` | 2271 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_BLOCKS` | 110 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_TEXT` | 1832 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_SCRIPT` | 2427 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_XOR` | 10 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_FRAME` | 5946 |
| Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana) | `SC_TRIALS_OF_MANA_CHAIN` | 242 |

Checked another way, because no routine of the game gives a whole result to compare with:

- `SC_SDD1`, `SC_SPC7110`: 31457 pieces of Star Ocean and 4485 blocks of Tengai Makyou Zero, decoded like a second decoder, the one of the
  [ares](https://github.com/ares-emulator/ares) emulator.
- `SC_SNES_BRR`: 398 samples from the 28 games decoded like a second, independent decoder. After recompression, 380 came
  back without loss; the ten looked at among the other 18 start with a filter, which compression never does.
- `SC_FF6_TEXT`, `SC_CHRONO_TRIGGER_TEXT`, `SC_SUPER_MARIO_RPG_TEXT`: 3077, 1241 and 2679 texts. Almost all of them end where the
  next one starts, and all are read back after recompression.
- `SC_FF6_JAPAN_TEXT`: 3077 texts, compared with a second decoder; 3064 end exactly where the next one starts, and all are read back after recompression.
- `SC_BREATH_OF_FIRE_TEXT`, `SC_BREATH_OF_FIRE_2_TEXT`: 440 and 3624 texts, checked the same way. 437 and 3533 of them end exactly where the
  next one starts.

Notes:

- An agreement with the routine of the game proves that the format is right, not that an address is: `SC_LZ10` can read almost
  any data. The addresses of ActRaiser were therefore taken from its loading scripts.

- `SC_LZ5`: one block of Super Mario Kart copies memory the game has not written yet; six of its bytes cannot be compared.
- `SC_RIVERSE_KIDS`: compared with a second decoder written from the source of the game, not with its routine; fifteen of its files were
  also compared with the uncompressed originals.
- `SC_ZELDA_TEXT`: five commands that the game runs while it unpacks were neutralised for the comparison.
- `SC_DRAGON_QUEST_5_MAP`: the routine of the game draws the map instead of unpacking it. The commands given by the library were drawn, and the
  346 pictures compared with those of the game.
- `SC_TRIALS_OF_MANA_FRAME`: the pieces were compared with those the game displays. One frame, `0x164249`, continues the previous one and shows its tiles: it
  could not be compared.
- `SC_TRIALS_OF_MANA_XOR`: the routine of the game goes through a patch of this compilation, at `$C0:0450` and `$C4:0000`, which was left out
  of the comparison.
- Konami games: about twenty blocks were decoded identically but not tried after recompression.
- Tales of Phantasia: five more blocks of `SC_TALES_OF_PHANTASIA`, stored raw (type 0x80) across a bank limit, are listed in the game's document; the
  game reads them another way.

## Game index

Titles and addresses (in the console's memory) come from sfc-comp's
[GameList.md](https://github.com/sfc-comp/sfc-comp/blob/main/doc/GameList.md), completed with ProtonNoir, the original DLL's
documentation and our own findings. Constants are given without their `SC_` prefix.

| Game | Japanese title | Formats | Decompressor address |
|---|---|---|---|
| 46 Okunen Monogatari - Harukanaru Eden he | 46億年物語 はるかなるエデンへ | CB_CHARA_WARS | `$08:818F` |
| 90 Minutes - European Prime Goal |  | METAL_MARINES |  |
| Ace o Nerae! | エースをねらえ! | HANJUKU_HERO | `$C0:D415` |
| Action Pachio | アクションパチ夫 | ACTION_PACHIO | `$80:B4D5` |
| ActRaiser | アクトレイザー | LZ10 | `$04:82F6` |
| ActRaiser 2 - Chinmoku heno Seisen | アクトレイザー2 〜沈黙への聖戦〜 | LZ10 | `$80:C252` |
| The Addams Family | アダムス・ファミリー | ADDAMS_FAMILY | `$00:DC1D` |
| The Adventures of Batman & Robin |  | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:9026`; KONAMI_2_R: `$80:9026` |
| The Adventures of Tintin: Prisoners of the Sun |  | SPIROU | `$82:A494` |
| Air Management 2 - Koukuu Ou wo Mezase | エアーマネジメントII 航空王をめざせ | KOEI | `$00:A970` |
| Akumajo Dracula | 悪魔城ドラキュラ | LZ12 | `$02:865B` |
| Akumajou Dracula XX | 悪魔城ドラキュラXX | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:9F2D`, `$80:9F44`; KONAMI_2_R: `$80:9F2D`, `$80:9F44` |
| Alcahest | アルカエスト | LZ19 | `$80:87CA` |
| Alfred Chicken |  | ADDAMS_FAMILY | `$82:CE5B`, `$9C:B15E` |
| Alice no Paint Adventure | アリスのペイントアドベンチャー | KOEI | `$C0:24B2` |
| The Amazing Spider-Man - Lethal Foes | スパイダーマン リーサルフォーズ | DQ5_2 | `$C0:82AB` |
| Angelique | アンジェリーク | KOEI | `$C0:A21E` |
| Angelique - Premium Box | アンジェリーク プレミアムBOX | KOEI | `$C0:A200` |
| Angelique Voice Fantasy | アンジェリーク ヴォイス・ファンタジー | KOEI | `$C0:A21E` |
| Animal Buranden - Brutal | アニマル武乱伝 -ブルータル- | ROB_NORTHEN_2 | `$3D:A5A4` |
| Animaniacs | アニマニアクス | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:AB18`, `$80:AB31`; KONAMI_2_R: `$80:AB18`, `$80:AB31` |
| Aoki Densetsu Shoot! | 蒼き伝説シュート! | FLINTSTONES | `$80:8BCE` |
| Appleseed - Prometheus no Shintaku | アップルシード プロメテウスの神託 | SUPER_SOUKOBAN | `$01:CC4C` |
| Araiguma Rascal | あらいぐまラスカル | ASAMESHIMAE_NYANKO, ASAMESHIMAE_NYANKO_4BPP | ASAMESHIMAE_NYANKO: `$C0:D006`; ASAMESHIMAE_NYANKO_4BPP: `$C0:D006` |
| Ardy Lightfoot |  | ARDY_HUFFMAN, ARDY_ZERO, ARDY_LIGHTFOOT | ARDY_HUFFMAN: `$80:F430`; ARDY_ZERO: `$80:FA6D`, `$80:FAC0` |
| Asameshimae Nyanko | あさめしまえにゃんこ | ASAMESHIMAE_NYANKO, ASAMESHIMAE_NYANKO_4BPP | ASAMESHIMAE_NYANKO: `$00:86F8`; ASAMESHIMAE_NYANKO_4BPP: `$00:86F8` |
| Assault Suits Valken | 重装機兵ヴァルケン | ASSAULT_SUITS_VALKEN | `$86:82EB` |
| Asuka Kenzan |  | ASUKA_KENZAN_1, ASUKA_KENZAN_2 |  |
| Axelay | アクスレイ | LZ12 | `$00:868A` |
| Bahamut Lagoon | バハムートラグーン | BAHAMUT_LAGOON | `$C1:11B2`, `$D5:8C4F`, `$DA:2BFA` |
| Bakumatsu Korinden Oni | 幕末降臨伝ONI | SOUL_AND_SWORD | `$C0:F8BF` |
| Bakutou Dodgers - Bumps-Shima wa Oosawagi | 爆投ドッチャーズ バンプス島は大さわぎ | FINAL_STRETCH | `$82:8F26` |
| Batman Forever | バットマン フォーエヴァー | ROB_NORTHEN_1 | `$A9:B421` |
| Batman Returns | バットマン リターンズ | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A439`; KONAMI_2_R: `$80:A439` |
| Battle Cross | バトルクロス | BATTLE_CROSS | `$80:9DB9` |
| BattleTech | バトルテック | BATTLETECH | `$85:AA7E` |
| Beauty and The Beast | 美女と野獣 | ROB_NORTHEN_1 | `$81:8F45` |
| Best Shot Pro Golf | ベストショットプロゴルフ | SUPER_JINSEI_GAME | `$C0:DC0A` |
| Bike Daisuki - Hashiri ya Tamashii | バイク大好き!走り屋魂 | FINAL_STRETCH | `$81:98D6` |
| Bishoujo Senshi Sailor Moon | 美少女戦士セーラームーン | LZ17 | `$80:AA77` |
| Bishoujo Senshi Sailor Moon - Another Story | 美少女戦士セーラームーン ANOTHER STORY | LZ17 | `$80:9BD5` |
| Bishoujo Senshi Sailor Moon R | 美少女戦士セーラームーンR | LZ17, LZ18 | LZ17: `$C0:D40D` |
| Bishoujo Senshi Sailor Moon S - Jousai Rantou! Shuyaku Shudatsusen | 美少女戦士セーラームーンS〜場外乱闘!? 主役争奪戦〜 | LZ17 | `$C0:919F` |
| Bishoujo Senshi Sailor Moon S - Kondo ha Puzzle de Oshioki yo | 美少女戦士セーラームーンS こんどはパズルでおしおきよ! | LZ17 | `$C0:917F` |
| Bokujou Monogatari | 牧場物語 | LZ11 | `$83:81F8` |
| Bounty Sword | バウンティ・ソード | BOUNTY_SWORD | `$C1:1495` |
| Brandish | ブランディッシュ | BRANDISH | `$80:9A99`, `$80:9AC5`, `$80:9AE6` |
| Brandish 2 - Expert | ブランディッシュ2 エキスパート | BRANDISH | `$80:A7C2`, `$80:A7EE`, `$80:A80F` |
| Brandish 2 - The Planet Buster | ブランディッシュ2 THE PLANET BUSTER | BRANDISH | `$80:A79B`, `$80:A7C7`, `$80:A7E8` |
| Breath of Fire |  | BREATH_OF_FIRE, BREATH_OF_FIRE_TEXT | BREATH_OF_FIRE: `$80:9075`; BREATH_OF_FIRE_TEXT: `$80:B976` |
| Breath of Fire II |  | BREATH_OF_FIRE_2, BREATH_OF_FIRE_2_TEXT | BREATH_OF_FIRE_2: `$C0:4D2F`; BREATH_OF_FIRE_2_TEXT: `$C0:765A` |
| Bubsy II |  | BUBSY_2 |  |
| Bugs Bunny - Rabbit Rampage |  | BUGS_BUNNY |  |
| Bugs Bunny Hachamecha Daibouken | ルーニー・テューンズ バックス・バニー はちゃめちゃ大冒険 | ROB_NORTHEN_1 | `$84:FBAF` |
| Cannon Fodder |  | CANNON_FODDER | `$81:90CD` |
| Captain Tsubasa J - The Way to World Youth | キャプテン翼J THE WAY TO WORLD YOUTH | SLAYERS | `$80:9143` |
| Card Master - Rimusaria no Fuuin | カードマスター リムサリアの封印 | LZ19 | `$00:8766` |
| Casper | キャスパー | WILD_GUNS | `$C1:05CF` |
| CB Chara Wars - Ushinawareta Gag | CBキャラウォーズ 失われたギャ〜グ | CB_CHARA_WARS | `$00:F7B4` |
| Chaos Seed - Fuusui Kairouki | カオスシード〜風水回廊記〜 | LZ9 | `$C0:8618` |
| Chibi Maruko Chan - Mezase! Minami no Island!! | ちびまる子ちゃん めざせ!南のアイランド!! | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:E463`, `$80:E47A`; KONAMI_2_R: `$80:E463`, `$80:E47A` |
| Choplifter 3 - Rescue Survive | チョップリフターIII RESCUE SURVIVE | SHADOWRUN | `$80:961C` |
| Chouaniki - Bakuretsu Rantou Hen | 超兄貴 爆烈乱闘篇 | LZ11 | `$80:D7C1` |
| Chrono Trigger | クロノ・トリガー | LZ13, CHRONO_TRIGGER_TEXT | LZ13: `$C3:0598` |
| Claymates |  | CLAYMATES |  |
| Clock Tower | クロックタワー | KOEI | `$81:81E2` |
| Contra Spirits | 魂斗羅スピリッツ | LZ12 | `$00:94BA` |
| Conveni Wars Barcode Battler Senki - Super Senshi Shutsugeki Seyo! | バーコードバトラー 戦記 スーパー戦士 出撃せよ！ | DORAEMON | `$C0:8D33` |
| Cool Spot | クールスポット | ROB_NORTHEN_2 | `$00:F7FF` |
| Cool World | - | JURASSIC_PARK | `$00:8071` |
| Cyber Knight II - Chikyuu Teikoku no Yabou | サイバーナイトII 地球帝国の野望 | SUPER_SOUKOBAN | `$00:82E8` |
| Cyborg 009 | サイボーグ009 | IHATOVO_MONOGATARI | `$99:F3D5`, `$99:F4E8` |
| Dai 3 Ji Super Robot Taisen | 第3次スーパーロボット大戦 | SUPER_ROBOT_WARS | `$00:87B2` |
| Dai 4 Ji Super Robot Taisen | 第4次スーパーロボット大戦 | SUPER_ROBOT_WARS | `$80:F93E`(v1.0) |
| Dai Koukai Jidai 2 | 大航海時代II | KOEI | `$C0:A24C` |
| Deae Tonosama Appare Ichiban | であえ殿様 あっぱれ一番 | LEMMINGS | `$8C:F507` |
| Dear Boys | DEAR BOYS | SUPER_SOUKOBAN | `$81:E4F3` |
| Dekitate High School | できたてハイスクール | DEKITATE_HIGH_SCHOOL_1, DEKITATE_HIGH_SCHOOL_2 | DEKITATE_HIGH_SCHOOL_1: `$00:CB14`, `$00:CB28`, `$00:CBE3`; DEKITATE_HIGH_SCHOOL_2: `$35:967C` |
| Der Langrisser | デア ラングリッサー | DER_LANGRISSER | `$00:BC96`(v1.0) |
| Derby Stallion '98 | ダービースタリオン98 | DERBY_STALLION_2 | `$92:C2B0` |
| Derby Stallion 96 | ダービースタリオン96 | DERBY_STALLION_2 | `$92:C043` |
| Derby Stallion II | ダービースタリオンII | DERBY_STALLION_2 | `$93:E97E` |
| Derby Stallion III | ダービースタリオンIII | DERBY_STALLION_2 | `$93:FB73` |
| Desert Strike - Return to the Gulf | デザートストライク 湾岸作戦 | DQ5_2 | `$02:B501`, `$02:B653` |
| Destructive | スーパースコープ デストラクティブ | LZ14 | `$80:8AE3` |
| Disney's Toy Story | トイ・ストーリー | ROB_NORTHEN_2, ROB_NORTHEN_1 | ROB_NORTHEN_2: `$93:87A7`; ROB_NORTHEN_1: `$93:8569` |
| Dokapon 3・2・1 - Arashi o Yobu Yuujou | ドカポン3・2・1 〜嵐を呼ぶ友情〜 | DOKAPON | `$80:C842` |
| Dokuritsu Sensou - Liberty Or Death | 独立戦争 Liberty or Death | KOEI | `$C0:A236` |
| Donald Duck - Mahou no Boushi | ドナルドダックの魔法のぼうし | KOEI | `$C0:1F29` |
| Donald no Maui Mallard | ドナルドダックのマウイマラード | ROB_NORTHEN_2 | `$04:FABA` |
| Donkey Kong Country | スーパードンキーコング | SUPER_DONKEY_KONG | `$B8:992E` |
| Donkey Kong Country 2 - Diddy's Kong Quest | スーパードンキーコング2 ディクシー&ディディー | RAREWARE | `$BB:8DB3`(v1.0) |
| Donkey Kong Country 3 - Dixie Kong's Double Trouble | スーパードンキーコング3 謎のクレミス島 | RAREWARE | `$BB:8649`(v1.0) |
| Doom | DOOM | DOOM_1, DOOM_2 | DOOM_1: `$3F:D788`; DOOM_2: `$3F:D8EE` |
| Doraemon - Nobita to Yousei no Kuni | ドラえもん のび太と妖精の国 | DORAEMON | `$C0:8B74` |
| Doraemon 2 - Nobita no Toys Land Daibouken | ドラえもん2 のび太のトイズランド大冒険 | KOEI | `$C0:164F` |
| Doraemon 4 - Nobita to Tsuki no Oukoku | ドラえもん4 のび太と月の王国 | DQ5_2 | `$80:8328` |
| Dragon Ball Z - Hyper Dimension | ドラゴンボールZ HYPER DIMENSION | LZ14 | `$00:D7C8` |
| Dragon Ball Z - Super Butoden | ドラゴンボールZ 超武闘伝 | LZ14 | `$80:F1CE` |
| Dragon Ball Z - Super Butouden 2 | ドラゴンボールZ 超武闘伝2 | LZ14 | `$80:A5DB`(v1.0) |
| Dragon Ball Z - Super Butouden 3 | ドラゴンボールZ 超武闘伝3 | LZ14 | `$80:A5C6` |
| Dragon Ball Z - Super Gokuu Den - Kakusei Hen | ドラゴンボールZ 超悟空伝 -覚醒編- | LZ14 | `$81:DF4F` |
| Dragon Ball Z - Super Gokuu Den - Totsugeki Hen | ドラゴンボールZ 超悟空伝 -突激編- | LZ14 | `$80:9CFA` |
| Dragon Ball Z - Super Saiya Densetsu | ドラゴンボールZ 超サイヤ伝説 | LZ14 | `$00:C555`(v1.0) |
| Dragon Knight 4 | ドラゴンナイト4 | DRAGON_KNIGHT_4, DRAGON_KNIGHT_4_4BPP | DRAGON_KNIGHT_4: `$80:CE0E`; DRAGON_KNIGHT_4_4BPP: `$80:CEDD` |
| Dragon Quest 1 & 2 | ドラゴンクエストI・II | DQ12 | `$01:FD44` |
| Dragon Quest III - Soshite Densetsu he... | ドラゴンクエストIII そして伝説へ… | LZ21, DRAGON_QUEST_TEXT | LZ21: `$C0:4923`; DRAGON_QUEST_TEXT: `$C1:B024` |
| Dragon Quest V - Tenkuu no Hanayome | ドラゴンクエストV 天空の花嫁 | DRAGON_QUEST_5_TEXT, DRAGON_QUEST_5_MAP, DRAGON_QUEST_5, DQ5_2 | DRAGON_QUEST_5_TEXT: `$24:9E02`, `$24:9E47`; DRAGON_QUEST_5_MAP: `$01:97D0`; DRAGON_QUEST_5: `$01:C51B`, `$1F:D33C`; DQ5_2: `$11:CA17` |
| Dragon Quest VI - Maboroshi no Daichi | ドラゴンクエストVI 幻の大地 | LZ21, DRAGON_QUEST_TEXT | LZ21: `$C0:8715`; DRAGON_QUEST_TEXT: `$C0:2BD4` |
| Dragon Slayer - Eiyuu Densetsu |  | DRAGON_SLAYER | `$80:F1B5` |
| Dragon Slayer - Eiyuu Densetsu 2 | ドラゴンスレイヤー英雄伝説II | DORAEMON | `$C0:09F2` |
| Dragon's Earth | ドラゴンズ・アース | KOEI | `$00:F106` |
| Dragon's Magic | ドラゴンズマジック | ROB_NORTHEN_2 | `$00:FE50` |
| Drift King Shutokou Battle '94 | 首都高バトル'94 ドリフトキング 土屋圭市&坂東正明 | FINAL_STRETCH | `$82:A50D` |
| Drift King Shutokou Battle 2 - Tsuchiya Keiichi & Bandou Masaaki | 首都高バトル2 ドリフトキング 土屋圭市&坂東正明 | FINAL_STRETCH | `$82:A50D` |
| Earthworm Jim | アースワーム・ジム | ROB_NORTHEN_2 | `$C0:B1D4` |
| EMIT Vol. 1 - Toki no Maigo | エミット Vol.1 時の迷子 | KOEI | `$C0:CC0D` |
| EMIT Vol. 2 - Inochigake no Tabi | エミット Vol.2 命がけの旅 | KOEI | `$C0:CC0D` |
| EMIT Vol. 3 - Watashi ni Sayonara wo | エミット Vol.3 私にさよならを | KOEI | `$C0:CC0D` |
| Energy Breaker | エナジーブレイカー | LZ9 | `$80:E3F8` |
| Estpolis Denki | エストポリス伝記 | LZ9 | `$00:A50D` |
| Estpolis Denki II | エストポリス伝記II | LZ9 | `$80:8E9D` |
| Europe Sensen | ヨーロッパ戦線 | KOEI | `$C0:9A96` |
| Famicom Tantei Club Part II: Ushiro ni Tatsu Shoujo | ファミコン探偵倶楽部PartII うしろに立つ少女 | LZ14 | `$80:8A1E`, `$80:8ABB`(v1.1) |
| Final Fantasy USA - Mystic Quest | ファイナルファンタジーUSA ミスティッククエスト | FFUSA | `$0B:8669` |
| Final Fantasy V | ファイナルファンタジーV | FF5 | `$C3:0053` |
| Final Fantasy VI | ファイナルファンタジーVI | FF6_TEXT, FF6_JAPAN_TEXT, FF6 | FF6: `$C0:046C` |
| Final Stretch | ファイナル・ストレッチ | FINAL_STRETCH | `$81:8C19` |
| Fire Emblem - Monshou no Nazo | ファイアーエムブレム 紋章の謎 | LZ5 | `$80:8F18`(v1.0) |
| Fire Emblem - Seisen no Keifu | ファイアーエムブレム 聖戦の系譜 | FE4 | `$80:AA02`, `$80:A9F2` |
| Fire Emblem - Thracia 776 (ROM Version) | ファイアーエムブレム トラキア776 | FE4 | `$80:B574`, `$80:B564` |
| Fire Pro Joshi - All Star Dream Slam | ファイプロ女子オールスタードリームスラム | KOEI | `$82:81DE` |
| The Firemen | ザ・ファイヤーメン | KOEI | `$80:8C97` |
| The Flintstones - The Treasure of Sierra Madrock | フリントストーン トレジャー オブ シェラマッドロック | FLINTSTONES | `$84:D25B` |
| Fortune Quest - Dice wo Korogase | フォーチュン・クエスト ダイスをころがせ | KIKI_KAIKAI | `$C7:C21A` |
| Frank Thomas Big Hurt Baseball | フランク・トーマス ビッグ・ハート ベースボール | ROB_NORTHEN_1 | `$82:81FB` |
| Frank Thomas' Big Hurt Baseball | フランク・トーマス ビッグ・ハート ベースボール | ROB_NORTHEN_2, NBA_JAM | ROB_NORTHEN_2: `$82:8015`; NBA_JAM: `$80:EE23` |
| From TV Animation Slam Dunk - SD Heat Up!! | From TV animation SLAM DUNK SDヒートアップ!! | LZ14 | `$80:C09F` |
| From TV Animation Slam Dunk - Shikyou Gekitotsu!! | From TV animation SLAM DUNK 四強激突!! | LZ14 | `$80:8B8F` |
| From TV Animation Slam Dunk - Shuueisha Limited |  | LZ14 | `$80:8B8F` |
| From TV Animation Slam Dunk 2 - IH Yosen Kanzenban!! | From TV animation SLAM DUNK 2 IH予選完全版!! | LZ14 | `$C0:0A96` |
| Front Mission | FRONT MISSION | FRONT_MISSION_2, FRONT_MISSION_TILES | FRONT_MISSION_2: `$C0:8E0C` |
| Front Mission - Gun Hazard | フロントミッションシリーズ ガンハザード | GUN_HAZARD | `$E9:6FA2` |
| Fun 'n Games (US) |  | SUPER_4WD_THE_BAJA | `$80:CD02` |
| Furuta Atsuya no Simulation Pro Yakyuu 2 | 古田敦也のシミュレーションプロ野球2 | IHATOVO_MONOGATARI | `$00:9C99` |
| Gaia Gensouki | ガイア幻想紀 | LZ10 | `$82:8621` |
| Gakkou de Atta Kowai Hanashi | 学校であった怖い話 | RAYEARTH, SOUL_AND_SWORD | RAYEARTH: `$C0:1587`; SOUL_AND_SWORD: `$C0:1434` |
| Galaxy Wars | ギャラクシーウォーズ | ACTION_PACHIO | `$00:8AFD` |
| Gambler Jiko Chuushinha - Mahjong Kouisen | ぎゅわんぶらあ自己中心派 麻雀皇位戦 | LZ11 | `$03:8000` |
| Gambler Jiko Chuushinha 2: Dorapon Quest | ぎゅわんぶらあ自己中心派2 ドラポンクエスト | LZ11 | `$00:C39D` |
| Game no Tetsujin - The Shanghai | ゲームの鉄人 THE上海 | HEBEREKES_POPOON | `$83:A401` |
| The Game of Life - Super Jinsei Game | スーパー人生ゲーム | SUPER_JINSEI_GAME | `$81:956D`(v1.0) |
| The Game of Life - Super Jinsei Game 2 | スーパー人生ゲーム2 | SUPER_JINSEI_GAME | `$82:AA93` |
| The Game of Life - Super Jinsei Game 3 | SUPER人生ゲーム3 | SUPER_JINSEI_GAME | `$82:AEBB` |
| Ganbare Goemon - Yuki Hime Kyuushutsu Emaki | がんばれゴエモン〜ゆき姫救出絵巻〜 | KONAMI_2 | `$00:9F11`(v1.0) |
| Ganbare Goemon 2 - Kiteretsu Shougun Magginesu | がんばれゴエモン2 奇天烈将軍マッギネス | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:BA86`; KONAMI_2_R: `$80:BA86` |
| Ganbare Goemon 3 - Shishi Juuroku Hyoue no Karakuri Manjigatame | がんばれゴエモン3 獅子重禄兵衛のからくり卍固め | KONAMI_2, KONAMI_2_R | KONAMI_2: `$84:BDDF`, `$84:BDF8`; KONAMI_2_R: `$84:BDDF`, `$84:BDF8` |
| Ganbare Goemon 4 - Kirakira Douchuu - Boku ga Dancer ni Natta Riyuu | がんばれゴエモン きらきら道中〜僕がダンサーになった理由〜 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:D110`, `$80:D127`; KONAMI_2_R: `$80:D110`, `$80:D127` |
| Gegege no Kitarou - Fukkatsu! Tenma Daiou | ゲゲゲの鬼太郎 復活! 天魔大王 | SD_GUNDAM_X | `$82:A08B` |
| Gekisou Sentai Car Rangers | スーファミターボ専用 激走戦隊カーレンジャー 全開! レーサー戦士 | WILD_GUNS | `$20:8B9A` |
| Genocide 2 (G2) | G2 ジェノサイド | ROB_NORTHEN_1 | `$BD:9A75` |
| Ghost Chaser Densei | ゴーストチェイサー電精 | SUPER_ROBOT_WARS | `$81:8CA8` |
| Ghost Sweeper Mikami - Joreishi ha Nice Body | GS美神 除霊師はナイスバディ | KIKI_KAIKAI | `$00:8ADE` |
| Ghoul Patrol |  | GHOUL_PATROL |  |
| Ginga Eiyuu Densetsu - Gionbana | 祇園花 | GIONBANA | `$01:8FB4`, etc. |
| Go Go Ackman 2 | GO GO ACKMAN2 | LZ17 | `$00:9301` |
| Go Go Ackman 3 | GO GO ACKMAN3 | LZ17 | `$00:90F7` |
| Gokinjo Bouken Tai | ごきんじょ冒険隊 | GOKINJO_BOUKENTAI | `$C0:0000` |
| Gokujou Parodius - Kako no Eikou o Motomete | 極上パロディウス | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A8D4`, `$80:A8ED`; KONAMI_2_R: `$80:A8D4`, `$80:A8ED` |
| GP-1 Part II | GP-1 RS RAPID STREAM | FINAL_STRETCH | `$81:9B48` |
| Gradius III | グラディウスIII | LZ12 | `$00:9BEB` |
| GT Racing | GTレーシング | OLIVIAS_MYSTERY | `$80:8A97` |
| Hana no Keiji: Kumo no Kanata ni | 花の慶次 -雲のかなたに- | LZ14 | `$80:8D22` |
| Hanjuku Hero - Hanjuku Eiyuu Aa, Sekai yo Hanjuku Nare...!! | 半熟英雄 ああ、世界よ半熟なれ…!! | HANJUKU_HERO | `$03:F977` |
| Hashire Hebereke | はしれへべれけ | LEMMINGS | `$80:9E61` |
| Hat Trick Hero 2 | ハットトリックヒーロー2 | LZ9 | `$80:90A1` |
| Hatayama Hachi no Pro Yakyuu News Jitsmeiban | はた山ハッチのパロ野球ニュース!実名版 | DQ5_2 | `$00:A7C5` |
| Hebereke no Popoon | へべれけのぽぷーん | HEBEREKES_POPOON | `$02:80D6` |
| Heian Fuuunden | 平安風雲伝 | WILD_GUNS | `$C1:05CF` |
| Heisei Inu Monogatari Bow - Pop'n Smash!! | 平成イヌ物語バウ ポップンスマッシュ!! | BRANDISH | `$C0:0C83` |
| Hero Senki - Project Olympus | ヒーロー戦記 プロジェクト オリュンポス | SUPER_ROBOT_WARS | `$00:A436` |
| Higashio Osamu Kanshuu - Super Pro Yakyuu Stadium | 東尾修監修 スーパープロ野球スタジアム | ACTION_PACHIO | `$00:98A7` |
| Hiouden - Mamono-tachi Tono Chikai | 緋王伝 魔物達との誓い | HANJUKU_HERO | `$80:C3B8` |
| Hissatsu Pachinko Collection | 必殺パチンココレクション | IHATOVO_MONOGATARI | `$80:B3CD` |
| Hissatsu Pachinko Collection 2 | 必殺パチンココレクション2 | IHATOVO_MONOGATARI | `$80:C790` |
| Hissatsu Pachinko Collection 3 | 必殺パチンココレクション3 | IHATOVO_MONOGATARI | `$80:BC9E` |
| Hissatsu Pachinko Collection 4 | 必殺パチンココレクション4 | HEBEREKES_POPOON | `$85:81C9` |
| Honoo no Doukyuuji - Dodge Danpei | 炎の闘球児 ドッジ弾平 | LZ17 | `$01:8C96` |
| Hoshi no Kirby 3 | 星のカービィ3 | LZ19 | `$00:AA63` |
| Hoshi no Kirby Super Deluxe | 星のカービィ スーパーデラックス | LZ19 | `$00:88C3` |
| Hourai Gakuen no Bouken! - Tenkousei Scramble | 蓬莱学園の冒険! 転校生スクランブル | LZ17 | `$C0:FEBB` |
| Human Baseball | ヒューマンベースボール | KOEI | `$80:8E51` |
| Human Grand Prix | ヒューマン・グランプリ | KOEI | `$00:8A3D` |
| Human Grand Prix 2 | ヒューマングランプリ2 | KOEI | `$80:8B6A` |
| Human Grand Prix 3 - F1 Triple Battle | ヒューマングランプリ3 F1トリプルバトル | KOEI | `$80:8B4F` |
| Human Grand Prix IV - F1 Dream Battle | ヒューマングランプリ4 F1ドリームバトル | KOEI | `$82:81DE` |
| Hyper Iria | ハイパーイリア | MAHOUJIN_GURU_GURU | `$C0:24AB` |
| Hyper Zone | ハイパーゾーン | LZ19 | `$00:89E6` |
| Ihatovo Monogatari | イーハトーヴォ物語 | IHATOVO_MONOGATARI | `$00:90FE` |
| Illvanian no Shiro - Ruins of Illvanian | イルバニアンの城 | SUPER_SOUKOBAN | `$01:856D` |
| Incantation (US) |  | DIET | `$80:9EB0` |
| International Tennis Tour | インターナショナル・テニスツアー | ROB_NORTHEN_1 | `$82:E3C2` |
| Iron Commando - Kotetsu no Senshi | アイアンコマンドー 鋼鉄の戦士 | LEGEND | `$81:867F` |
| Itoi Shigesato no Bass Tsuri No.1 | 糸井重里のバス釣りNo.1 | LZ19 | `$01:DD8A` |
| J. League Excite Stage '94 | Jリーグエキサイトステージ'94 | KOEI | `$80:9DBB` |
| J. League Excite Stage '95 | Jリーグエキサイトステージ'95 | KOEI | `$80:9D47` |
| J. League Excite Stage '96 | Jリーグエキサイトステージ'96 | KOEI | `$80:9D49` |
| Jikkyou Keiba Simulation Stable Star | 実況競馬シミュレーション ステイブルスター〜厩舎物語〜 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:ED9B`, `$80:EDB2`; KONAMI_2_R: `$80:ED9B`, `$80:EDB2` |
| Jikkyou Oshaberi Parodius - Forever With Me | 実況おしゃべりパロディウス | KONAMI_2, KONAMI_2_R | KONAMI_2: `$00:EAB5`, `$00:EACC`; KONAMI_2_R: `$00:EAB5`, `$00:EACC` |
| Jikkyou Power Pro Wrestling '96 - Max Voltage | 実況パワープロレスリング'96 マックスボルテージ | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:EA32`, `$80:EA49`; KONAMI_2_R: `$80:EA32`, `$80:EA49` |
| Jikkyou Powerful Pro Yakyuu '94 | 実況パワフルプロ野球'94 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A1CF`; KONAMI_2_R: `$80:A1CF` |
| Jikkyou Powerful Pro Yakyuu '96 - Kaimaku Ban | 実況パワフルプロ野球'96開幕版 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:D2D6`, `$80:D2ED`; KONAMI_2_R: `$80:D2D6`, `$80:D2ED` |
| Jikkyou Powerful Pro Yakyuu - Basic Ban '98 | 実況パワフルプロ野球 Basic版'98 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:D317`, `$80:D32E`; KONAMI_2_R: `$80:D317`, `$80:D32E` |
| Jikkyou Powerful Pro Yakyuu 2 | 実況パワフルプロ野球2 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:C176`, `$80:C18F`; KONAMI_2_R: `$80:C176`, `$80:C18F` |
| Jikkyou Powerful Pro Yakyuu 3 | 実況パワフルプロ野球3 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:D2A1`, `$80:D2B8`; KONAMI_2_R: `$80:D2A1`, `$80:D2B8` |
| Jikkyou Powerful Pro Yakyuu 3 - '97 Haru | 実況パワフルプロ野球3 '97春 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:D32C`, `$80:D343`(v1.0); KONAMI_2_R: `$80:D32C`, `$80:D343`(v1.0) |
| Jikkyou World Soccer - Perfect Eleven | 実況ワールドサッカー PERFECT ELEVEN | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A599`; KONAMI_2_R: `$80:A599` |
| Jikkyou World Soccer 2 - Fighting Eleven | 実況ワールドサッカー2 FIGHTING ELEVEN | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:B726`, `$80:B73D`; KONAMI_2_R: `$80:B726`, `$80:B73D` |
| Joushou Mahjong Tenpai | 常勝麻雀 天牌 | LZ11 | `$C0:E42B` |
| Judge Dredd | ジャッジ・ドレッド | ROB_NORTHEN_1 | `$BA:8AE3` |
| Jumbo Ozaki no Hole in One | ジャンボ尾崎のホールインワン | LZ19 | `$00:89AA` |
| The Jungle Book | ジャングルブック | ROB_NORTHEN_2 | `$81:DAA6` |
| Jurassic Park | ジュラシック・パーク | JURASSIC_PARK, ROB_NORTHEN_1 | JURASSIC_PARK: `$81:B1DE`; ROB_NORTHEN_1: `$AA:FD80` |
| Kachou Shima Kousaku | 課長 島 耕作 スーパービジネスアドベンチャー | SHIMA_KOUSAKU | `$00:970A` |
| Kagakusha Harley no Haran Banjou | 化学者ハリーの波乱万丈 | DQ5_2 | `$05:CE58` |
| Kamen Rider SD - Shutsugeki!! Rider Machine | 仮面ライダーSD 出撃!!ライダーマシン | KAMEN_RIDER_SD | `$00:940D` |
| Keiba Eight Special - Hi Baken Kounyuu Jutsu | 競馬エイトSpecial〜マル秘馬券購入術〜 | ACTION_PACHIO | `$00:8D3B`, `$17:BE56` |
| Keiba Eight Special 2 - Hi Baken Kounyuu Jutsu | 競馬エイトスペシャル2 マル秘馬券購入術 | ACTION_PACHIO, KEIBA_EIGHT_SPECIAL_2 | ACTION_PACHIO: `$19:8385`; KEIBA_EIGHT_SPECIAL_2: `$00:9C76`, `$00:9C8A` |
| Kessen! Dokapon Oukoku 4 - Densetsu no Yusha Tachi | 決戦!ドカポン王国IV〜伝説の勇者たち〜 | DOKAPON | `$80:A80E` |
| Kidou Butoden G Gundam | 機動武闘伝Gガンダム | SOUL_AND_SWORD | `$C0:524B` |
| Kidou Senshi V Gundam | 機動戦士Vガンダム | LZ14 | `$80:9D49` |
| Kiki Kaikai - Nazo no Kuro Manto | 奇々怪界-謎の黒マント- | KIKI_KAIKAI | `$00:8C9F` |
| Kiki Kaikai - Tsukiyo Soushi | 奇々怪界 月夜草子 | KIKI_KAIKAI | `$00:EB37` |
| Kindai Mahjong Special | 近代麻雀スペシャル | PAPUWA | `$80:A8E9` |
| Kirby Bowl | カービィボウル | LZ19 | `$80:9F1A` |
| Kirby no Kirakira Kids | カービィのきらきらきっず | LZ19 | `$80:89DF` |
| Kirby's Adventure (NES) |  | LZ19 |  |
| Knights of the Round | ナイツ オブ ザ ラウンド | KNIGHTS_OF_THE_ROUND | `$81:FA3A` |
| Kouryaku Casino Bar | 攻略カジノバー | GIONBANA | `$01:8924`, etc. |
| Kouryuuki | 項劉記 | KOEI | `$C0:A2AB` |
| Lamborghini - American Challenge (US) |  | DIET | `$8C:B0E1` |
| LaPlace no Ma | ラプラスの魔 | HEBEREKES_POPOON | `$02:9DBD` |
| Las Vegas Dream In Golden Paradise | ラスベガスドリーム | LZ19 | `$00:87F6` |
| Leading Company | リーディングカンパニー | KOEI | `$00:A8E5` |
| Leading Jockey | リーディングジョッキー | HANJUKU_HERO | `$C0:BF69` |
| Leading Jockey 2 | リーディングジョッキー2 | HANJUKU_HERO | `$C0:BE7C` |
| Legend |  | LEGEND | `$82:86FF` |
| Lemmings | レミングス | LEMMINGS | `$01:89F3` |
| Lemmings 2 - The Tribes | レミングス2 ザ・トライブス | ROB_NORTHEN_1 | `$2B:E33A` |
| Lennus 2 - Fuuin no Shito | レナスII 封印の使徒 | LENNUS_2 | `$CB:8055` |
| Lethal Enforcers | リーサルエンフォーサーズ | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:AFE7`; KONAMI_2_R: `$80:AFE7` |
| Libble Rabble | リブルラブル | LZ17 | `$C0:FA18` |
| Live A Live | ライブ・ア・ライブ | LZ4 | `$CE:D47E` |
| Lodoss Tou Senki | ロードス島戦記 | SUPER_SOUKOBAN | `$80:8B98` |
| Logos Panic GO.A.I.SA.TU. | ロゴスパニック ごあいさつ | SUPER_SOUKOBAN | `$81:900B` |
| The Lost Vikings |  | PITFALL | `$80:BE2C`, `$80:BCE9` |
| The Lost Vikings 2 |  | PITFALL | `$80:B8DE`, `$80:BA4A` |
| Love Quest | ラブクエスト | LOVE_QUEST | `$00:8A52` |
| Lucky Luke |  | SPIROU | `$82:A529` |
| Lupin Sansei - Densetsu no Hihou o Oe | ルパン三世 伝説の秘宝を追え! | KOEI | `$C0:1E5C` |
| Madara Saga - Youchien Senki Madara | MADARA SAGA 幼稚園戦記まだら | TENCHI_WO_KURAU | `$02:FA39` |
| Magic Knight Rayearth - Mahou Kishi | 魔法騎士レイアース | RAYEARTH, SOUL_AND_SWORD | RAYEARTH: `$C0:1960`; SOUL_AND_SWORD: `$C0:178A` |
| Magic Sword | マジックソード | KNIGHTS_OF_THE_ROUND | `$00:97E0` |
| Magical Pop'n | マジカルポップン | HANJUKU_HERO | `$00:B7CD` |
| Mahjong Gokuu Tenjiku | 麻雀悟空 天竺 | KOEI | `$81:ABB1` |
| Mahjong Hanjouki | 麻雀繁盛記 | GIONBANA | `$01:8924`, etc. |
| Mahjong Hisshou Den - Shin Naki no Ryuu | 麻雀飛翔伝 哭きの竜 | SLAYERS | `$80:8B44` |
| Mahjong Taikai 2 | 麻雀大会II | KOEI | `$01:8000` |
| Mahoujin Guru Guru | 魔法陣グルグル | MAHOUJIN_GURU_GURU | `$C0:77F0` |
| Majin Tensei | 魔神転生 | SHIN_MEGAMI_TENSEI_2 | `$00:E75A`(v1.0) |
| Majin Tensei 2 - Spiral Nemesis | 魔神転生II | SHIN_MEGAMI_TENSEI_2 | `$C0:1A03` |
| Majuu Ou | 魔獣王 | SOTSUGYOU_BANGAI_HEN | `$80:E508` |
| Maka Maka | 摩訶摩訶 | MAKA_MAKA | `$00:95D4`, `$00:97E0` |
| Manchester United Championship Soccer |  | SOCCER_KID | `$82:9776` |
| Mario no Super Picross | マリオのスーパーピクロス | MARIOS_SUPER_PICROSS | `$C0:1939` |
| Marvelous - Mouhitotsu no Takarajima | マーヴェラス 〜もうひとつの宝島〜 | LZ20 | `$00:B904` |
| Mega Man X |  | RLE3 | `$80:B26F` |
| Mega Man X2 |  | MEGA_MAN_X2 | `$80:B25E` |
| Metal Combat - Falcon's Revenge |  | LZ5 | `$80:8888` |
| Metal Marines |  | METAL_MARINES |  |
| Mickey Mania - The Timeless Adventures of Mickey Mouse | ミッキーマニア THE TIMELESS ADVENTURES OF MICKEY MOUSE | ROB_NORTHEN_2, ROB_NORTHEN_1 | ROB_NORTHEN_2: `$BF:A80A`; ROB_NORTHEN_1: `$BF:A5CC` |
| Micro Machines (US) |  | DIET | `$01:E47C` |
| Mighty Morphin Power Rangers | MIGHTY MORPHIN POWER RANGERS | KIKI_KAIKAI | `$00:8806` |
| Mini Yonku Let's & Go!! - Power WGP 2 | ミニ四駆 レッツ＆ゴー！！ POWER WGP2 | MARIOS_SUPER_PICROSS, PICROSS_NP | MARIOS_SUPER_PICROSS: `$C0:0D52`; PICROSS_NP: `$C0:0E1C` |
| Miracle Casino Paradise | みらくるカジノパラダイス | KOEI | `$00:8596` |
| Momotarou Dentetsu Happy |  | SPC7110 |  |
| Monstania | モンスタニア | LZ11 | `$C0:4EED` |
| Mortal Kombat 2 - Kyuukyoku Shinken | モータルコンバットII 究極神拳 | DOOM_2 | `$85:B9FC` |
| Mother 2 - Gyiyg no Gyakushuu | MOTHER2 ギーグの逆襲 | LZ19 | `$C4:19F9` |
| Mouryou Senki Madara 2 | 魍魎戦記MADARA2 | MADARA_2 | `$13:8847` |
| Mr. Do! | Mr. Do! | DEKITATE_HIGH_SCHOOL_2 | `$00:88EF` |
| Mr. Nutz | ミスターナッツ | ROB_NORTHEN_1 | `$82:990B` |
| Mujintou Monogatari | 無人島物語 | MUJINTOU_MONOGATARI | `$80:9C7B` |
| Mutant Chronicles - Doom Troopers |  | DOOM_TROOPERS |  |
| Nakajima Satoru Kanshuu F-1 Hero '94 | 中嶋悟監修 F-1ヒーロー'94 | DQ5_2 | `$C0:DFCA` |
| Nakano Kouichi Kanshuu - Keirin Ou | 中野浩一監修 競輪王 | KEIRIN_OU | `$00:89ED` |
| Namco Open | ナムコットオープン | LZ14 | `$02:D4B3` |
| Nangoku Shounen Papuwa-kun | 南国少年パプワくん | PAPUWA | `$80:D0C7` |
| Natsuki Crisis Battle | なつきクライシスバトル | LZ14 | `$C0:0F7C` |
| NBA All-Star Challenge | NBAオールスターチャレンジ | SMASH_TV | `$81:8D03` |
| NBA Jam | NBA JAM | NBA_JAM | `$A9:E69B`, `$A9:F3F0` |
| NBA Jam Tournament Edition | NBA JAM トーナメントエディション | NBA_JAM | `$80:EDE4`, `$A9:8000` |
| NBA Jikkyou Basket - Winning Dunk | NBA実況バスケット ウイニングダンク | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A070`, `$80:A087`; KONAMI_2_R: `$80:A070`, `$80:A087` |
| New Yatterman - Nan Dai Kan Dai Yajirobee | タイム･ボカンシリーズ NEWヤッターマン 難題かんだいヤジロベエ | YATTERMAN | `$80:B1FE` |
| NFL Quarterback Club '95 | NFLクォーターバッククラブ'95 | NBA_JAM | `$80:EDE4` |
| NFL Quarterback Club '96 | NFLクォーターバッククラブ'96 | ROB_NORTHEN_2, ROB_NORTHEN_1, NBA_JAM | ROB_NORTHEN_2: `$80:D933`; ROB_NORTHEN_1: `$80:DB04`; NBA_JAM: `$80:EDE4` |
| Nichibutsu Collection 1 | ニチブツコレクション1 | GIONBANA | `$26:94C7`, etc. |
| Nichibutsu Collection 2 | ニチブツコレクション2 | GIONBANA | `$21:8924`, etc. |
| The Ninja Warriors Again | ザ・ニンジャウォーリアーズアゲイン | KIKI_KAIKAI | `$00:8ACC` |
| Nobuhiro Takeda no Super Cup Soccer | 武田修宏のスーパーカップサッカー | LZ14 | `$80:853F` |
| Nobunaga no Yabou - Haouden | 信長の野望・覇王伝 | KOEI | `$C0:A236` |
| Nobunaga no Yabou - Tenshouki | 信長の野望・天翔記 | KOEI | `$C0:F194` |
| Oda Nobunaga - Haou no Gundan | 織田信長 覇王の軍団 | LZ14 | `$01:A684` |
| Odekake Lester - Lelele no Le (^^; | おでかけレスタ〜 れれれのれ(^^; | ODEKAKE_LESTER | `$CE:814B` |
| Ohmono Black Bass Fishing - Jinzouko Hen | 大物ブラックバスフィッシング 人造湖編 | WILD_GUNS | `$C0:06EC` |
| Okamoto Ayako to Match Play Golf - Ko Olina Golf Club In Hawaii | 岡本綾子とマッチプレイゴルフ コ・オリナゴルフクラブ in ハワイ | LZ19 | `$00:983B` |
| Olivia's Mystery | オリビアのミステリー | OLIVIAS_MYSTERY | `$80:8B1F` |
| Ongaku Tsukuru Kanadeeru | 音楽ツクールかなでーる | LZ17 | `$81:8A44` |
| Oscar (US) |  | OSCAR | `$83:FB8F` |
| Othello World | オセロワールド | LZ19 | `$00:CC48` |
| Ouchan no Oekaki Logic | おーちゃんのお絵かきロジック | LEMMINGS | `$00:8AE9` |
| P-Man | P-マン | DIET | `$84:FB21` |
| Pac-In-Time | パックインタイム | PAC_IN_TIME | `$85:8000` |
| Panel de Pon | パネルでポン | FE4 | `$80:A116` |
| Parodius Da! Shinwa kara Owarai he | パロディウスだ! 〜神話からお笑いへ〜 | KONAMI_2 | `$00:A865` |
| Picross NP Vol. 1 | ピクロスNP Vol.1 | PICROSS_NP | `$C0:1992` |
| Picross NP Vol. 2 | ピクロスNP Vol.2 | PICROSS_NP | `$C0:1992`(v1.0) |
| Picross NP Vol. 3 | ピクロスNP Vol.3 | PICROSS_NP | `$C0:1992` |
| Picross NP Vol. 4 | ピクロスNP Vol.4 | PICROSS_NP | `$C0:198E` |
| Picross NP Vol. 5 | ピクロスNP Vol.5 | PICROSS_NP | `$C0:198E` |
| Picross NP Vol. 6 | ピクロスNP Vol.6 | PICROSS_NP | `$C0:198E` |
| Picross NP Vol. 7 | ピクロスNP Vol.7 | PICROSS_NP | `$C0:198E` |
| Picross NP Vol. 8 | ピクロスNP Vol.8 | PICROSS_NP | `$C0:198E` |
| Pink Panther In Pink Goes To Hollywood | ピンクパンサー | ROB_NORTHEN_2 | `$80:B138` |
| Pinocchio | ピノキオ | ROB_NORTHEN_2, ROB_NORTHEN_1 | ROB_NORTHEN_2: `$81:E497`; ROB_NORTHEN_1: `$81:E249` |
| The Pirates of Dark Water |  | ACTION_PACHIO |  |
| Pitfall - The Mayan Adventure |  | PITFALL |  |
| Pokemon Gold | ポケットモンスター 金 | LZ3 | `$00:0AE9` |
| Pokemon Silver | ポケットモンスター 銀 | LZ3 | `$00:0AE9` |
| Poko Nyan! Henpokorin Adventure | ポコニャン! へんぽこりんアドベンチャー | LZ11 | `$00:D8B0` |
| Pop'n Twinbee | Pop'nツインビー | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:A4E2`; KONAMI_2_R: `$80:A4E2` |
| Popful Mail | ぽっぷるメイル | POPFUL_MAIL | `$00:91F2` |
| Popoitto Hebereke | ポポイっとへべれけ | LZ17 | `$80:904A` |
| Populous 2 - Trials of the Olympian Gods | ポピュラスII TRIALS OF THE OLYMPIAN GODS | ACTION_PACHIO | `$1C:CB99` |
| Power Of The Hired | パワー オブ ザ ハイアード | BRANDISH | `$80:9808`, `$80:9820`, `$80:9841` |
| Power Piggs of the Dark Age |  | POWER_PIGGS | `$81:8715` |
| Prince of Persia 2 - The Shadow & The Flame (US) |  | DIET | `$B1:CC48` |
| Princess Maker - Legend of Another World | プリンセスメーカー Legend of Another World | BRANDISH | `$80:9C11`, `$80:9C3D`, `$80:9C5E` |
| Putty Moon | パティームーン | ROB_NORTHEN_2, ROB_NORTHEN_1 | ROB_NORTHEN_2: `$01:C4FB`; ROB_NORTHEN_1: `$16:997C` |
| Radical Dreamers |  | RLE4 |  |
| Ranma 1/2 - Bakuretsu Rantou Hen | らんま1/2 爆烈乱闘篇 | BRANDISH | `$C0:5AB3` |
| Realm (US) |  | OSCAR | `$87:E6C7` |
| Revolution X | レボリューションX | ROB_NORTHEN_2 | `$80:8000` |
| Riddick Bowe Boxing | リディック・ボウ ボクシング | RIDDICK_BOWE | `$83:FE66` |
| Rise Of The Robots | ライズ オブ ザ ロボッツ | ROB_NORTHEN_2 | `$C0:EED9` |
| Riverse Kids |  | RIVERSE_KIDS |  |
| Rokudenashi Blues - Taiketsu! Tokyo Shitennou | ろくでなしBLUES 対決!東京四天王 | LZ14 | `$80:9A8E` |
| Romancing Sa-Ga 3 | ロマンシング サ・ガ3 | RS3_1 | `$C4:0527` |
| Royal Conquest | ロイヤルコンクエスト | ROYAL_CONQUEST | `$02:E108` |
| Rudra no Hihou | ルドラの秘宝 | FF6 | `$C1:EC28` |
| Ruin Arm | ルインアーム | LZ14 | `$80:8F01` |
| Ryuu Kihei Dan Danzarubu | 龍騎兵団ダンザルブ | DANZARB | `$CF:8056` |
| Saibara Reiko no Mahjong Hourouki | さいばらりえこのまあじゃんほうろうき | WILD_GUNS | `$C0:005C` |
| Sailor Moon (GB) |  | LZ6 |  |
| Sailor Moon R (GB) |  | LZ6 |  |
| Sangokushi 4 | 三國志IV | KOEI | `$C0:F194` |
| Sangokushi Eiketsuden | 三國志英傑伝 | KOEI | `$C0:F194` |
| Sangokushi III | 三國志III | KOEI | `$C0:9A8C`(v1.0) |
| Sangokushi Seishi - Tenbu Spirits | 三国志正史 天舞スピリッツ | HANJUKU_HERO | `$00:A527` |
| Sansara Naga 2 | サンサーラ・ナーガ2 | SANSARA_NAGA_2 | `$00:8DFD`, `$00:8EEC` |
| SD Gundam Gaiden 2 - Entaku no Kishi | SDガンダム外伝2 円卓の騎士 | LZ14 | `$00:A497` |
| SD Gundam GNEXT | SDガンダムGNEXT | SD_GUNDAM_GNEXT | `$01:AC4E` |
| SD Gundam GX | SDガンダムGX | SD_GUNDAM_GX | `$84:A949` |
| SD Kidou Senshi Gundam - V Sakusen Shidou | SD機動戦士ガンダム V作戦始動 | LZ14 | `$00:B844` |
| SD Kidou Senshi Gundam 2 | SD機動戦士ガンダム2 | LZ14 | `$80:EB48` |
| Secret of Mana |  | LZ7, SECRET_OF_MANA_TILES, SECRET_OF_MANA_MAP, SECRET_OF_MANA_PIECE | SECRET_OF_MANA_TILES: `$C2:24F1`; SECRET_OF_MANA_MAP: `$C2:A069`; SECRET_OF_MANA_PIECE: `$C0:CC9D` |
| Seiken Densetsu 2 | 聖剣伝説2 | LZ7 | `$C1:4C30` |
| Seiken Densetsu 3 | 聖剣伝説3 | LZ7 | `$C0:52C7` |
| Sengoku no Hasha - Tenka Nuno bu he no Michi | 戦国の覇者 天下布武への道 | LZ11 | `$C0:9D58` |
| Septentrion | セプテントリオン | KOEI | `$80:918A` |
| Shadowrun | シャドウラン | SHADOWRUN_TEXT, SHADOWRUN | SHADOWRUN_TEXT: `$80:FE69`; SHADOWRUN: `$80:A09C`, `$80:A0BC` |
| Shaq Fu |  | TIME_COP | `$C1:0000` |
| Shiki Eiyuuden | 史記英雄伝 〜人竜伝説〜 | BRANDISH | `$08:8035` |
| Shimono Masaki no Fishing To Bassing | 下野正希のFishing To Bassing | WILD_GUNS | `$C0:06EC` |
| Shin Kidou Senki Gundam Wing - Endless Duel | 新機動戦記ガンダムW ENDLESS DUEL | WILD_GUNS | `$80:972B` |
| Shin Mahjong | 真・麻雀 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:9B1B`; KONAMI_2_R: `$80:9B1B` |
| Shin Megami Tensei 2 | 真・女神転生II | SHIN_MEGAMI_TENSEI_2 | `$04:8281` |
| Shin Megami Tensei if... | 真・女神転生if... | SHIN_MEGAMI_TENSEI_2 | `$04:CAC4` |
| Shin Nippon Pro Wrestling '94 - Battlefield in Tokyo Dome | 新日本プロレスリング '94バトルフィールド iN 闘強導夢 | LZ17 | `$A7:A62A` |
| Shin Nippon Pro Wrestling - Chou Senshi in Tokyo Dome | 新日本プロレスリング 超戦士 IN 闘強導夢 | DQ5_2 | `$02:B264` |
| Shinseiki GPX Cyber Formula | 新世紀GPXサイバーフォーミュラ | LZ17 | `$01:872B` |
| Shougi Fuurin Kazan | 将棋 風林火山 | DER_LANGRISSER | `$00:C469` |
| Side Pocket | サイド・ポケット | NBA_JAM | `$80:F2C9` |
| Sim City | シムシティ | LZ5 | `$00:90A6` |
| Sim City 2000 | シムシティ2000 | LZ19 | `$C1:0000` |
| Sim City Jr. | シムシティJr. | FLINTSTONES | `$C0:0CB2` |
| Simulation Pro Yakyuu | シミュレーションプロ野球 | IHATOVO_MONOGATARI | `$00:8EB2` |
| Sink or Swim (US) |  | DIET | `$81:87C5` |
| Ski Paradise with Snowboard | スキーパラダイスWITHスノーボード | ROB_NORTHEN_1 | `$80:A470` |
| Sky Blazer |  | SKY_BLAZER |  |
| Sky Mission | スカイミッション | SKY_MISSION | `$00:AA97` |
| Slap Stick | スラップスティック | LZ10 | `$84:843D` |
| Slayers | スレイヤーズ | SLAYERS | `$80:8A6F` |
| Smart Ball |  | SMART_BALL |  |
| Smash T.V. | スマッシュT.V. | SMASH_TV | `$05:8000` |
| Soccer Kid | サッカーキッド | SOCCER_KID | `$83:BA8A` |
| Soreyuke Ebisumaru Karakuri Meiro - Kieta Goemon no Nazo!! | それ行けエビス丸 からくり迷路 消えたゴエモンの謎!! | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:BB47`, `$80:BB5E`; KONAMI_2_R: `$80:BB47`, `$80:BB5E` |
| Sotsugyou Bangai Hen - Nee Mahjong Shiyo! | 卒業番外篇 ねぇ麻雀しよ! | SOTSUGYOU_BANGAI_HEN | `$01:800A` |
| Soul & Sword | Soul&Sword | SOUL_AND_SWORD | `$17:88FE` |
| Soul Blader | ソウルブレイダー | LZ10 | `$02:B3A5` |
| Space Ace | スペースエース | ROB_NORTHEN_1 | `$81:FDA3` |
| Space Bazooka | スペースバズーカ | LZ5 | `$80:8B25` |
| Space Megaforce |  | SPACE_MEGAFORCE |  |
| Sparkster | スパークスター | KONAMI_2 | `$80:C371` |
| Spawn |  | SKY_BLAZER |  |
| Spider-Man & Venom - Separation Anxiety |  | SEPARATION_ANXIETY |  |
| Spirou |  | SPIROU | `$82:A380` |
| St. Andrews - Eikou to Rekishi no Old Course | セント・アンドリュース 〜栄光と歴史のオールドコース〜 | KOEI | `$80:8DB9` |
| Star Fox | スターフォックス | LZ15 | `$01:B301` |
| Star Fox 2 |  | LZ15 |  |
| Star Ocean | スターオーシャン | SDD1, TALES_OF_PHANTASIA | TALES_OF_PHANTASIA: `$C0:4C53` |
| Stardust Suplex | STARDUST SUPLEX | LZ17 | `$81:B467` |
| Stargate | スターゲイト | STARGATE | `$80:C2BE` |
| Stone Protectors | ストーンプロテクターズ | ROB_NORTHEN_2 | `$15:887B` |
| Street Fighter Alpha 2 |  | SDD1 |  |
| Street Racer | ストリートレーサー | ROB_NORTHEN_2, ROB_NORTHEN_1 | ROB_NORTHEN_2: `$8D:FCF5`; ROB_NORTHEN_1: `$84:8150` |
| Sugoi Hebereke | すごいへべれけ | LEMMINGS | `$80:9504` |
| The Sumrfs |  | SMURFS | `$80:90F4` |
| Super 3D Baseball | スーパー3Dベースボール | LZ14 | `$80:F90C` |
| Super 4WD - The Baja | スーパー4WD The BAJA | SUPER_4WD_THE_BAJA | `$81:DC48` |
| Super Adventure Island II |  | FINAL_STRETCH |  |
| Super Aoki Ookami to Shiroki Meshika - Genchou Hishi | スーパー蒼き狼と白き牝鹿 元朝秘史 | KOEI | `$C0:9DB4` |
| Super Back To The Future 2 | スーパー・バック・トゥ・ザ・フューチャーII | ACTION_PACHIO | `$01:85BB` |
| Super Bikkuriman | スーパービックリマン | SD_GUNDAM_X | `$80:A817` |
| Super Bomberman 5 | スーパーボンバーマン5 | SUPER_BOMBERMAN_5 | `$C0:1B04` |
| Super Cup Soccer | スーパーカップサッカー | LZ14 | `$00:BA16` |
| Super Dai Koukai Jidai | スーパー大航海時代 | KOEI | `$00:97F3` |
| Super Dany |  | TIME_COP | `$80:C158` |
| Super Dunk Star | スーパーダンクスター | SUPER_DUNK_STAR | `$00:A47E` |
| Super F1 Circus 3 | スーパーF1サーカス3 | GIONBANA | `$00:A37B`, etc. |
| Super Famicom Wars | スーパーファミコンウォーズ | FE4 | `$80:BAE4`, `$80:BAF4` |
| Super Family Circuit | スーパーファミリーサーキット | WIZARDRY_6 | `$81:9A02` |
| Super Final Match Tennis | スーパーファイナルマッチテニス | KOEI | `$82:C142` |
| Super Fire Pro Wrestling 2 | スーパーファイヤープロレスリング2 | KOEI | `$00:E3A2` |
| Super Fire Pro Wrestling 3 Easy Type | スーパーファイヤープロレスリング3 イージータイプ | KOEI | `$80:FB52` |
| Super Fire Pro Wrestling 3: Final Bout | スーパーファイヤープロレスリング3 ファイナルバウト | KOEI | `$80:FB55` |
| Super Fire Pro Wrestling Queen's Special | スーパーファイヤープロレスリング クイーンズスペシャル | KOEI | `$82:81E2` |
| Super Fire Pro Wrestling Special | スーパーファイヤープロレスリングSPECIAL | KOEI | `$82:81E2` |
| Super Fire Pro Wrestling X | スーパーファイヤープロレスリングX | KOEI | `$82:81DE` |
| Super Fire Pro Wrestling X Premium | スーパーファイヤープロレスリングX プレミアム | KOEI | `$82:81DE` |
| Super Formation Soccer 2 | スーパーフォーメーションサッカーII | KOEI | `$00:8B48` |
| Super Formation Soccer 94 - World Cup Final Data | スーパーフォーメーションサッカー94 ワールドカップエディション | KOEI | `$8B:81CD`; `$81:81E2` |
| Super Formation Soccer 95 - della Series A | スーパーフォーメーションサッカー95 della セリエA | KOEI | `$81:81E2` |
| Super Formation Soccer 96 World Club Edition | スーパーフォーメーションサッカー96 World Club Edition | KOEI | `$81:81E2` |
| Super Gachapon World - SD Gundam X | SDガンダムX | SD_GUNDAM_X | `$02:E58F` |
| Super Gussun Oyoyo | すーぱーぐっすんおよよ | SUPER_SOUKOBAN | `$81:945B` |
| Super Gussun Oyoyo 2 | すーぱーぐっすんおよよ2 | SUPER_SOUKOBAN | `$81:964C` |
| Super High Impact | スーパーハイインパクト | SMASH_TV | `$96:82A0` |
| Super James Pond 2 | スーパー・ジェームスポンドII | ROB_NORTHEN_2 | `$81:E026` |
| Super Loopz | スーパーループス | SUPER_LOOPZ | `$01:8000` |
| Super Mahjong Taikai | スーパー麻雀大会 | KOEI | `$01:C8B1`, `$01:C8C3`(v1.0) |
| Super Mario Kart | スーパーマリオカート | LZ5 | `$84:DF59` |
| Super Mario RPG - Legend of the Seven Stars | スーパーマリオRPG | LZ4, LZ8, SUPER_MARIO_RPG_TEXT | LZ4: `$C0:F7AC`; LZ8: `$FF:A57A` |
| Super Mario World | スーパーマリオワールド | LZ1, LZ2, RLE1, RLE2 | LZ1: `$00:B87E` |
| Super Mario World (Japanese version) |  | LZ1 |  |
| Super Mario World 2 - Yoshi's Island |  | LZ2, LZ16 |  |
| Super Metroid | スーパーメトロイド | LZ5 | `$80:B119` |
| Super Moero!! Pro Yakyuu | スーパー燃えろ!!プロ野球 | LZ14 | `$80:9CF0` |
| Super Nobunaga no Yabou Zen Koku Ban | スーパー信長の野望・全国版 | KOEI | `$C0:A031` |
| Super Pachinko Taisen | スーパーパチンコ大戦 | SUPER_SOUKOBAN | `$82:EA4E` |
| Super Power League 4 |  | SPC7110 |  |
| Super Professional Baseball 2 | スーパープロフェッショナルベースボールII | LZ14 | `$00:F79A` |
| Super Robot Taisen EX | スーパーロボット大戦EX | SUPER_ROBOT_WARS | `$00:8AD7` |
| Super Robot Taisen Gaiden - Masou Kishin - The Lord Of Elemental | スーパーロボット大戦外伝 魔装機神 THE LORD OF ELEMENTAL | SUPER_ROBOT_WARS | `$00:BAE1` |
| Super Royal Blood | スーパーロイヤルブラッド | KOEI | `$00:98CB` |
| Super Sangokushi | スーパー三國志 | KOEI | `$C0:F194`(v1.0) |
| Super Scope 6 | スーパースコープ6 | LZ5 | `$00:A74D` |
| Super Snakey | スーパー・スネーキー | ROB_NORTHEN_2 | `$80:800C` |
| Super Soukoban | スーパー倉庫番 | SUPER_SOUKOBAN | `$00:86F2` |
| Super Star Wars - Return of the Jedi | スーパー・スター・ウォーズ ジェダイの復讐 | DOOM_2 | `$81:8B8E` |
| Super Tetris 2 + Bombliss | スーパーテトリス2+ボンブリス | LZ14 | `$00:FE01` |
| Super Tetris 3 | スーパーテトリス3 | LZ14 | `$80:D774` |
| Super Troll Islands | スーパートロールアイランド 幸せをあげる | ROB_NORTHEN_1 | `$81:BB36` |
| Sutobasu Yarou Show - 3 On 3 Basketball | ストバスヤロウ将 | KOEI | `$81:8177` |
| Syndicate | シンジケート | SYNDICATE | `$80:FA35` |
| Tactics Ogre - Let Us Cling Together | タクティクスオウガ | TACTICS_OGRE_3, TACTICS_OGRE_2, TACTICS_OGRE_1 | TACTICS_OGRE_3: `$81:F7CC`; TACTICS_OGRE_2: `$81:FA9C`; TACTICS_OGRE_1: `$81:F9B8` |
| Tadaima Yuusha Boshuuchuu Okawari | ただいま勇者募集中 おかわり | KOEI | `$C2:81DA` |
| Taekwon-Do | テコンドー | KOEI | `$9F:91CD` |
| Taikou Risshiden | 太閤立志伝 | KOEI | `$C0:9DDA` |
| Takeda Nobuhiro no Super League Soccer | 武田修宏のスーパーリーグサッカー | LZ14 | `$80:85E9` |
| Tales of Phantasia | テイルズ オブ ファンタジア | TALES_TILEMAP, TALES_OF_PHANTASIA | TALES_TILEMAP: `$C9:D974`; TALES_OF_PHANTASIA: `$C7:FACF` |
| Tecmo Super Baseball | テクモスーパーベースボール | DOOM_2 | `$8D:F8D7` |
| Teenage Mutant Ninja Turtles - Turtles In Time | ティーンエージ ミュータント ニンジャ タートルズ タートルズ イン タイム | KONAMI_2 | `$00:9F75` |
| Teenage Mutant Ninja Turtles: Mutant Warriors | T.M.N.T.ミュータントウォーリアーズ | KONAMI_2 | `$80:A309` |
| Teitoku no Ketsudan | 提督の決断 | KOEI | `$00:9A25`(v1.0) |
| Teitoku no Ketsudan II | 提督の決断II | KOEI | `$C0:F194`(v1.0) |
| Tenchi Souzou | 天地創造 | TENCHI_SOUZOU | `$86:83BE` |
| Tenchi wo Kurau - Sangokushi Gunyuuden | 天地を喰らう 三国志群雄伝 | TENCHI_WO_KURAU | `$80:A192` |
| Tengai Makyou Zero |  | SPC7110 |  |
| Tenshi no Uta: Shiroki Tsubasa no Inori | 天使の詩〜白き翼の祈り〜 | HANJUKU_HERO | `$C0:BD50` |
| Tetris Flash | テトリスフラッシュ | LZ14 | `$80:905A` |
| Thoroughbred Breeder 2 | サラブレッドブリーダーII | IHATOVO_MONOGATARI | `$10:87CA` |
| Thoroughbred Breeder 3 | サラブレッドブリーダーIII | IHATOVO_MONOGATARI | `$80:9224` |
| Time Cop | タイムコップ | TIME_COP | `$81:B5AB` |
| Tiny Toon Adventures - Buster Busts Loose | タイニー・トゥーン アドベンチャーズ | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:9F9A`; KONAMI_2_R: `$80:9F9A` |
| Tiny Toon Adventures - Dotabata Dai Undoukai | タイニー・トゥーン アドベンチャーズ ドタバタ大運動会 | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:AA44`, `$80:AA5D`; KONAMI_2_R: `$80:AA44`, `$80:AA5D` |
| Tokimeki Memorial - Densetsu no Ki no Shita de | ときめきメモリアル 伝説の樹の下で | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:EB7C`, `$80:EB93`(v1.0); KONAMI_2_R: `$80:EB7C`, `$80:EB93`(v1.0) |
| Top Management 2 | トップマネジメントII | KOEI | `$00:CB78` |
| Touge Densetsu Saisoku Battle | 峠・伝説 最速バトル | OLIVIAS_MYSTERY | `$80:8A97` |
| Tower Dream | タワードリーム | DEKITATE_HIGH_SCHOOL_2 | `$80:E121`, `$80:E1E3`, `$85:F2B9` |
| Trials of Mana |  | LZ7, TRIALS_OF_MANA_XOR, TRIALS_OF_MANA_FRAME, TRIALS_OF_MANA_CHAIN, SECRET_OF_MANA_TILES, TRIALS_OF_MANA_SPRITES, TRIALS_OF_MANA_PIECE, TRIALS_OF_MANA_BLOCKS, TRIALS_OF_MANA_LZSS, TRIALS_OF_MANA_TEXT, TRIALS_OF_MANA_SCRIPT | TRIALS_OF_MANA_XOR: `$E8:C48B`; TRIALS_OF_MANA_FRAME: `$FD:780F`; TRIALS_OF_MANA_CHAIN: `$C3:1832`; SECRET_OF_MANA_TILES: `$C2:3B87`; TRIALS_OF_MANA_SPRITES: `$C2:397E`; TRIALS_OF_MANA_PIECE: `$C2:4527`; TRIALS_OF_MANA_BLOCKS: `$C2:418D`; TRIALS_OF_MANA_LZSS: `$FD:8825` |
| True Lies | トゥルーライズ | SHADOWRUN | `$81:92BD` |
| Trump Island | トランプアイランド | SHADOWRUN | `$81:8019` |
| Tsuyoshi Shikkarai Shinasai: Taisen Puzzle Dama | ツヨシしっかりしなさい 対戦ぱずるだま | KONAMI_2, KONAMI_2_R | KONAMI_2: `$80:9C3F`, `$80:9C58`; KONAMI_2_R: `$80:9C3F`, `$80:9C58` |
| Turf Memories | Turf Memories | SLAYERS | `$80:8A94` |
| Twinbee - Rainbow Bell Adventure | ツインビー レインボーベルアドベンチャー | KONAMI_2 | `$80:A478` |
| Ultra Seven | ウルトラセブン | KOEI | `$81:8E50` |
| USA Ice Hockey | USAアイスホッケー | LZ14 | `$80:B631`(v1.0) |
| Virtual Bart | バーチャルバート | DOOM_2 | `$81:89AF` |
| Volleyball Twin | バレーボールTwin | LZ14 | `$00:B99A` |
| Vortex - The FX Robot Battle | ヴォルテックス THE FX ROBOT BATTLE | LZ15 | `$01:BDB1` |
| Waku Waku Ski Wonder Shoot | わくわくスキー わんだあシュプール | KOEI | `$94:8DB1` |
| Waratte Iitomo! Tamorin Pick | 笑っていいとも!タモリンピック | TAMOLYMPIC | `$00:DAB9` |
| Weapon Lord |  | CLAYMATES |  |
| Whizz (US) |  | OSCAR | `$80:884F` |
| Wild Guns | ワイルドガンズ | WILD_GUNS | `$00:8B9E` |
| Wild Trax | ワイルドトラックス | LZ15 | `$01:CF42` |
| Winning Post 2 | ウイニングポスト2 | KOEI | `$C0:F194` |
| Winning Post 2 - Program '96 | ウイニングポスト2 プログラム'96 | KOEI | `$C0:F194`(v1.1) |
| Wizardry 6 - Bane of the Cosmic Forge | ウィザードリィVI 禁断の魔筆 | WIZARDRY_6 | `$83:8000` |
| Wizardry V - Heart of the Maelstrom | ウィザードリィ・V 災渦の中心 | WIZARDRY_5_2, WIZARDRY_5_1 | WIZARDRY_5_2: `$00:B37A`; WIZARDRY_5_1: `$02:F812` |
| Wolverine - Adamantium Rage | ウルヴァリン | ROB_NORTHEN_1 | `$A0:BDD0` |
| World Class Rugby | ワールドクラスラグビー | ROB_NORTHEN_2 | `$0D:CB6C` |
| World Class Rugby 2 - Kokunai Gekitou Hen '93 | ワールドクラスラグビー2 国内激闘編'93 | ROB_NORTHEN_2 | `$82:B09F` |
| World Cup Striker | ワールドカップストライカー | ROB_NORTHEN_2 | `$81:F115` |
| World Soccer | ワールドサッカー | ROB_NORTHEN_2 | `$01:FDBE` |
| WWF WrestleMania - The Arcade Game | レッスルマニア ジ・アーケードゲーム | DOOM_2 | `$EE:210D` |
| Yam Yam | ヤムヤム | SOUL_AND_SWORD | `$CD:FEB6` |
| Yogi Bear | ヨギーベア | ROB_NORTHEN_1 | `$80:D7EB` |
| Yokoyama Mitsuteru - Sangokushi | 横山光輝 三国志 | LZ14 | `$01:F8FE` |
| Yokoyama Mitsuteru - Sangokushi 2 | 横山光輝 三国志2 | LZ14 | `$81:A8F0` |
| Yoshi no Road Hunting | ヨッシーのロードハンティング | LZ14 | `$80:AD22` |
| Ys 5 - Ushinawareta Suna no Miyako Kefin | イースV 失われた砂の都ケフィン | POPFUL_MAIL | `$80:92B6` |
| Ys 5 - Ushinawareta Sunano Miyako Kefin - Expert | イースV エキスパート | POPFUL_MAIL | `$80:92B8` |
| Yuu Yuu Hakusho 2 - Kakutou no Shou | 幽☆遊☆白書2 格闘の章 | LZ14 | `$81:8C35` |
| Zan 2 Spirits | 斬IIスピリッツ | HANJUKU_HERO | `$00:EE55` |
| Zan 3 Spirits | 斬IIIスピリッツ | HANJUKU_HERO | `$80:C6A4` |
| Zelda no Densetsu - Kamigami no Triforce | ゼルダの伝説 神々のトライフォース | LZ1, LZ2, ZELDA_TEXT | LZ1: `$00:E7DE`; LZ2: `$02:FC1F`; ZELDA_TEXT: `$0E:C4E2` |
| Zen Nippon Pro-Wrestling | 全日本プロレス | KIKI_KAIKAI | `$C0:07A2` |
| Zen Nippon Pro-Wrestling 2 - 3-4 Budoukan | 全日本プロレス2 3・4武道館 | WILD_GUNS | `$C0:0645` |
| Zen Nippon Pro-Wrestling Dash - Sekai Saikyou Tag | 全日本プロレス´ 世界最強タッグ | KIKI_KAIKAI | `$C0:07AF` |
| Zen Nippon Pro-Wrestling Fight da Pon! | 全日本プロレス ファイトだポン! | KIKI_KAIKAI | `$C0:B2B9` |
| Zero 4 Champ RR-Z | ゼロヨンチャンプRR-Z | LZ17 | `$C0:F979` |
