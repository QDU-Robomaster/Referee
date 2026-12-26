#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>

/**
 * @brief 2027 裁判原始数据和上位机摘要类型。
 *        Raw 2027 referee data and host summary types.
 */
namespace RefereeTypes
{
/**
 * @brief 0x0001 比赛状态数据。
 *        0x0001 game status data.
 */
struct [[gnu::packed]] GameStatus
{
  uint8_t game_type : 4;      /* 比赛类型 */
  uint8_t game_progress : 4;  /* 当前比赛阶段 */
  uint16_t stage_remain_time; /* 当前阶段剩余时间 */
  uint64_t sync_time_stamp;   /* 时间戳 */
};

/**
 * @brief 0x0201 机器人性能体系数据。
 *        0x0201 robot performance data.
 */
struct [[gnu::packed]] RobotStatus
{
  uint8_t robot_id;                  /* 本机器人 ID */
  uint8_t robot_level;               /* 机器人等级 */
  uint16_t remain_hp;                /* 机器人当前血量 */
  uint16_t max_hp;                   /* 机器人血量上限 */
  uint16_t shooter_cooling_value;    /* 机器人射击热量每秒冷却值 */
  uint16_t shooter_heat_limit;       /* 机器人射击热量上限 */
  uint16_t chassis_power_limit;      /* 机器人底盘功率上限 */
  float bullet_speed_limit;          /* 射击初速度上限，m/s */
  uint8_t power_gimbal_output : 1;   /* gimbal输出，0为无输出，1为24V输出 */
  uint8_t power_chassis_output : 1;  /* chassis输出，0为无输出，1为24V输出*/
  uint8_t power_launcher_output : 1; /* shooter输出，0为无输出，1为24V 输出 */
};

/**
 * @brief 0x0203 机器人位置数据。
 *        0x0203 robot position data.
 */
struct [[gnu::packed]] RobotPOS
{
  float x;     /* 本机器人位置x坐标，单位m */
  float y;     /* 本机器人位置y坐标，单位m */
  float angle; /* 本机器人测速模块的朝向 单位：度 正北为0度 */
};

/**
 * @brief 0x0209 机器人 RFID 模块状态。
 *        0x0209 robot RFID module status.
 */
struct [[gnu::packed]] RFID
{
  // Protocol 2027 table 1-19: two independent bit masks, not the 2025 bit layout.
  uint32_t rfid_status;
  uint16_t rfid_status_2;
};

/**
 * @brief 0x020B 地面机器人位置数据。
 *        0x020B ground robot position data.
 */
struct [[gnu::packed]] RobotPosForSentry
{
  float heavy_x; /*己方重装机器人位置 x 轴坐标，单位：m*/
  float heavy_y; /*己方重装机器人位置 y 轴坐标，单位：m*/
  float reserved_x;
  float reserved_y;
  float standard_3_x; /*己方 3 号步兵机器人位置 x 轴坐标，单位：m*/
  float standard_3_y; /*己方 3 号步兵机器人位置 y 轴坐标，单位：m*/
  float standard_4_x; /*己方 4 号步兵机器人位置 x 轴坐标，单位：m*/
  float standard_4_y; /*己方 4 号步兵机器人位置 y 轴坐标，单位：m*/
  float res_1;        /*保留位*/
  float res_2;        /*保留位*/
};

/**
 * @brief 0x020D 哨兵自主决策相关信息同步。
 *        0x020D sentry autonomous decision information.
 */
struct [[gnu::packed]] SentryInfo
{
  uint32_t exchanged_bullet_num : 11;  /*允许发弹量*/
  uint32_t exchanged_bullet_times : 4; /*成功远程兑换允许发弹量的次数*/
  uint32_t exchanged_blood_times : 4;  /*哨兵机器人成功远程兑换血量的次数*/
  uint32_t could_risen_free : 1;       /*当前是否可以确认免费复活*/
  uint32_t could_risen_exchanged : 1;  /*哨兵机器人当前是否可以兑换立即复活*/
  uint32_t risen_cost : 10;            /*哨兵机器人当前若兑换立即复活需要花费的金币数*/
  uint32_t res1 : 1;                   /*保留位*/

  uint16_t out_of_combat : 1;
  uint16_t team_bullet_allowance : 11;
  uint16_t current_state : 2;
  uint16_t own_mech_state : 1;
  uint16_t enhanced_state : 1;
  uint8_t attack_time;
  uint8_t defend_time;
  uint8_t move_time;
  uint8_t reserved_time;
  uint8_t enhanced_attack_time;
  uint8_t enhanced_defend_time;
  uint8_t enhanced_move_time;
  uint8_t reserved_enhanced_time;
};

/**
 * @brief 0x0207 实时射击数据，弹丸发射后发送。
 *        0x0207 real-time shooting data, sent after a projectile is fired.
 */
struct [[gnu::packed]] LauncherData
{
  uint8_t bullet_type;   /* 弹丸类型 */
  uint8_t launcherer_id; /* 发射机构 ID */
  uint8_t bullet_freq;   /* 弹丸射速 Hz */
  float bullet_speed;    /* 弹丸初速度 m/s */
};

// EC integration protocol 2026-12-23, sections 3.7 and 4.5.
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(float) == 4 && std::numeric_limits<float>::is_iec559);

/**
 * @brief 哨兵决策摘要，310 字节，未提供的客户端扩展字段留零。
 *        310-byte decision payload. Client-only extensions without a source stay zero.
 */
struct [[gnu::packed]] SentryRefereePack
{
  uint8_t referee_alive;
  uint8_t game_progress;
  uint16_t stage_remain_time;
  uint8_t robot_level;
  uint16_t remain_hp;
  uint16_t max_hp;
  uint16_t exchanged_bullet_num;
  uint16_t exchanged_bullet_times;
  uint16_t exchanged_blood_times;
  uint8_t current_state;
  uint8_t own_mech_state;
  uint8_t out_of_combat;
  uint16_t team_allowance_left;
  uint8_t posture_strengthened;
  uint8_t attack_pose_remain_s;
  uint8_t defence_pose_remain_s;
  uint8_t move_pose_remain_s;
  uint8_t strengthened_attack_remain_s;
  uint8_t strengthened_defence_remain_s;
  uint8_t strengthened_move_remain_s;
  uint16_t bullet_17_remain;
  uint16_t ally_base_hp;
  uint16_t ally_1_hp;
  uint16_t ally_3_hp;
  uint16_t ally_4_hp;
  uint16_t ally_7_hp;
  uint16_t enemy_base_hp;
  uint16_t outpost_r_hp;
  uint16_t outpost_b_hp;
  int16_t damage_difference;
  uint16_t remaining_gold_coin;
  uint16_t ally_control_degree;
  uint16_t enemy_control_degree;
  uint8_t supply_zone_active;
  uint8_t small_energy_state;
  uint8_t big_energy_state;
  uint8_t fortress_r_state;
  uint8_t fortress_b_state;
  uint8_t base_gain_r_state;
  uint8_t base_gain_b_state;
  uint8_t own_highland_gain;
  uint8_t central_highland_r_state;
  uint8_t central_highland_b_state;
  uint8_t outpost_gain_r_state;
  uint8_t outpost_gain_b_state;
  uint8_t outpost_r_control;
  uint8_t outpost_b_control;
  uint8_t base_r_control;
  uint8_t base_b_control;
  float heavy_x;
  float heavy_y;
  float standard_3_x;
  float standard_3_y;
  float standard_4_x;
  float standard_4_y;
  float map_target_x;
  float map_target_y;
  float enemy_x[4];
  float enemy_y[4];
  uint16_t enemy_hp[4];
  uint16_t enemy_bullet_17_remain[4];
  uint8_t enemy_healing_buff[4];
  uint16_t enemy_cooling_buff[4];
  uint8_t enemy_defence_buff[4];
  uint8_t enemy_neg_defence[4];
  uint16_t enemy_attack_buff[4];
  uint8_t enemy_major_status[4];
  uint8_t enemy_sentry_posture;
  uint16_t enemy_coins_remaining;
  uint16_t enemy_coins_cumulative;
  uint32_t total_damage_ally;
  uint32_t total_damage_enemy;
  int32_t ally_1_bullet_remaining;
  int32_t ally_3_bullet_remaining;
  int32_t ally_4_bullet_remaining;
  uint8_t ally_base_status;
  uint8_t ally_base_shield;
  uint8_t enemy_base_status;
  uint8_t enemy_base_shield;
  uint8_t ally_fortress_mechanism_active;
  int32_t ally_fortress_mechanism_time;
  uint8_t enemy_fortress_mechanism_active;
  int32_t enemy_fortress_mechanism_time;
  uint8_t outpost_r_mechanism_active;
  int32_t outpost_r_mechanism_time;
  uint8_t outpost_b_mechanism_active;
  int32_t outpost_b_mechanism_time;
  uint8_t r_mechanism_active;
  int32_t r_mechanism_time;
  uint8_t b_mechanism_active;
  int32_t b_mechanism_time;
  uint32_t injury_total_damage;
  uint16_t injury_killer_robot_id;
  uint32_t out_of_combat_countdown;
  uint8_t can_remote_heal;
  uint8_t can_remote_ammo;
  uint16_t buff_robot_id;
  uint8_t buff_type;
  int32_t buff_level;
  uint32_t buff_max_time;
  uint32_t buff_left_time;
  uint32_t tech_core_max_difficulty;
  uint32_t tech_core_basic_state;
  uint32_t tech_core_putin_state;
  uint32_t tech_core_move_state;
  uint32_t tech_core_rotate_state;
  uint32_t enemy_tech_core_status;
  uint32_t tech_core_remain_time_all;
  uint32_t tech_core_remain_time_step;
  uint8_t latest_event_id;
  uint8_t latest_event_param_1;
  uint8_t latest_event_param_2;
  uint16_t self_17mm_barrel_heat;
  uint16_t self_shooter_barrel_heat_limit;
  uint16_t self_shooter_barrel_cooling_value;
  uint16_t self_cooling_buff;
};

struct [[gnu::packed]] AutoAimRobotStatus
{
  uint8_t robot_id;
  uint8_t robot_level;
  uint16_t remain_hp;
  uint16_t max_hp;
  uint16_t shooter_cooling_value;
  uint16_t shooter_heat_limit;
  uint16_t chassis_power_limit;
  uint8_t power_gimbal_output : 1;
  uint8_t power_chassis_output : 1;
  uint8_t power_launcher_output : 1;
  uint8_t reserved : 5;
};

struct [[gnu::packed]] AutoAimSentryInfo
{
  uint32_t exchanged_bullet_num : 11;
  uint32_t exchanged_bullet_times : 4;
  uint32_t exchanged_blood_times : 4;
  uint32_t could_risen_free : 1;
  uint32_t could_risen_exchanged : 1;
  uint32_t risen_cost : 10;
  uint32_t res1 : 1;
  uint32_t current_state : 2;
  uint32_t own_mech_state : 1;
  uint32_t res2 : 1;
  uint32_t reserved : 4;
};

struct [[gnu::packed]] AutoAimRFID
{
  uint32_t own_base : 1;
  uint32_t own_highland_center : 1;
  uint32_t enemy_highland_center : 1;
  uint32_t own_trapezium : 1;
  uint32_t enemy_trapezium : 1;
  uint32_t own_slope_before_r1b1 : 1;
  uint32_t own_slope_after_r1b1 : 1;
  uint32_t enemy_slope_before_r4b4 : 1;
  uint32_t enemy_slope_after_r4b4 : 1;
  uint32_t own_terrain_crossing_up_r2b2 : 1;
  uint32_t own_terrain_crossing_down_r2b2 : 1;
  uint32_t enemy_terrain_crossing_up_r2b2 : 1;
  uint32_t enemy_terrain_crossing_down_r2b2 : 1;
  uint32_t own_terrain_crossing_up_r3b3 : 1;
  uint32_t own_terrain_crossing_down_r3b3 : 1;
  uint32_t enemy_terrain_crossing_up_r3b3 : 1;
  uint32_t enemy_terrain_crossing_down_r3b3 : 1;
  uint32_t own_fortress : 1;
  uint32_t own_outpost : 1;
  uint32_t own_blood_supply_unoverlapping : 1;
  uint32_t own_blood_supply_overlapping : 1;
  uint32_t own_assemble : 1;
  uint32_t enemy_assemble : 1;
  uint32_t center_resource_rmul : 1;
  uint32_t enemy_fortress : 1;
  uint32_t enemy_outpost : 1;
  uint32_t own_tunnel_cross_down : 1;
  uint32_t own_tunnel_cross_up : 1;
  uint32_t own_tunnel_trapezium_down : 1;
  uint32_t own_tunnel_trapezium_up : 1;
  uint32_t enemy_tunnel_cross_down : 1;
  uint32_t enemy_tunnel_cross_up : 1;
  uint32_t enemy_tunnel_trapezium_down : 1;
  uint32_t enemy_tunnel_trapezium_up : 1;
  uint32_t reserved : 6;
};

struct [[gnu::packed]] AutoAimRobotPosForSentry
{
  float hero_x, hero_y;
  float engineer_x, engineer_y;
  float standard_3_x, standard_3_y;
  float standard_4_x, standard_4_y;
  float res_1, res_2;
};

struct [[gnu::packed]] AutoAimRobotBuff
{
  uint8_t healing_buff;
  uint16_t cooling_acc;
  uint8_t defense_buff;
  uint8_t vulnerability_buff;
  uint16_t attack_buff;
  uint8_t percent_125_remain_energy : 1;
  uint8_t percent_100_remain_energy : 1;
  uint8_t percent_50_remain_energy : 1;
  uint8_t percent_30_remain_energy : 1;
  uint8_t percent_15_remain_energy : 1;
  uint8_t percent_5_remain_energy : 1;
  uint8_t percent_1_remain_energy : 1;
  uint8_t reserved : 1;
};

struct [[gnu::packed]] AutoAimRobotDamage
{
  uint8_t armor_id : 4;
  uint8_t damage_type : 4;
};

struct [[gnu::packed]] AutoAimRadarMarkProgress
{
  uint8_t mark_enemy_hero_state : 1;
  uint8_t mark_enemy_engineer_state : 1;
  uint8_t mark_enemy_standard_3_state : 1;
  uint8_t mark_enemy_standard_4_state : 1;
  uint8_t mark_enemy_sentry_state : 1;
  uint8_t mark_own_hero_state : 1;
  uint8_t mark_own_engineer_state : 1;
  uint8_t mark_own_standard_3_state : 1;
  uint8_t mark_own_standard_4_state : 1;
  uint8_t mark_own_sentry_state : 1;
  uint8_t reserved : 6;
};

/**
 * @brief 自瞄与哨兵复活判断共用的 117 字节摘要。
 *        117-byte summary shared by auto-aim and sentry revival checks.
 */
struct [[gnu::packed]] RobotGameRefereePack
{
  AutoAimRobotStatus robot_status;
  GameStatus game_status;
  AutoAimSentryInfo sentry_info;
  AutoAimRFID rfid;
  uint16_t bullet_17_remain;
  uint16_t our_outpose;  // 己方前哨站血量 / Allied outpost HP
  uint16_t red_base;     // 己方基地血量 / Allied base HP for either team
  AutoAimRobotPosForSentry sentry_pos;
  RobotPOS robot_pos;
  uint16_t launcher_17_heat;
  uint16_t launcher_42_heat;
  LauncherData launcher_data;
  uint16_t shot_seq;
  AutoAimRobotBuff robot_buff;
  AutoAimRadarMarkProgress radar_mark;
  AutoAimRobotDamage robot_damage;
  uint8_t hurt_seq;
};

static_assert(sizeof(SentryRefereePack) == 310);
static_assert(offsetof(SentryRefereePack, heavy_x) == 69);
static_assert(offsetof(SentryRefereePack, enemy_x) == 101);
static_assert(offsetof(SentryRefereePack, enemy_hp) == 133);
static_assert(offsetof(SentryRefereePack, total_damage_ally) == 186);
static_assert(offsetof(SentryRefereePack, self_17mm_barrel_heat) == 302);
static_assert(offsetof(SentryRefereePack, self_cooling_buff) == 308);
static_assert(sizeof(AutoAimRobotStatus) == 13);
static_assert(sizeof(AutoAimSentryInfo) == 5);
static_assert(sizeof(AutoAimRFID) == 5);
static_assert(sizeof(RobotGameRefereePack) == 117);
static_assert(offsetof(RobotGameRefereePack, robot_status) == 0);
static_assert(offsetof(RobotGameRefereePack, game_status) == 13);
static_assert(offsetof(RobotGameRefereePack, sentry_info) == 24);
static_assert(offsetof(RobotGameRefereePack, rfid) == 29);
static_assert(offsetof(RobotGameRefereePack, bullet_17_remain) == 34);
static_assert(offsetof(RobotGameRefereePack, our_outpose) == 36);
static_assert(offsetof(RobotGameRefereePack, red_base) == 38);
static_assert(offsetof(RobotGameRefereePack, sentry_pos) == 40);
static_assert(offsetof(RobotGameRefereePack, robot_pos) == 80);
static_assert(offsetof(RobotGameRefereePack, launcher_17_heat) == 92);
static_assert(offsetof(RobotGameRefereePack, launcher_42_heat) == 94);
static_assert(offsetof(RobotGameRefereePack, launcher_data) == 96);
static_assert(offsetof(RobotGameRefereePack, shot_seq) == 103);
static_assert(offsetof(RobotGameRefereePack, robot_buff) == 105);
static_assert(offsetof(RobotGameRefereePack, radar_mark) == 113);
static_assert(offsetof(RobotGameRefereePack, robot_damage) == 115);
static_assert(offsetof(RobotGameRefereePack, hurt_seq) == 116);
}  // namespace RefereeTypes
