# Addresses of compressed data, game by game

One document per ROM, listing 94197 blocks and 5137 sound samples in 47 games. Each block was decompressed both by the library
and by the game's own routine, with the same result, unless its document says otherwise. Texts and sounds were checked
differently: see [Reliability](../FORMATS.md#reliability). The ROMs are not provided; compare the checksums, as other versions of a
game have other addresses.

File offsets count from the start of an unheadered file: add 0x200 if yours has a copier header. To unpack a block:

```sh
decomp game.sfc block.bin 40200 1 0        # offset in hexadecimal, format number, Format2
```

| Game | Formats | Blocks | Compressed bytes | Sounds (`SC_SNES_BRR`) | Compressed bytes |
|---|---|---:|---:|---:|---:|
| [ActRaiser (Europe)](actraiser.md) | `SC_LZ10` | 177 | 457019 | 25 | 61596 |
| [Adventures of Batman & Robin, The (USA)](adventures_of_batman_robin.md) | `SC_KONAMI_2`, `SC_KONAMI_2_R` | 1661 | 730460 | 90 | 104805 |
| [Ardy Lightfoot (Europe)](ardy_lightfoot.md) | `SC_ARDY_LIGHTFOOT`, `SC_ARDY_HUFFMAN`, `SC_ARDY_ZERO` | 199 | 453248 | 49 | 89622 |
| [Batman Returns (USA)](batman_returns.md) | `SC_KONAMI_2`, `SC_KONAMI_2_R` | 469 | 517128 | 30 | 55845 |
| [Breath of Fire (USA)](breath_of_fire.md) | `SC_BREATH_OF_FIRE_TEXT`, `SC_BREATH_OF_FIRE` | 683 | 270188 | 23 | 48294 |
| [Breath of Fire II (Europe)](breath_of_fire_ii.md) | `SC_BREATH_OF_FIRE_2_TEXT`, `SC_BREATH_OF_FIRE_2` | 4124 | 1088650 | 51 | 120429 |
| [Bubsy II (Europe)](bubsy_ii.md) | `SC_BUBSY_2` | 13 | 61686 | 89 | 282024 |
| [Chrono Trigger (USA)](chrono_trigger.md) ([texts](chrono_trigger_texts.md)) | `SC_LZ13`, `SC_CHRONO_TRIGGER_TEXT` | 2699 | 2361662 | 58 | 188649 |
| [Dragon Quest I & II (Japan)](dragon_quest_i_ii.md) | `SC_DQ12` | 465 | 490476 | 28 | 96201 |
| [Dragon Quest III - Soshite Densetsu e... (Japan)](dragon_quest_iii_soshite_densetsu_e.md) | `SC_LZ21`, `SC_DRAGON_QUEST_TEXT` | 2157 | 546002 | 76 | 142416 |
| [Dragon Quest V - Tenkuu no Hanayome (Japan)](dragon_quest_v_tenkuu_no_hanayome.md) | `SC_DRAGON_QUEST_5_MAP`, `SC_DRAGON_QUEST_5`, `SC_DRAGON_QUEST_5_TEXT`, `SC_DQ5_2` | 914 | 489273 | 36 | 94950 |
| [Dragon Quest VI - Maboroshi no Daichi (Japan)](dragon_quest_vi_maboroshi_no_daichi.md) | `SC_LZ21`, `SC_DRAGON_QUEST_TEXT` | 2829 | 735478 | 84 | 130068 |
| [Dragon Slayer - Eiyuu Densetsu (Japan)](dragon_slayer_eiyuu_densetsu.md) | `SC_DRAGON_SLAYER` | 284 | 69517 | 7 | 10557 |
| [Dragon Slayer - Eiyuu Densetsu II (Japan)](dragon_slayer_eiyuu_densetsu_ii.md) | `SC_DORAEMON` | 249 | 183618 | 14 | 28161 |
| [Final Fantasy III (USA)](final_fantasy_iii.md) ([texts](final_fantasy_iii_texts.md)) | `SC_FF6`, `SC_FF6_TEXT` | 3731 | 820246 | 59 | 183060 |
| [Final Fantasy VI (Japan)](final_fantasy_vi.md) | `SC_FF6` | 653 | 692586 | 90 | 213462 |
| [From TV Animation Slam Dunk - SD Heat Up!! (Japan)](from_tv_animation_slam_dunk_sd_heat_up.md) | `SC_LZ14` | 117 | 167374 | 19 | 37449 |
| [From TV Animation Slam Dunk - Shuueisha Limited (Japan)](from_tv_animation_slam_dunk_shuueisha_limited.md) | `SC_LZ14` | 243 | 565328 | 15 | 41742 |
| [From TV Animation Slam Dunk 2 - IH Yosen Kanzen Ban!! (Japan)](from_tv_animation_slam_dunk_2_ih_yosen_kanzen_ban.md) | `SC_LZ14` | 1448 | 1244960 | 202 | 197775 |
| [Front Mission (Japan)](front_mission.md) | `SC_FRONT_MISSION_2`, `SC_FRONT_MISSION_TILES` | 1702 | 1754067 | 89 | 264177 |
| [Front Mission Series - Gun Hazard (Japan)](front_mission_series_gun_hazard.md) | `SC_GUN_HAZARD` | 1112 | 1950985 | 69 | 234054 |
| [Ganbare Goemon 3 - Shishi Juurokubee no Karakuri Manjigatame (Japan)](ganbare_goemon_3_shishi_juurokubee_no_karakuri_manjigatame.md) | `SC_KONAMI_2`, `SC_KONAMI_2_R` | 1314 | 939979 | 49 | 82521 |
| [Gradius III (USA)](gradius_iii.md) | `SC_LZ12` | 233 | 342782 | 9 | 23841 |
| [Harvest Moon (Europe)](harvest_moon.md) | `SC_LZ11` | 144 | 489005 | 28 | 117981 |
| [Legend of Zelda, The - A Link to the Past (USA)](legend_of_zelda_a_link_to_the_past.md) | `SC_ZELDA_TEXT`, `SC_LZ2`, `SC_LZ1` | 854 | 316713 | 17 | 30573 |
| [Lost Vikings 2 (USA)](lost_vikings_2.md) | `SC_PITFALL` | 303 | 416305 | 55 | 80955 |
| [Lost Vikings, The (Europe)](lost_vikings.md) | `SC_PITFALL` | 343 | 503527 | 56 | 86211 |
| [NBA Jam - Tournament Edition (Europe)](nba_jam_tournament_edition.md) | `SC_NBA_JAM` | 21 | 291595 | 85 | 329841 |
| [Pac-In-Time (Europe)](pac_in_time.md) | `SC_PAC_IN_TIME` | 249 | 577157 | 26 | 38529 |
| [Riverse Kids](riverse_kids.md) | `SC_RIVERSE_KIDS` | 19 | 385100 | 0 | 0 |
| [Rockman X (Japan)](rockman_x.md) | `SC_RLE3` | 169 | 554943 | 32 | 49896 |
| [Rockman X2 (Japan)](rockman_x2.md) | `SC_MEGA_MAN_X2` | 165 | 443836 | 31 | 61758 |
| [Secret of Mana (France)](secret_of_mana.md) | `SC_SECRET_OF_MANA_PIECE`, `SC_SECRET_OF_MANA_TILES`, `SC_SECRET_OF_MANA_MAP`, `SC_LZ7` | 890 | 430867 | 35 | 102006 |
| [Shadowrun (Europe)](shadowrun.md) ([texts](shadowrun_texts.md)) | `SC_SHADOWRUN`, `SC_SHADOWRUN_TEXT` | 1843 | 172006 | 58 | 51840 |
| [SimCity (France)](simcity.md) | `SC_LZ5` | 81 | 254077 | 11 | 6120 |
| [Skyblazer (Europe)](skyblazer.md) | `SC_SKY_BLAZER` | 16 | 205195 | 30 | 75132 |
| [Star Ocean (Japan)](star_ocean.md) ([graphics](star_ocean_sdd1.md)) | `SC_TALES_OF_PHANTASIA`, `SC_SDD1` | 32955 | 3193606 | 2281 | 1843236 |
| [Super Mario All-Stars and Super Mario World (Europe)](super_mario_all_stars_and_super_mario_world.md) | `SC_LZ1` | 52 | 130459 | 30 | 75735 |
| [Super Mario Kart (USA)](super_mario_kart.md) | `SC_LZ5` | 83 | 157023 | 25 | 34893 |
| [Super Mario RPG - Legend of the Seven Stars (USA)](super_mario_rpg_legend_of_the_seven_stars.md) ([texts](super_mario_rpg_texts.md)) | `SC_LZ4`, `SC_LZ8`, `SC_SUPER_MARIO_RPG_TEXT` | 3628 | 1558583 | 92 | 216585 |
| [Super Mario World (Europe)](super_mario_world.md) | `SC_LZ2`, `SC_RLE1`, `SC_RLE2` | 71 | 150833 | 13 | 26730 |
| [Super Metroid (Japan, USA) (En,Ja)](super_metroid.md) | `SC_LZ5` | 377 | 700974 | 164 | 451809 |
| [Tactics Ogre - Let Us Cling Together (Japan)](tactics_ogre_let_us_cling_together.md) ([dictionary blocks](tactics_ogre_dictionary_blocks.md)) | `SC_TACTICS_OGRE_1`, `SC_TACTICS_OGRE_2`, `SC_TACTICS_OGRE_3` | 15261 | 1428855 | 60 | 184671 |
| [Tales of Phantasia (Japan)](tales_of_phantasia.md) | `SC_TALES_OF_PHANTASIA` | 1149 | 2643983 | 536 | 469179 |
| [Tengai Makyou Zero (Japan)](tengai_makyou_zero.md) | `SC_SPC7110` | 4485 | 3305454 | 144 | 357021 |
| [Tiny Toon Adventures - Buster Busts Loose! (USA)](tiny_toon_adventures_buster_busts_loose.md) | `SC_KONAMI_2`, `SC_KONAMI_2_R` | 491 | 627344 | 32 | 113103 |
| [Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana)](trials_of_mana.md) | `SC_TRIALS_OF_MANA_PIECE`, `SC_TRIALS_OF_MANA_SPRITES`, `SC_TRIALS_OF_MANA_CHAIN`, `SC_TRIALS_OF_MANA_BLOCKS`, `SC_TRIALS_OF_MANA_LZSS`, `SC_LZ7`, `SC_TRIALS_OF_MANA_XOR`, `SC_SECRET_OF_MANA_TILES` | 3072 | 1366159 | 35 | 153441 |

These lists cover what was found, not necessarily everything: see "Not covered" in each document.

## Other versions with the same addresses

Every block listed for the first ROM is also in the second one, with the same bytes at the same place:

| Document | Also valid for | CRC-32 |
|---|---|---|
| [Final Fantasy III (USA)](final_fantasy_iii.md), blocks only | Final Fantasy III (USA) (Rev A) | `C0FA0464` |
| [Super Mario World (Europe)](super_mario_world.md) | Super Mario World (USA) | `B19ED489` |
| [Secret of Mana (France)](secret_of_mana.md), except the block at `0x08FED6` | Secret of Mana (France) (Rev 1) | `E9334B9E` |
| [Trials of Mana (World)](trials_of_mana.md), blocks only | another image of the same game, 6 MB | `173E6097` |
