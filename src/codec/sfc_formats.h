/*
 * sfc_formats.h - codecs of the Super Famicom formats, by file. See sfc_core.h.
 */
#ifndef SFC_FORMATS_H
#define SFC_FORMATS_H

#include "codec/sfc_core.h"

/* codec_sfc_back.c */
void sc_super_4wd_decode(struct sc_job *j);
void sc_super_4wd_encode(struct sc_job *j);
void sc_soccer_kid_decode(struct sc_job *j);
void sc_soccer_kid_encode(struct sc_job *j);
void sc_doom_1_decode(struct sc_job *j);
void sc_doom_1_encode(struct sc_job *j);
void sc_doom_2_decode(struct sc_job *j);
void sc_doom_2_encode(struct sc_job *j);
void sc_super_loopz_decode(struct sc_job *j);
void sc_super_loopz_encode(struct sc_job *j);
void sc_nba_jam_decode(struct sc_job *j);
void sc_nba_jam_encode(struct sc_job *j);

/* codec_sfc_bytes.c */
void sc_konami_2_decode(struct sc_job *j);
void sc_konami_2_encode(struct sc_job *j);
void sc_front_mission_tiles_decode(struct sc_job *j);
void sc_front_mission_tiles_encode(struct sc_job *j);

/* codec_games.c */
void sc_ardy_huffman_decode(struct sc_job *j);
void sc_ardy_huffman_encode(struct sc_job *j);
void sc_ardy_zero_decode(struct sc_job *j);
void sc_ardy_zero_encode(struct sc_job *j);
void sc_riverse_kids_decode(struct sc_job *j);
void sc_riverse_kids_encode(struct sc_job *j);
void sc_dragon_slayer_decode(struct sc_job *j);
void sc_dragon_slayer_encode(struct sc_job *j);
void sc_mana_tiles_decode(struct sc_job *j);
void sc_mana_tiles_encode(struct sc_job *j);
void sc_mana_map_decode(struct sc_job *j);
void sc_mana_map_encode(struct sc_job *j);
void sc_tales_map_decode(struct sc_job *j);
void sc_tales_map_encode(struct sc_job *j);
void sc_trials_sprites_decode(struct sc_job *j);
void sc_trials_sprites_encode(struct sc_job *j);
void sc_dragon_quest_5_decode(struct sc_job *j);
void sc_dragon_quest_5_encode(struct sc_job *j);

/* codec_mana_maps.c */
void sc_mana_piece_decode(struct sc_job *j);
void sc_mana_piece_encode(struct sc_job *j);
void sc_trials_piece_decode(struct sc_job *j);
void sc_trials_piece_encode(struct sc_job *j);
void sc_trials_blocks_decode(struct sc_job *j);
void sc_trials_blocks_encode(struct sc_job *j);

/* codec_breath.c */
void sc_breath_decode(struct sc_job *j);
void sc_breath_encode(struct sc_job *j);
void sc_breath_2_decode(struct sc_job *j);
void sc_breath_2_encode(struct sc_job *j);

/* codec_dq5_map.c */
void sc_dq5_map_decode(struct sc_job *j);
void sc_dq5_map_encode(struct sc_job *j);

/* codec_brr.c */
void sc_brr_decode(struct sc_job *j);
void sc_brr_encode(struct sc_job *j);

/* codec_chips.c */
void sc_sdd1_decode(struct sc_job *j);
void sc_sdd1_encode(struct sc_job *j);
void sc_spc7110_decode(struct sc_job *j);
void sc_spc7110_encode(struct sc_job *j);

/* codec_dict.c */
void sc_tactics_ogre_3_decode(struct sc_job *j);
void sc_tactics_ogre_3_encode(struct sc_job *j);
void sc_text_decode(struct sc_job *j);
void sc_text_encode(struct sc_job *j);
void sc_shadowrun_text_decode(struct sc_job *j);
void sc_shadowrun_text_encode(struct sc_job *j);
void sc_dragon_quest_text_decode(struct sc_job *j);
void sc_dragon_quest_text_encode(struct sc_job *j);
extern const struct words sc_ff6_text, sc_ff6_japan_text, sc_chrono_text,
	sc_mario_rpg_text, sc_zelda_text, sc_breath_text, sc_breath_2_text;
extern const struct dq_trees sc_dq_trees, sc_dq5_trees;

/* codec_trials_frame.c */
void sc_trials_frame_decode(struct sc_job *j);
void sc_trials_frame_encode(struct sc_job *j);
/* codec_trials.c */
void sc_trials_xor_decode(struct sc_job *j);
void sc_trials_xor_encode(struct sc_job *j);
void sc_trials_text_decode(struct sc_job *j);
void sc_trials_text_encode(struct sc_job *j);
void sc_trials_script_decode(struct sc_job *j);
void sc_trials_script_encode(struct sc_job *j);
void sc_konami_1_encode(struct sc_job *j); /* SC_LZ12 with Format2 */
void sc_madara_2_decode(struct sc_job *j);
void sc_madara_2_encode(struct sc_job *j);
void sc_megami_tensei_decode(struct sc_job *j);
void sc_megami_tensei_encode(struct sc_job *j);
void sc_papuwa_decode(struct sc_job *j);
void sc_papuwa_encode(struct sc_job *j);
void sc_popful_mail_decode(struct sc_job *j);
void sc_popful_mail_encode(struct sc_job *j);
void sc_sansara_naga_decode(struct sc_job *j);
void sc_sansara_naga_encode(struct sc_job *j);
void sc_tactics_ogre_1_decode(struct sc_job *j);
void sc_tactics_ogre_1_encode(struct sc_job *j);
void sc_fe4_decode(struct sc_job *j);
void sc_fe4_encode(struct sc_job *j);
void sc_bomberman_5_decode(struct sc_job *j);
void sc_bomberman_5_encode(struct sc_job *j);
void sc_rayearth_decode(struct sc_job *j);
void sc_rayearth_encode(struct sc_job *j);
void sc_ffusa_decode(struct sc_job *j);
void sc_ffusa_encode(struct sc_job *j);
void sc_donkey_kong_decode(struct sc_job *j);
void sc_donkey_kong_encode(struct sc_job *j);
void sc_rareware_decode(struct sc_job *j);
void sc_rareware_encode(struct sc_job *j);
void sc_heberekes_popoon_decode(struct sc_job *j);
void sc_heberekes_popoon_encode(struct sc_job *j);

/* codec_sfc_codes.c */
void sc_addams_decode(struct sc_job *j);
void sc_addams_encode(struct sc_job *j);
void sc_sky_mission_decode(struct sc_job *j);
void sc_sky_mission_encode(struct sc_job *j);
void sc_koei_decode(struct sc_job *j);
void sc_koei_encode(struct sc_job *j);
void sc_battle_cross_decode(struct sc_job *j);
void sc_battle_cross_encode(struct sc_job *j);
void sc_derby_stallion_decode(struct sc_job *j);
void sc_derby_stallion_encode(struct sc_job *j);
void sc_legend_decode(struct sc_job *j);
void sc_legend_encode(struct sc_job *j);
void sc_asuka_2_decode(struct sc_job *j);
void sc_asuka_2_encode(struct sc_job *j);
void sc_der_langrisser_decode(struct sc_job *j);
void sc_der_langrisser_encode(struct sc_job *j);
void sc_power_piggs_decode(struct sc_job *j);
void sc_power_piggs_encode(struct sc_job *j);
void sc_wizardry5_1_decode(struct sc_job *j);
void sc_wizardry5_1_encode(struct sc_job *j);
void sc_oscar_decode(struct sc_job *j);
void sc_oscar_encode(struct sc_job *j);
void sc_soul_and_sword_decode(struct sc_job *j);
void sc_soul_and_sword_encode(struct sc_job *j);
void sc_danzarb_decode(struct sc_job *j);
void sc_danzarb_encode(struct sc_job *j);
void sc_smash_tv_decode(struct sc_job *j);
void sc_smash_tv_encode(struct sc_job *j);
void sc_stargate_decode(struct sc_job *j);
void sc_stargate_encode(struct sc_job *j);
void sc_nyanko_decode(struct sc_job *j);
void sc_nyanko_encode(struct sc_job *j);
void sc_guru_guru_decode(struct sc_job *j);
void sc_guru_guru_encode(struct sc_job *j);
void sc_syndicate_decode(struct sc_job *j);
void sc_syndicate_encode(struct sc_job *j);
void sc_cannon_fodder_decode(struct sc_job *j);
void sc_cannon_fodder_encode(struct sc_job *j);

/* codec_sfc_flags.c */
void sc_mujintou_decode(struct sc_job *j);
void sc_mujintou_encode(struct sc_job *j);
void sc_cb_chara_wars_decode(struct sc_job *j);
void sc_cb_chara_wars_encode(struct sc_job *j);
void sc_asuka_1_decode(struct sc_job *j);
void sc_asuka_1_encode(struct sc_job *j);
void sc_robot_wars_decode(struct sc_job *j);
void sc_robot_wars_encode(struct sc_job *j);
void sc_tales_decode(struct sc_job *j);
void sc_tales_encode(struct sc_job *j);
void sc_gnext_decode(struct sc_job *j);
void sc_gnext_encode(struct sc_job *j);
void sc_front_mission_decode(struct sc_job *j);
void sc_front_mission_encode(struct sc_job *j);
void sc_flintstones_decode(struct sc_job *j);
void sc_flintstones_encode(struct sc_job *j);
void sc_lennus_decode(struct sc_job *j);
void sc_lennus_encode(struct sc_job *j);
void sc_kamen_rider_decode(struct sc_job *j);
void sc_kamen_rider_encode(struct sc_job *j);
void sc_knights_decode(struct sc_job *j);
void sc_knights_encode(struct sc_job *j);
void sc_sotsugyou_decode(struct sc_job *j);
void sc_sotsugyou_encode(struct sc_job *j);
struct joints;
extern const struct joints sc_bahamut, sc_trials_chain;
void sc_joints_decode(struct sc_job *j);
void sc_joints_encode(struct sc_job *j);
extern const struct robot_wars sc_robot_wars, sc_tactics_ogre_2,
	sc_tenchi_souzou;

/* codec_sfc_huff.c */
void sc_gokinjo_decode(struct sc_job *j);
void sc_gokinjo_encode(struct sc_job *j);
void sc_bounty_sword_decode(struct sc_job *j);
void sc_bounty_sword_encode(struct sc_job *j);
void sc_royal_conquest_decode(struct sc_job *j);
void sc_royal_conquest_encode(struct sc_job *j);
void sc_gundam_x_decode(struct sc_job *j);
void sc_gundam_x_encode(struct sc_job *j);
void sc_gundam_gx_decode(struct sc_job *j);
void sc_gundam_gx_encode(struct sc_job *j);
void sc_lha_decode(struct sc_job *j);
void sc_lha_encode(struct sc_job *j);
void sc_rnc_1_decode(struct sc_job *j);
void sc_rnc_1_encode(struct sc_job *j);
extern const struct lha sc_lha_doraemon, sc_lha_olivia, sc_lha_shima,
	sc_lha_yatterman, sc_lha_time_cop;

/* codec_sfc_lzss.c */
void sc_lzss_decode(struct sc_job *j);
void sc_lzss_encode(struct sc_job *j);
void sc_love_quest_decode(struct sc_job *j);
void sc_love_quest_encode(struct sc_job *j);
void sc_hanjuku_hero_decode(struct sc_job *j);
void sc_trials_lzss_decode(struct sc_job *j);
void sc_hanjuku_hero_encode(struct sc_job *j);
void sc_dokapon_decode(struct sc_job *j);
void sc_dokapon_encode(struct sc_job *j);
void sc_super_soukoban_decode(struct sc_job *j);
void sc_super_soukoban_encode(struct sc_job *j);
void sc_dragon_knight_decode(struct sc_job *j);
void sc_dragon_knight_encode(struct sc_job *j);
void sc_kiki_kaikai_decode(struct sc_job *j);
void sc_kiki_kaikai_encode(struct sc_job *j);
extern const struct lzss sc_super_dunk_star, sc_action_pachio, sc_keiba_eight,
	sc_dekitate_1, sc_keirin_ou, sc_dekitate_2, sc_lemmings, sc_maka_maka,
	sc_gionbana, sc_final_stretch, sc_dq12, sc_dq5_2, sc_odekake_lester,
	sc_ihatovo, sc_super_jinsei, sc_trials_lzss, sc_hanjuku_hero, sc_ff5,
	sc_ff6, sc_super_picross, sc_picross_np, sc_rs3, sc_tenchi_wo_kurau,
	sc_wizardry5_2, sc_wizardry6, sc_gun_hazard_3, sc_ghoul_patrol,
	sc_pitfall, sc_mega_man_x2, sc_doom_troopers;

/* codec_sfc_more.c */
void sc_ardy_decode(struct sc_job *j);
void sc_ardy_encode(struct sc_job *j);
void sc_bubsy_2_decode(struct sc_job *j);
void sc_bubsy_2_encode(struct sc_job *j);
void sc_bugs_bunny_decode(struct sc_job *j);
void sc_bugs_bunny_encode(struct sc_job *j);
void sc_claymates_decode(struct sc_job *j);
void sc_claymates_encode(struct sc_job *j);
void sc_doom_troopers_decode(struct sc_job *j);
void sc_doom_troopers_encode(struct sc_job *j);
void sc_metal_marines_decode(struct sc_job *j);
void sc_metal_marines_encode(struct sc_job *j);
void sc_pairs_decode(struct sc_job *j);
void sc_pairs_encode(struct sc_job *j);
void sc_sky_blazer_decode(struct sc_job *j);
void sc_sky_blazer_encode(struct sc_job *j);
void sc_megaforce_decode(struct sc_job *j);
void sc_megaforce_encode(struct sc_job *j);

/* codec_sfc_pack.c */
void sc_tamolympic_decode(struct sc_job *j);
void sc_tamolympic_encode(struct sc_job *j);
void sc_rnc_2_decode(struct sc_job *j);
void sc_rnc_2_encode(struct sc_job *j);
void sc_diet_decode(struct sc_job *j);
void sc_diet_encode(struct sc_job *j);
void sc_pac_in_time_decode(struct sc_job *j);
void sc_pac_in_time_encode(struct sc_job *j);
extern const struct rnc2 sc_rnc_2, sc_spirou, sc_smurfs;

/* codec_sfc_tiles.c */
void sc_gun_hazard_decode(struct sc_job *j);
void sc_gun_hazard_encode(struct sc_job *j);
extern const struct gun_hazard sc_gh_valken, sc_gh_brandish, sc_gh_gun_hazard;

/*
 * Bytes swapped in pairs (codec_sfc_codes.c): source replaced with a copy
 * swapped starting at `from`, and the inverse.
 */
void sc_swapped_source(struct sc_job *j, u32 from);
void sc_swap_output(struct sc_out *o, u32 from);
/*
 * Result of sc_lzss_encode, before sc_offer; `format` is a parameter of
 * sc_lzss_*.
 */
struct sc_out sc_lzss_pack(struct sc_job *j, const void *format);

#endif
