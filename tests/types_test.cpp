#include <cstddef>
#include <type_traits>

#include "RefereeTypes.hpp"

using Packet = RefereeTypes::RobotGameRefereePack;
static_assert(std::is_trivially_copyable_v<Packet>);
static_assert(std::is_standard_layout_v<Packet>);
static_assert(alignof(Packet) == 1);
static_assert(sizeof(RefereeTypes::RobotStatus) == 17);
static_assert(sizeof(RefereeTypes::GameStatus) == 11);
static_assert(sizeof(RefereeTypes::SentryInfo) == 14);
static_assert(sizeof(RefereeTypes::RFID) == 6);
static_assert(sizeof(RefereeTypes::RobotPosForSentry) == 40);
static_assert(sizeof(RefereeTypes::RobotPOS) == 12);
using Decision = RefereeTypes::SentryRefereePack;
static_assert(std::is_trivially_copyable_v<Decision>);
static_assert(std::is_standard_layout_v<Decision>);
static_assert(alignof(Decision) == 1);
static_assert(sizeof(Decision) == 310);
static_assert(offsetof(Decision, remain_hp) == 5);
static_assert(offsetof(Decision, outpost_r_hp) == 41);
static_assert(offsetof(Decision, ally_control_degree) == 49);
static_assert(offsetof(Decision, enemy_x) == 101);
static_assert(offsetof(Decision, self_cooling_buff) == 308);
static_assert(sizeof(Packet) == 117);
static_assert(offsetof(Packet, robot_status) == 0);
static_assert(offsetof(Packet, game_status) == 13);
static_assert(offsetof(Packet, sentry_info) == 24);
static_assert(offsetof(Packet, rfid) == 29);
static_assert(offsetof(Packet, bullet_17_remain) == 34);
static_assert(offsetof(Packet, our_outpose) == 36);
static_assert(offsetof(Packet, red_base) == 38);
static_assert(offsetof(Packet, sentry_pos) == 40);
static_assert(offsetof(Packet, robot_pos) == 80);
static_assert(offsetof(Packet, launcher_17_heat) == 92);
static_assert(offsetof(Packet, launcher_42_heat) == 94);
static_assert(offsetof(Packet, launcher_data) == 96);
static_assert(offsetof(Packet, shot_seq) == 103);
static_assert(offsetof(Packet, robot_buff) == 105);
static_assert(offsetof(Packet, radar_mark) == 113);
static_assert(offsetof(Packet, robot_damage) == 115);
static_assert(offsetof(Packet, hurt_seq) == 116);
static_assert(offsetof(RefereeTypes::RobotStatus, bullet_speed_limit) == 12);
static_assert(offsetof(RefereeTypes::SentryInfo, attack_time) == 6);
static_assert(offsetof(RefereeTypes::RFID, rfid_status_2) == 4);

int main() { return 0; }
