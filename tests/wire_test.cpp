#include "test_helpers.hpp"

// Independent byte offsets from sections 3.7 and 4.5 of the EC protocol.
template <class T>
static void put(Bytes& bytes, size_t offset, T value)
{
  assert(offset + sizeof(T) <= bytes.size());
  std::memcpy(bytes.data() + offset, &value, sizeof(T));
}

static void set(Bytes& bytes, size_t offset, const Bytes& part)
{
  assert(offset + part.size() <= bytes.size());
  std::copy(part.begin(), part.end(), bytes.begin() + offset);
}

static float number(const Bytes& bytes, size_t offset)
{
  float value;
  std::memcpy(&value, bytes.data() + offset, sizeof(float));
  return value;
}

static const Bytes& snapshot()
{
  LibXR::Timer::tick();
  return LibXR::Topic::messages.at("sentry_ref");
}

int main()
{
  LibXR::UART uart;
  const Referee::Param PARAM{1536,
                             115200,
                             "chassis_ref",
                             "launcher_ref",
                             "robot_game_ref",
                             "radar_ref",
                             LibXR::Thread::Priority::MEDIUM};
  Referee ref(uart, PARAM, "sentry_ref");
  auto& messages = LibXR::Topic::messages;
  LibXR::Timer::tick();
  assert(messages.empty());

  LibXR::Timebase::now = UINT32_MAX - 500;
  const Bytes GAME{0x41, 0x23, 1, 1, 2, 3, 4, 5, 6, 7, 8};
  assert(receive(ref, uart, 0x0001, GAME));
  LibXR::Timer::tick();
  assert(!messages.contains("sentry_ref"));
  // Wait for actual purchase feedback before advertising any decision totals.
  assert(receive(ref, uart, 0x020D, Bytes(14)));
  const auto& first = snapshot();
  assert(first.size() == 310 && first[15] == 3 && first[18] == 0 && first[19] == 0);
  assert(first[304] == 0 && first[305] == 0);
  for (size_t i = 69; i < 133; i += 4)
  {
    if (i == 93 || i == 97)
    {
      assert(number(first, i) == 0);
    }
    else
    {
      assert(std::isnan(number(first, i)));
    }
  }
  for (size_t i = 133; i < 149; ++i)
  {
    assert(first[i] == 255);
  }
  for (size_t i = 177; i < 182; ++i)
  {
    assert(first[i] == 255);
  }

  // Deliberately deliver side-dependent data before 0x0201.
  assert(receive(ref, uart, 0x0003, {1, 0, 99, 0, 3,  0, 4,  0, 0xFE, 0xFF, 7,  0,
                                     8, 0, 9,  0, 10, 0, 11, 0, 12,   0,    13, 0}));
  assert(receive(ref, uart, 0x0209, {0x2A, 1, 0, 0, 0x28, 0}));
  Bytes status{107, 2, 10, 1, 20, 2, 10, 0, 44, 1, 80, 0, 0, 0, 0xF0, 0x41, 5};
  assert(receive(ref, uart, 0x0201, status));
  const auto& aim = messages.at("robot_game_ref");
  assert(aim.size() == 117 && !messages.contains("robot_game_internal"));
  Bytes field(8);
  put(field, 0,
      1U | 2U << 1 | 1U << 3 | 4U << 5 | 3U << 8 | 1U << 11 | 2U << 14 | 1U << 17 |
          2U << 18 | 3U << 20 | 4U << 22 | 2U << 25 | 1U << 28 | 2U << 30);
  field[4] = 1;
  assert(receive(ref, uart, 0x0101, field));
  assert(receive(ref, uart, 0x020D,
                 {0x34, 0x9A, 0x7D, 0xB2, 0x47, 0xE2, 1, 2, 3, 77, 4, 5, 6, 88}));
  assert(receive(ref, uart, 0x0208, {7, 1, 6, 2, 5, 3, 4, 4}));
  assert(receive(ref, uart, 0x0202, {0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 44, 0, 55, 0}));
  const Bytes BUFF{7, 0x23, 1, 8, 9, 0x56, 4};
  assert(receive(ref, uart, 0x0204, BUFF));
  Bytes allies(40);
  for (size_t i = 0; i < 10; ++i)
  {
    put(allies, 4 * i, static_cast<float>(i + 1));
  }
  assert(receive(ref, uart, 0x020B, allies));
  Bytes point(12);
  put(point, 0, 4.25f);
  put(point, 4, 3.25f);
  assert(receive(ref, uart, 0x0303, point));
  assert(receive(ref, uart, 0x0203, point));
  assert(receive(ref, uart, 0x020C, {0xFF, 0xFF}));
  const Bytes SHOT{1, 2, 3, 0, 0, 0xC0, 0x41};
  for (int i = 0; i < 2; ++i)
  {
    assert(receive(ref, uart, 0x0207, SHOT));
    assert(receive(ref, uart, 0x0206, {0x32, 0x45, 0x67, 0, 0, 0, 0}));
  }
  assert(!receive(ref, uart, 0x0206, {0x32}));
  auto bad = frame(0x0207, SHOT);
  bad.back() ^= 1;
  load(uart, bad);
  ref.FindHeader();
  assert(!ref.ParseData());

  const Bytes ENEMIES{100, 0, 200, 0, 99, 99, 99, 99, 0,   0, 50,  0,
                      250, 0, 75,  0, 0,  0,  0,  0,  150, 0, 125, 0};
  assert(receive(ref, uart, 0x0A01, ENEMIES));
  assert(receive(ref, uart, 0x0A02, {0, 0, 99, 0, 3, 1, 4, 1, 88, 0, 7, 1}));
  assert(receive(ref, uart, 0x0A03, {1, 2, 3, 2, 4, 2, 99, 0, 7, 2}));
  assert(receive(ref, uart, 0x0A04, {1, 3, 2, 4, 0, 0, 0, 0, 0, 0, 0, 0}));
  Bytes radar(47);
  for (size_t i = 0; i < 4; ++i)
  {
    const uint8_t N = i + 1;
    set(radar, (i == 0 ? 0 : i + 1) * 7, {N, 2, N, 3, 4, 5, N});
  }
  set(radar, 35, {6, 0, 99, 1, 2, 3});
  assert(receive(ref, uart, 0x0A05, radar));

  Bytes expected(117);
  set(expected, 0, {107, 2, 10, 1, 20, 2, 10, 0, 44, 1, 80, 0, 5});
  set(expected, 13, GAME);
  set(expected, 24, {0x34, 0x9A, 0x7D, 0x32, 6});
  set(expected, 29, {1, 0, 0x22, 2, 3});
  set(expected, 34, {7, 1, 10, 0, 9, 0});
  set(expected, 40, allies);
  set(expected, 48, Bytes(8));
  set(expected, 72, Bytes(8));
  set(expected, 80, point);
  set(expected, 92, {44, 0, 55, 0});
  set(expected, 96, SHOT);
  expected[103] = 2;
  set(expected, 105, BUFF);
  set(expected, 113, {0xBD, 3, 0x32, 2});
  assert(aim == expected);

  Bytes decision(310);
  set(decision, 0, {1, 4, 0x23, 1, 2,    10, 1, 20, 2, 0x34, 2, 3, 0, 11,
                    0, 2, 1,    1, 0x23, 1,  1, 1,  2, 3,    4, 5, 6});
  set(decision, 27, {7, 1, 9, 0,  1, 0,    3,    0, 4, 0,  7, 0,  11,
                     0, 8, 0, 10, 0, 0xFE, 0xFF, 5, 3, 12, 0, 13, 0});
  set(decision, 53, {1, 2, 1, 4, 3, 1, 2, 1, 2, 3, 4, 2, 1, 2, 1, 0});
  size_t offset = 69;
  for (float v : {1.f, 2.f, 5.f, 6.f, 7.f, 8.f, 4.25f, 3.25f, 1.f, 0.f, 2.5f, 1.5f, 2.f,
                  0.5f, 0.75f, 1.25f})
  {
    put(decision, offset, v);
    offset += 4;
  }
  set(decision, 133, {0, 0, 3, 1, 4, 1, 7, 1, 1, 2, 3, 2, 4, 2, 7, 2});
  set(decision, 149, {1, 2, 3, 4, 2, 1, 2, 2, 2, 3, 2, 4, 3, 3,
                      3, 3, 4, 4, 4, 4, 5, 1, 5, 2, 5, 3, 5, 4});
  set(decision, 177, {0, 1, 2, 3, 6, 1, 3, 2, 4});
  decision[207] = 1;
  decision[209] = 2;
  set(decision, 302, {44, 0, 44, 1, 10, 0, 0x23, 1});
  assert(snapshot() == decision);

  LibXR::Timebase::now += 1000;
  assert(snapshot() == decision);
  LibXR::Timebase::now += 1;
  const auto& stale = snapshot();
  assert(std::isnan(number(stale, 69)) && std::isnan(number(stale, 129)));
  assert(number(stale, 93) == 4.25f);
  LibXR::Timebase::now += 1999;
  assert(snapshot()[0] == 0);
  assert(aim == expected);
  status[0] = 7;
  assert(receive(ref, uart, 0x0201, status));
  assert(aim[36] == 8 && aim[29] == 0 && aim[31] == 0x24 && aim[32] == 1);
  assert(snapshot()[0] == 1 && std::isnan(number(snapshot(), 69)));
  put(point, 4, std::numeric_limits<float>::quiet_NaN());
  assert(receive(ref, uart, 0x0303, point));
  assert(number(snapshot(), 93) == 0 && number(snapshot(), 97) == 0);
  put(allies, 0, -1.f);
  assert(receive(ref, uart, 0x020B, allies));
  assert(std::isnan(number(snapshot(), 73)) && number(snapshot(), 77) == 5);
  Bytes map(48);
  set(map, 0, ENEMIES);
  set(map, 8, {0, 0, 0, 0});
  assert(receive(ref, uart, 0x0305, map));
  assert(std::isnan(number(snapshot(), 105)) && number(snapshot(), 101) == 1);
  assert(receive(ref, uart, 0x020D, Bytes(14)));
  assert(snapshot()[15] == 3 && snapshot()[18] == 0);
  assert(receive(ref, uart, 0x0001, {0x11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}));
  assert(snapshot()[133] == 255 && snapshot()[18] == 255 && aim[103] == 2);

  assert(receive(ref, uart, 0x0201, status));
  // A new robot status may not restore any RFID or outpost data from the last match.
  assert(aim[36] == 0 && aim[38] == 0 && aim[116] == 2);
  for (size_t i = 29; i < 34; ++i)
  {
    assert(aim[i] == 0);
  }

  // 2027 reserves bit 4. Bits 5 and 11 carry the two sentry marks.
  assert(receive(ref, uart, 0x020C, {0x30, 0x08}));
  assert(aim[113] == 0x10 && aim[114] == 0x02);
  auto& payload = ref.robot_game_referee_pack_;
  payload.shot_seq = UINT16_MAX;
  payload.hurt_seq = UINT8_MAX;
  assert(receive(ref, uart, 0x0207, SHOT));
  assert(aim[103] == 0 && aim[104] == 0 && aim[116] == 255);
  assert(receive(ref, uart, 0x0206, Bytes(7)));
  assert(aim[116] == 0);
  // Older products can request a second name for the same 117-byte summary.
  auto old_param = PARAM;
  old_param.referee_robot_game_tp_name = "robot_game_internal";
  Referee alias(uart, old_param, "sentry_ref", "robot_game_ref");
  assert(receive(alias, uart, 0x0201, status));
  assert(messages.at("robot_game_internal") == messages.at("robot_game_ref"));
  assert(messages.at("robot_game_internal").size() == 117);
  assert(receive(alias, uart, 0x0001, GAME));
  assert(receive(alias, uart, 0x020D, Bytes(14)));
  assert(snapshot().size() == 310);
  std::puts("310-byte decision and 117-byte auto-aim payload checks passed");
}
