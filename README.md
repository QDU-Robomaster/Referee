# Referee

RoboMaster 裁判系统（2027 V1.0.0 协议）串口收发模块：解析数据并发布 Topic，发送客户端 UI 与哨兵、雷达决策 / RoboMaster referee system (2027 V1.0.0 protocol) UART Module that parses data, publishes Topics and sends client UI and sentry and radar decisions

## 1. 模块作用 / Purpose

构造时，Referee 按 `baudrate` 配置串口（8N1），创建输出 Topic，并启动线程 `Referee`（栈深 `task_stack_depth_uart`，优先级 `thread_priority_uart`）。线程循环执行：

1. 逐字节读取到起始字节 `0xA5`，读取其余包头并校验 CRC8。串口读取失败时链路状态置为 `OFFLINE`，收到有效包头时置为 `RUNNING`。
2. 读取命令码、数据段与帧尾，校验帧 CRC16，把数据段复制到内部数据集的对应字段：0x0001–0x0311 为机器人与比赛数据，0x0A01–0x0A06 为雷达链路数据，0x0F01 / 0x0F02 为图传信道应答。命令码未知或固定数据段长度不匹配的帧被丢弃；0x0301、0x0310、0x0311 按各自上限检查可变长度。
3. 帧解析成功后发布下文的 Topic。
4. 休眠 1 ms。

当 `cmd` 不为空时，来自图传链路的键鼠数据（0x0304）经单参数的 `CMD::FeedRC()` 以 DR16 输入源（`RC_INPUT_DR16`）写入 CMD，与 `QDU-Robomaster/DR16` 使用同一个输入槽：W / A / S / D 设置底盘 x / y 指令为 ±0.5（按住 Shift 时加倍），鼠标 x / y 位移取反后乘以 1000/32768，作为云台 yaw / pitch 指令，左键开火，控制源为 `CTRL_SOURCE_RC`。`cmd` 为 `nullptr` 时不转发，之后可用 `BindCMD(CMD&)` 绑定。

发送：所有帧带有包头 CRC8、帧 CRC16 与序号，写入由互斥锁串行化。

- `SendFrame(cmd_id, payload)` 与 `SendStudentCmd(data_cmd_id, sender, receiver, payload)`（机器人交互帧，0x0301）。
- 客户端 UI：`FillLine`、`FillRect`、`FillCircle`、`FillEllipse`、`FillArc`、`FillFloat`、`FillInt`、`FillCharacter` 生成图形；`SendUIFigure`、`SendUIFigure2/5/7`、`SendUICharacter`、`SendUILayerDelete` 发送图形；`GetRobotID()` 与 `GetClientID(robot_id)` 给出发送者与接收者 ID。
- 哨兵决策：`SetNeedBullet`、`SetConfirmRevival`、`SetBulletRemote`、`SetHPRemote`、`SetRevivalRemote`、`SetSwitchMode` 更新保存的 0x0120 数据段，`SendSentryPack()` 将其发送给裁判系统服务器；`SendSentryDecision`、`SendRadarDecision`、`SendRadarPack` 发送指定的数据段。
- 图传链路：`SendSetVideoTransChannel(channel)`、`SendQueryVideoTransChannel()`、`SendCustomDataToController(...)`。

At construction, Referee configures the UART with `baudrate` (8N1), creates the output Topics and starts the thread `Referee` (stack depth `task_stack_depth_uart`, priority `thread_priority_uart`). The thread loops:

1. Read byte by byte up to the start byte `0xA5`, read the rest of the header and verify its CRC8. A failed UART read sets the link status to `OFFLINE`; a valid header sets it to `RUNNING`.
2. Read the command ID, data segment and frame tail, verify the frame CRC16 and copy the data segment into the matching field of the internal data set: 0x0001–0x0311 are robot and game data, 0x0A01–0x0A06 are radar link data, 0x0F01 / 0x0F02 are video channel replies. Unknown commands and incorrect fixed payload sizes are rejected. Variable payloads 0x0301, 0x0310 and 0x0311 are bounded separately.
3. After a frame is parsed, publish the Topics listed below.
4. Sleep for 1 ms.

When `cmd` is not null, keyboard and mouse data from the video link (0x0304) is written to CMD through the single-argument `CMD::FeedRC()` with the DR16 input source (`RC_INPUT_DR16`), the same input slot that `QDU-Robomaster/DR16` uses: W / A / S / D set the chassis x / y command to ±0.5 (doubled while Shift is held), the mouse x / y displacement is negated and multiplied by 1000/32768 to give the gimbal yaw / pitch command, the left button fires, and the control source is `CTRL_SOURCE_RC`. With `cmd` set to `nullptr` nothing is forwarded; `BindCMD(CMD&)` can bind one later.

Sending: every frame carries a header CRC8, a frame CRC16 and a sequence number, and writes are serialized by a mutex.

- `SendFrame(cmd_id, payload)` and `SendStudentCmd(data_cmd_id, sender, receiver, payload)` (robot interaction frames, 0x0301).
- Client UI: `FillLine`, `FillRect`, `FillCircle`, `FillEllipse`, `FillArc`, `FillFloat`, `FillInt` and `FillCharacter` build figures; `SendUIFigure`, `SendUIFigure2/5/7`, `SendUICharacter` and `SendUILayerDelete` send them; `GetRobotID()` and `GetClientID(robot_id)` give the sender and receiver IDs.
- Sentry decisions: `SetNeedBullet`, `SetConfirmRevival`, `SetBulletRemote`, `SetHPRemote`, `SetRevivalRemote` and `SetSwitchMode` update the stored 0x0120 data segment, and `SendSentryPack()` sends it to the referee server; `SendSentryDecision`, `SendRadarDecision` and `SendRadarPack` send explicit data segments.
- Video link: `SendSetVideoTransChannel(channel)`, `SendQueryVideoTransChannel()` and `SendCustomDataToController(...)`.

## 2. 共享消息类型 / Shared Message Types

`RefereeTypes.hpp` 同时定义 2027 串口原始数据和两个紧凑摘要。主机端可以直接包含该文件。每帧通过 CRC 和长度校验后，解析分支直接更新对应的摘要字段。

- `RobotGameRefereePack` 共 117 字节，供自瞄和 `SentryProtocol` 共用。有效的 0x0207 和 0x0206 帧分别递增 `shot_seq` 和 `hurt_seq`。
- `SentryRefereePack` 共 310 字节。启用后，从第一帧有效数据开始每 50 ms 发布一次，超过 1 秒的敌我机器人坐标标为 NaN，连续 3 秒未收到有效帧时 `referee_alive` 为 0。

Host subscribers can include `RefereeTypes.hpp` directly. It defines the raw 2027 UART types and the two packed summaries. The parser updates their fields after validating each frame.

- `RobotGameRefereePack` (117 bytes) is shared by auto-aim and `SentryProtocol`. Each valid 0x0207 or 0x0206 frame increments `shot_seq` or `hurt_seq`, respectively.
- `SentryRefereePack` (310 bytes) is optional. The timer publishes every 50 ms after the first valid frame. Ally and enemy positions older than one second become NaN. After three seconds without a valid frame, `referee_alive` becomes zero.

启用 `BUILD_TESTING` 后可运行 `ctest -R referee_types_test` 检查两个摘要的布局。

With `BUILD_TESTING` enabled, run `ctest -R referee_types_test` to check both layouts.

## 3. 构造接口 / Constructor

```cpp
Referee(LibXR::UART& uart,
        const Param& param = {...},
        const char* sentry_topic = nullptr,
        const char* autoaim_topic = nullptr);  // 节选 / excerpt
```

依赖：

- `uart`：`LibXR::UART`，连接裁判系统或图传链路的串口，取自 BSP 的硬件注册（`XR_REGISTER`）。
- `sentry_topic` 指定决策输出名称，`nullptr` 关闭定时发布。
- `autoaim_topic` 仅供旧配置指定第二个 117 字节输出名称。推荐使用 `param.referee_robot_game_tp_name` 作为唯一名称，将 `autoaim_topic` 设为 `nullptr`。

配置参数（`Param`）：

- `task_stack_depth_uart`：线程 `Referee` 的栈深，默认 2048。
- `baudrate`：串口波特率，默认 115200。
- `referee_chassis_tp_name`：底盘 Topic 名称，默认 `"chassis_ref"`。
- `referee_launcher_tp_name`：发射 Topic 名称，默认 `"launcher_ref"`。
- `referee_robot_game_tp_name`：摘要 Topic 名称，默认 `"robot_game_ref"`。
- `referee_radar_tp_name`：雷达 Topic 名称，默认 `"radar_ref"`。
- `thread_priority_uart`：线程优先级，默认 `LibXR::Thread::Priority::MEDIUM`。

Dependencies:

- `uart`: the `LibXR::UART` connected to the referee system or the video link, taken from the BSP's Registration (`XR_REGISTER`).
- `sentry_topic` names the decision output. A null pointer disables periodic publication.
- `autoaim_topic` adds a second name for the same 117-byte payload in older configurations. Use `param.referee_robot_game_tp_name` alone and leave `autoaim_topic` null for a single output.

Configuration parameters (`Param`):

- `task_stack_depth_uart`: stack depth of the `Referee` thread, default 2048.
- `baudrate`: UART baud rate, default 115200.
- `referee_chassis_tp_name`: chassis Topic name, default `"chassis_ref"`.
- `referee_launcher_tp_name`: launcher Topic name, default `"launcher_ref"`.
- `referee_robot_game_tp_name`: summary Topic name, default `"robot_game_ref"`.
- `referee_radar_tp_name`: radar Topic name, default `"radar_ref"`.
- `thread_priority_uart`: thread priority, default `LibXR::Thread::Priority::MEDIUM`.

## 4. Topic

均为多发布者 Topic，名称可配置。

| Topic（默认名称） | 方向 | 类型 | 内容 |
| --- | --- | --- | --- |
| `chassis_ref` | 发布 | `Referee::ChassisPack` | `RobotStatus`（等级、功率上限等）与底盘缓冲能量（J） |
| `launcher_ref` | 发布 | `Referee::LauncherPack` | `RobotStatus`、`RobotBuff`、`LauncherData`、`DartClient`、`PowerHeat` |
| `robot_game_ref` | 发布 | `Referee::RobotGameRefereePack` | 117 字节，含比赛状态、血量、位置、热量、射击与受击事件 |
| `sentry_ref`（可选） | 发布 | `Referee::SentryRefereePack` | 310 字节，含裁判在线状态、兑换反馈、双方目标、场地与热量 |
| `radar_ref` | 发布 | `Referee::RadarPack` | 地面机器人位置与本机位置（x、y，单位 m） |

All Topics are multi-publisher Topics with configurable names.

| Topic (default name) | Direction | Type | Content |
| --- | --- | --- | --- |
| `chassis_ref` | Publish | `Referee::ChassisPack` | `RobotStatus` (level, power limit, ...) and chassis power buffer (J) |
| `launcher_ref` | Publish | `Referee::LauncherPack` | `RobotStatus`, `RobotBuff`, `LauncherData`, `DartClient`, `PowerHeat` |
| `robot_game_ref` | Publish | `Referee::RobotGameRefereePack` | 117 bytes including game state, HP, positions, heat, shots and hits |
| `sentry_ref` (optional) | Publish | `Referee::SentryRefereePack` | 310 bytes including link status, exchange feedback, ally and enemy data, field state and heat |
| `radar_ref` | Publish | `Referee::RadarPack` | Ground robot positions and the position of this robot (x, y in m) |

## 5. 配置示例 / Configuration Example

以下示例使用 `usart1` 接收裁判数据，自瞄与哨兵复活判断共用 `robot_game_ref`，决策订阅 `sentry_ref`。

This example receives frames on `usart1`. Auto-aim and sentry revival checks share `robot_game_ref`, and the decision client subscribes to `sentry_ref`.

```yaml
modules:
  - module: QDU-Robomaster/Referee
    id: ref
    args:
      - uart: usart1
      - param:
          task_stack_depth_uart: 1536
          baudrate: 115200
          referee_chassis_tp_name: "chassis_ref"
          referee_launcher_tp_name: "launcher_ref"
          referee_robot_game_tp_name: "robot_game_ref"
          referee_radar_tp_name: "radar_ref"
          thread_priority_uart: LibXR::Thread::Priority::MEDIUM
      - sentry_topic: "sentry_ref"
      - autoaim_topic: nullptr
```

在构造时订阅 Referee Topic 的模块（例如 `QDU-Robomaster/SuperPower`、`QDU-Robomaster/SentryProtocol`）的实例列在本实例之后。

Instances of Modules that subscribe to the Referee Topics at construction (for example `QDU-Robomaster/SuperPower` and `QDU-Robomaster/SentryProtocol`) are listed after this instance.

## 6. 依赖与硬件 / Dependencies and Hardware

依赖：

- `QDU-Robomaster/CMD`：经 `CMD::FeedRC()` 接收图传链路的键鼠控制。
- LibXR。

硬件：连接裁判系统（或图传链路）的串口，由 `LibXR::UART` 驱动，并通过 `XR_REGISTER` 注册。

Dependencies:

- `QDU-Robomaster/CMD`: receives the video-link keyboard and mouse control through `CMD::FeedRC()`.
- LibXR.

Hardware: a UART connected to the referee system (or the video link), driven through `LibXR::UART` and registered with `XR_REGISTER`.

## 7. 2027 V1.0.0 迁移说明 / Migration

依据《RoboMaster 2027 机甲大师高校系列赛通信协议 V1.0.0（20261029）》。
固定消息按新版长度严格解码，不自动兼容 2025 数据。位域使用 GCC/Clang 的
GNU 布局；Windows MinGW 主机测试须使用 `-mno-ms-bitfields`。

- `RobotStatus` 为 17 字节，包含 `bullet_speed_limit`；`RobotBuff` 为 7 字节。
- `RFID` 使用协议表 1-19 的 `rfid_status` / `rfid_status_2` 原始位掩码；
  `FieldEvents` 使用表 1-9 的 `event_data` / `event_data_2`。
  `RadarEnemyState` 使用表 1-44 的 `field_status` / `interaction_status`。
  原 2025 位域名称已移除，避免沿用错误的场地含义。
- `RobotGameRefereePack` 统一为 **117 字节**。旧的 116 字节内部摘要已移除。
  `our_outpose` 和 `red_base` 分别表示己方前哨站和己方基地血量。
  双方前哨站、基地血量、伤害差和控制度保留在 `SentryRefereePack` 中。
  原始 `RobotStatus` 仍保留弹速上限，自瞄的 `AutoAimRobotStatus` 占 13 字节。
- 重装位置使用 `heavy_x` / `heavy_y`，原工程位置改为保留位。机器人 ID
  10/110 为基地，11/111 为 R/B 前哨，2/102 为保留位。
- 哨兵 `State` 新增 `ENHANCED_ATTACK`、`ENHANCED_DEFEND`、`ENHANCED_MOVE`；
  初始请求姿态为移动。`SetConfirmMechanism()` 设置新版 bit 24；设置后调用
  `SendSentryPack()` 发送。兑换数量限制在 11 位范围，请求计数饱和而不回绕。
- 雷达状态和决策增加装甲加固信息；`SendRadarDecision()` 发送完整 13 字节子内容。
- `radar_ref` 现在随其他摘要 Topic 一起发布。

### 图传接口 / Video-link API

`SendCustomDataToTerminal(data, length)` 发送 0x0310，支持 0–300 字节；旧
`SendCustomDataToController(CustomData2)` 名称保留，发送完整 300 字节。
`GetCustomControl(control)` 获取最近收到的 0x0311，`control.length` 为实际长度
（0–60），`control.data` 为透明字节。返回 true 后清除可读标志；首次收到之前
返回 false。此接口缓存最新一条消息，多条消息在轮询前到达时会覆盖旧消息。
需保留每条指令的应用应在上层设计序号/确认机制。

常规链路保持 115200；连接图传发送端时，实例 `baudrate` 配置为 **921600**。
两者是不同物理链路，不应直接把现有常规链路改成图传波特率。模块帧缓冲支持
309 字节。BSP 的 UART 接收容量至少能容纳 304 字节，发送容量至少 309 字节；
STM32UART 的 TX 配置缓冲被分为两半，建议配置 RX=512、TX=1024 或更大。
调用者负责 0x0310 <= 50 Hz、交互帧 0x0301 总计 <= 30 Hz 等协议限频。

旧 0x0302/0304/0306/0309/0x0F01/0x0F02 接口保留用于旧设备；2027 文档未定义
这些消息，不将其视为已验证的 2027 图传接口。旧 0x0304 仍使用 CMD 的 DR16
输入槽。MQTT/Protobuf 属于自定义终端侧，不由此 STM32 UART 模块实现。

### 回归测试 / Regression tests

在 BSP 根目录运行（主机需有 Python 和 GCC）：

```sh
python Modules/QDU-Robomaster/Referee/tests/run_host_tests.py --libxr Middlewares/Third_Party/LibXR
```

独立检出模块时也可运行 `python tests/run_host_tests.py --libxr /path/to/LibXR`。
使用 `--cxx /path/to/g++` 指定主机编译器。测试保留生产协议方法与 LibXR CRC
实现，仅替换 UART、线程、互斥锁和 Topic 等运行环境，并开放成员供断言检查。
覆盖新版布局、固定长度拒收、CRC 错误、包头重同步、截断帧、哨兵/雷达发送字节、
300 字节最大帧和 0x0311 可变长度。测试不代替硬件 DMA/并发/链路吞吐验证。
