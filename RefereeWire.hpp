#pragma once

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

#include "RefereeTypes.hpp"

// EC integration protocol 2026-12-23, sections 3.7 and 4.5.
// Both payloads are independent of the internal 2027 referee summary.
namespace RefereeWire
{
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(float) == 4 && std::numeric_limits<float>::is_iec559);

struct [[gnu::packed]] RefereePackWire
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

struct [[gnu::packed]] RobotStatus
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

using GameStatus = RefereeTypes::GameStatus;

struct [[gnu::packed]] SentryInfo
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

struct [[gnu::packed]] RFID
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

struct [[gnu::packed]] RobotPosForSentry
{
  float hero_x, hero_y;
  float engineer_x, engineer_y;
  float standard_3_x, standard_3_y;
  float standard_4_x, standard_4_y;
  float res_1, res_2;
};

using RobotPOS = RefereeTypes::RobotPOS;

struct [[gnu::packed]] RobotBuff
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

struct [[gnu::packed]] RobotDamage
{
  uint8_t armor_id : 4;
  uint8_t damage_type : 4;
};

struct [[gnu::packed]] LauncherData
{
  uint8_t bullet_type;
  uint8_t launcherer_id;
  uint8_t bullet_freq;
  float bullet_speed;
};

struct [[gnu::packed]] RadarMarkProgress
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

struct [[gnu::packed]] RobotGameRefereePack
{
  RobotStatus robot_status;
  GameStatus game_status;
  SentryInfo sentry_info;
  RFID rfid;
  uint16_t bullet_17_remain;
  uint16_t our_outpose;
  uint16_t red_base;
  RobotPosForSentry sentry_pos;
  RobotPOS robot_pos;
  uint16_t launcher_17_heat;
  uint16_t launcher_42_heat;
  LauncherData launcher_data;
  uint16_t shot_seq;
  RobotBuff robot_buff;
  RadarMarkProgress radar_mark;
  RobotDamage robot_damage;
  uint8_t hurt_seq;
};

static_assert(sizeof(RefereePackWire) == 310);
static_assert(offsetof(RefereePackWire, heavy_x) == 69);
static_assert(offsetof(RefereePackWire, enemy_x) == 101);
static_assert(offsetof(RefereePackWire, enemy_hp) == 133);
static_assert(offsetof(RefereePackWire, total_damage_ally) == 186);
static_assert(offsetof(RefereePackWire, self_17mm_barrel_heat) == 302);
static_assert(offsetof(RefereePackWire, self_cooling_buff) == 308);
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

// Only the UART parser calls Update(), once per accepted frame. In particular, neither
// a timer tick nor a byte-for-byte repeat of an unrelated frame is a shot/hit event.
class Converter
{
 public:
  Converter() { ResetMatch(); }

  template <typename Id, typename Data>
  void Update(Id command, const Data& data, uint32_t now)
  {
    auto& d = decision_;
    auto& a = aim_;
    switch (command)
    {
      case Id::REF_CMD_ID_GAME_STATUS:
        if (d.game_progress >= 4 && data.game_status.game_progress <= 1)
        {
          // Clear previous-match positions, targets, exchange feedback and radar data.
          ResetMatch();
        }
        a.game_status = data.game_status;
        d.game_progress = a.game_status.game_progress;
        d.stage_remain_time = a.game_status.stage_remain_time;
        break;
      case Id::REF_CMD_ID_ROBOT_STATUS:
      {
        const auto& s = data.robot_status;
        a.robot_status = {s.robot_id,
                          s.robot_level,
                          s.remain_hp,
                          s.max_hp,
                          s.shooter_cooling_value,
                          s.shooter_heat_limit,
                          s.chassis_power_limit,
                          s.power_gimbal_output,
                          s.power_chassis_output,
                          s.power_launcher_output,
                          0};
        d.robot_level = s.robot_level;
        d.remain_hp = s.remain_hp;
        d.max_hp = s.max_hp;
        d.self_shooter_barrel_heat_limit = s.shooter_heat_limit;
        d.self_shooter_barrel_cooling_value = s.shooter_cooling_value;
        UpdateSide();
        break;
      }
      case Id::REF_CMD_ID_GAME_ROBOT_HP:
      {
        const auto& hp = data.game_robot_hp;
        d.ally_base_hp = a.red_base = hp.ally_base_hp;
        d.ally_1_hp = hp.ally_heavy_hp;
        d.ally_3_hp = hp.ally_3_hp;
        d.ally_4_hp = hp.ally_4_hp;
        d.ally_7_hp = hp.ally_sentry_hp;
        d.enemy_base_hp = hp.enemy_base_hp;
        d.outpost_r_hp = hp.outpost_r_hp;
        d.outpost_b_hp = hp.outpost_b_hp;
        d.damage_difference = hp.damage_difference;
        d.ally_control_degree = hp.ally_control_degree;
        d.enemy_control_degree = hp.enemy_control_degree;
        UpdateSide();
        break;
      }
      case Id::REF_CMD_ID_FIELD_EVENTS:
        UpdateField(data.field_event.event_data, data.field_event.event_data_2);
        break;
      case Id::REF_CMD_ID_SENTRY_DECISION:
      {
        const auto& s = data.sentry_decision;
        // 0x020D reports four-bit confirmations. Never substitute a requested purchase.
        d.exchanged_bullet_num = s.exchanged_bullet_num;
        d.exchanged_bullet_times = s.exchanged_bullet_times;
        d.exchanged_blood_times = s.exchanged_blood_times;
        d.current_state = s.current_state == 0 ? 3 : s.current_state;
        d.own_mech_state = s.own_mech_state;
        d.out_of_combat = s.out_of_combat;
        d.team_allowance_left = s.team_bullet_allowance;
        d.posture_strengthened = s.enhanced_state;
        d.attack_pose_remain_s = s.attack_time;
        d.defence_pose_remain_s = s.defend_time;
        d.move_pose_remain_s = s.move_time;
        d.strengthened_attack_remain_s = s.enhanced_attack_time;
        d.strengthened_defence_remain_s = s.enhanced_defend_time;
        d.strengthened_move_remain_s = s.enhanced_move_time;
        a.sentry_info = {s.exchanged_bullet_num,
                         s.exchanged_bullet_times,
                         s.exchanged_blood_times,
                         s.could_risen_free,
                         s.could_risen_exchanged,
                         s.risen_cost,
                         0,
                         d.current_state,
                         s.own_mech_state,
                         0,
                         0};
        break;
      }
      case Id::REF_CMD_ID_BULLET_REMAINING:
        d.bullet_17_remain = a.bullet_17_remain = data.bullet_remain.bullet_17_remain;
        d.remaining_gold_coin = data.bullet_remain.coin_remain;
        break;
      case Id::REF_CMD_ID_POWER_HEAT_DATA:
        d.self_17mm_barrel_heat = a.launcher_17_heat =
            data.power_heat.launcher_id1_17_heat;
        a.launcher_42_heat = data.power_heat.launcher_42_heat;
        break;
      case Id::REF_CMD_ID_ROBOT_BUFF:
      {
        const auto& b = data.robot_buff;
        d.self_cooling_buff = b.cooling_acc;
        // The 2027 frame no longer includes the legacy energy flags.
        a.robot_buff.healing_buff = b.healing_buff;
        a.robot_buff.cooling_acc = b.cooling_acc;
        a.robot_buff.defense_buff = b.defense_buff;
        a.robot_buff.vulnerability_buff = b.vulnerability_buff;
        a.robot_buff.attack_buff = b.attack_buff;
        break;
      }
      case Id::REF_CMD_ID_ROBOT_DMG:
        a.robot_damage = {data.robot_damage.armor_id, data.robot_damage.damage_type};
        ++a.hurt_seq;
        break;
      case Id::REF_CMD_ID_LAUNCHER_DATA:
      {
        const auto& l = data.launcher_data;
        a.launcher_data = {l.bullet_type, l.launcherer_id, l.bullet_freq, l.bullet_speed};
        ++a.shot_seq;
        break;
      }
      case Id::REF_CMD_ID_RFID:
        rfid_ = data.rfid;
        UpdateSide();
        break;
      case Id::REF_CMD_ID_RADAR_MARK:
      {
        const auto& m = data.radar_mark_progress;
        a.radar_mark.mark_enemy_hero_state = m.mark_enemy_heavy_state;
        a.radar_mark.mark_enemy_standard_3_state = m.mark_enemy_standard_3_state;
        a.radar_mark.mark_enemy_standard_4_state = m.mark_enemy_standard_4_state;
        a.radar_mark.mark_enemy_sentry_state = m.mark_enemy_sentry_state;
        a.radar_mark.mark_own_hero_state = m.mark_own_heavy_state;
        a.radar_mark.mark_own_standard_3_state = m.mark_own_standard_3_state;
        a.radar_mark.mark_own_standard_4_state = m.mark_own_standard_4_state;
        a.radar_mark.mark_own_sentry_state = m.mark_own_sentry_state;
        break;
      }
      case Id::REF_CMD_ID_ROBOT_POS:
        a.robot_pos = data.robot_pos;
        break;
      case Id::REF_CMD_ID_ROBOT_POS_TO_SENTRY:
      {
        const auto& p = data.sentry_pos;
        a.sentry_pos = {
            p.heavy_x,      p.heavy_y,      0, 0, p.standard_3_x, p.standard_3_y,
            p.standard_4_x, p.standard_4_y, 0, 0};
        ally_ms_ = now;
        const auto HEAVY = Position(p.heavy_x, p.heavy_y);
        const auto THIRD = Position(p.standard_3_x, p.standard_3_y);
        const auto FOURTH = Position(p.standard_4_x, p.standard_4_y);
        d.heavy_x = HEAVY.x;
        d.heavy_y = HEAVY.y;
        d.standard_3_x = THIRD.x;
        d.standard_3_y = THIRD.y;
        d.standard_4_x = FOURTH.x;
        d.standard_4_y = FOURTH.y;
        break;
      }
      case Id::REF_CMD_ID_CLIENT_MAP:
      {
        const auto& m = data.client_map;
        const bool VALID = m.robot_id == 0 && ValidPoint(m.position_x, m.position_y);
        d.map_target_x = VALID ? m.position_x : 0;
        d.map_target_y = VALID ? m.position_y : 0;
        break;
      }
      case Id::REF_CMD_ID_MAP_ROBOT_DATA:
        UpdateEnemies(data.map_robot_data, now);
        break;
      case Id::REF_CMD_ID_RADAR_ENEMY_POS:
        UpdateEnemies(data.radar_enemy_robot_pos, now);
        break;
      case Id::REF_CMD_ID_RADAR_ENEMY_HP:
      {
        const auto& h = data.radar_enemy_robot_hp;
        d.enemy_hp[0] = h.enemy_heavy_hp;
        d.enemy_hp[1] = h.enemy_infantry_3_hp;
        d.enemy_hp[2] = h.enemy_infantry_4_hp;
        d.enemy_hp[3] = h.enemy_sentry_hp;
        break;
      }
      case Id::REF_CMD_ID_RADAR_ENEMY_BULLET:
      {
        const auto& b = data.radar_enemy_bullet;
        d.enemy_bullet_17_remain[0] = b.enemy_heavy_bullet;
        d.enemy_bullet_17_remain[1] = b.enemy_infantry_3_bullet;
        d.enemy_bullet_17_remain[2] = b.enemy_infantry_4_bullet;
        d.enemy_bullet_17_remain[3] = b.enemy_sentry_bullet;
        break;
      }
      case Id::REF_CMD_ID_RADAR_ENEMY_INFO:
        d.enemy_coins_remaining = data.radar_enemy_state.enemy_remain_coins;
        d.enemy_coins_cumulative = data.radar_enemy_state.enemy_coins_total;
        break;
      case Id::REF_CMD_ID_RADAR_ENEMY_BUFF:
      {
        const auto& b = data.radar_robot_buff;
        UpdateBuff(0, b.enemy_heavy_health, b.enemy_heavy_heat, b.enemy_heavy_protection,
                   b.enemy_heavy_neg_protection, b.enemy_heavy_attact,
                   b.enemy_heavy_status);
        UpdateBuff(1, b.enemy_infantry_3_health, b.enemy_infantry_3_heat,
                   b.enemy_infantry_3_protection, b.enemy_infantry_3_neg_protection,
                   b.enemy_infantry_3_attact, b.enemy_infantry_3_status);
        UpdateBuff(2, b.enemy_infantry_4_health, b.enemy_infantry_4_heat,
                   b.enemy_infantry_4_protection, b.enemy_infantry_4_neg_protection,
                   b.enemy_infantry_4_attact, b.enemy_infantry_4_status);
        UpdateBuff(3, b.enemy_sentry_health, b.enemy_sentry_heat,
                   b.enemy_sentry_protection, b.enemy_sentry_neg_protection,
                   b.enemy_sentry_attact, b.enemy_sentry_status);
        d.enemy_sentry_posture = b.enemy_sentry_state >= 1 && b.enemy_sentry_state <= 6
                                     ? b.enemy_sentry_state
                                     : UINT8_MAX;
        break;
      }
      default:
        break;
    }
  }

  RobotGameRefereePack& AutoAim() { return aim_; }

  void Snapshot(RefereePackWire& out, uint32_t now, bool alive)
  {
    if (now - ally_ms_ > 1000U)
    {
      ClearAllies();
    }
    if (now - enemy_ms_ > 1000U)
    {
      for (size_t i = 0; i < 4; ++i)
      {
        decision_.enemy_x[i] = decision_.enemy_y[i] = UNKNOWN;
      }
    }
    decision_.referee_alive = alive;
    out = decision_;
  }

 private:
  void ResetMatch()
  {
    const auto SHOTS = aim_.shot_seq;
    const auto HITS = aim_.hurt_seq;
    decision_ = {};
    aim_ = {};
    aim_.shot_seq = SHOTS;
    aim_.hurt_seq = HITS;
    rfid_ = {};
    field_received_ = false;
    decision_.current_state = 3;
    aim_.sentry_info.current_state = 3;
    decision_.team_allowance_left = UINT16_MAX;
    decision_.enemy_sentry_posture = UINT8_MAX;
    ClearAllies();
    for (size_t i = 0; i < 4; ++i)
    {
      decision_.enemy_x[i] = decision_.enemy_y[i] = UNKNOWN;
      decision_.enemy_hp[i] = decision_.enemy_bullet_17_remain[i] = UINT16_MAX;
      decision_.enemy_major_status[i] = UINT8_MAX;
    }
  }

  static constexpr float UNKNOWN = std::numeric_limits<float>::quiet_NaN();
  struct Point
  {
    float x, y;
  };

  static bool ValidPoint(float x, float y)
  {
    return std::isfinite(x) && std::isfinite(y) && x >= 0 && y >= 0 && (x != 0 || y != 0);
  }

  static Point Position(float x, float y)
  {
    return ValidPoint(x, y) ? Point{x, y} : Point{UNKNOWN, UNKNOWN};
  }

  void ClearAllies()
  {
    decision_.heavy_x = decision_.heavy_y = UNKNOWN;
    decision_.standard_3_x = decision_.standard_3_y = UNKNOWN;
    decision_.standard_4_x = decision_.standard_4_y = UNKNOWN;
  }

  template <typename Positions>
  void UpdateEnemies(const Positions& p, uint32_t now)
  {
    // Both 0x0305 and 0x0A01 carry all four pairs in centimetres.
    const auto SET = [this](size_t i, uint16_t x, uint16_t y)
    {
      const auto POINT = (x == UINT16_MAX || y == UINT16_MAX)
                             ? Point{UNKNOWN, UNKNOWN}
                             : Position(x / 100.0f, y / 100.0f);
      decision_.enemy_x[i] = POINT.x;
      decision_.enemy_y[i] = POINT.y;
    };
    SET(0, p.enemy_heavy_x, p.enemy_heavy_y);
    SET(1, p.enemy_infantry_3_x, p.enemy_infantry_3_y);
    SET(2, p.enemy_infantry_4_x, p.enemy_infantry_4_y);
    SET(3, p.enemy_sentry_x, p.enemy_sentry_y);
    enemy_ms_ = now;
  }

  void UpdateBuff(size_t i, uint8_t healing, uint16_t cooling, uint8_t defence,
                  uint8_t negative, uint16_t attack, uint8_t status)
  {
    decision_.enemy_healing_buff[i] = healing;
    decision_.enemy_cooling_buff[i] = cooling;
    decision_.enemy_defence_buff[i] = defence;
    decision_.enemy_neg_defence[i] = negative;
    decision_.enemy_attack_buff[i] = attack;
    decision_.enemy_major_status[i] = status <= 3 ? status : UINT8_MAX;
  }

  void UpdateField(uint32_t f, uint32_t g)
  {
    // 2027 table 1-9. Preserve fixed field sides and the "unobserved" codes 3/4.
    auto& d = decision_;
    d.supply_zone_active = f & 1;
    d.small_energy_state = (f >> 1) & 3;
    d.big_energy_state = (f >> 3) & 3;
    d.fortress_r_state = (f >> 5) & 7;
    d.fortress_b_state = (f >> 8) & 7;
    d.base_gain_r_state = (f >> 11) & 7;
    d.base_gain_b_state = (f >> 14) & 7;
    d.own_highland_gain = (f >> 17) & 1;
    d.central_highland_r_state = (f >> 18) & 3;
    d.central_highland_b_state = (f >> 20) & 3;
    d.outpost_gain_r_state = (f >> 22) & 7;
    d.outpost_gain_b_state = (f >> 25) & 7;
    d.outpost_r_control = (f >> 28) & 3;
    d.outpost_b_control = (f >> 30) & 3;
    d.base_r_control = g & 3;
    d.base_b_control = (g >> 2) & 3;
    field_received_ = true;
    UpdateSide();
  }

  void UpdateSide()
  {
    const bool RED = aim_.robot_status.robot_id == 7;
    const bool BLUE = aim_.robot_status.robot_id == 107;
    aim_.our_outpose = RED ? decision_.outpost_r_hp : (BLUE ? decision_.outpost_b_hp : 0);
    // GlobalUnitStatus expresses control relative to each base's original owner.
    if (field_received_ && (RED || BLUE))
    {
      const auto OWN = RED ? decision_.base_r_control : decision_.base_b_control;
      const auto ENEMY = RED ? decision_.base_b_control : decision_.base_r_control;
      decision_.ally_base_shield = OWN == 0 ? 1 : (OWN == 2 ? 2 : 0);
      decision_.enemy_base_shield = ENEMY == 2 ? 1 : (ENEMY == 1 ? 2 : 0);
    }
    else
    {
      decision_.ally_base_shield = decision_.enemy_base_shield = 0;
    }
    // 2027 table 1-19 -> legacy RFID. Map only equivalent locations. New middle
    // zones, removed slopes, engineer and ambiguous supply subdivisions stay clear.
    const uint32_t F = rfid_.rfid_status;
    const uint16_t G = rfid_.rfid_status_2;
    auto& r = aim_.rfid;
    const auto BIT = [F](unsigned bit) { return (F >> bit) & 1U; };
    r.own_base = RED ? BIT(2) : (BLUE && BIT(3));
    r.own_highland_center = RED ? BIT(6) : (BLUE && BIT(7));
    r.enemy_highland_center = RED ? BIT(7) : (BLUE && BIT(6));
    r.own_fortress = RED ? BIT(4) : (BLUE && BIT(5));
    r.enemy_fortress = RED ? BIT(5) : (BLUE && BIT(4));
    r.own_outpost = RED ? BIT(8) : (BLUE && BIT(9));
    r.enemy_outpost = RED ? BIT(9) : (BLUE && BIT(8));
    r.own_assemble = BIT(1);
    r.center_resource_rmul = BIT(13);
    r.own_terrain_crossing_down_r2b2 = BIT(14);
    r.own_terrain_crossing_up_r2b2 = BIT(15);
    r.enemy_terrain_crossing_down_r2b2 = BIT(16);
    r.enemy_terrain_crossing_up_r2b2 = BIT(17);
    r.own_terrain_crossing_down_r3b3 = BIT(18);
    r.own_terrain_crossing_up_r3b3 = BIT(19);
    r.enemy_terrain_crossing_down_r3b3 = BIT(20);
    r.enemy_terrain_crossing_up_r3b3 = BIT(21);
    r.own_tunnel_cross_down = BIT(22);
    r.own_tunnel_cross_up = BIT(24);
    r.own_tunnel_trapezium_down = BIT(25);
    r.own_tunnel_trapezium_up = BIT(27);
    r.enemy_tunnel_cross_down = G & 1;
    r.enemy_tunnel_cross_up = (G >> 2) & 1;
    r.enemy_tunnel_trapezium_down = (G >> 3) & 1;
    r.enemy_tunnel_trapezium_up = (G >> 5) & 1;
  }

  // Client-only extensions without a corresponding UART command remain zero.
  RefereePackWire decision_{};
  RobotGameRefereePack aim_{};
  RefereeTypes::RFID rfid_{};
  bool field_received_ = false;
  uint32_t ally_ms_ = 0;
  uint32_t enemy_ms_ = 0;
};
}  // namespace RefereeWire
