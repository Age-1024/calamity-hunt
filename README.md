# 万煞猎场（暂定名）

开源 UE5 PvPvE 超自然生存竞技原型，目标是逐步验证“枪战、淘汰、临时合作、争夺皇印”的核心循环。

> 当前仓库是 UE 5.5 C++ 灰盒原型。玩法判定保持服务器权威。打开项目并按下 Play 后，C++ 会生成可移动、可射击的本地灰盒场地；不依赖第三方模型、音效或版权地图。

## 当前可玩内容

- 第一人称默认角色：移动、视角、跳跃、射击、换弹
- 运行时灰盒场地：地面、围墙、掩体、灯光、PlayerStart、祭坛
- 服务端权威 hitscan 射击与生命值淘汰
- 弹药 / 急救包拾取
- 对局阶段：搜刮、皇印争夺、血月、结束
- 皇祭坛引导、皇印掉落拾取与丢弃
- 临时结盟
- 异灵刷新、追击、攻击与驯服
- 觉醒源领取与冲刺
- 血月缩圈安全区
- 简易 HUD：生命、弹药、阶段、操作提示

## 文档

- `Docs/GAME_DESIGN.md` — 核心玩法
- `Docs/TECH_DESIGN.md` — 网络与模块设计
- `Docs/ACCEPTANCE_CHECKLIST.md` — 灰盒验收
- `Docs/LEGAL.md` — 开源和素材边界
- `Docs/IMPLEMENTATION_STATUS.md` — 实现与验证状态

## 在 Windows 本机启动（例如 `D:\myGame`）

本仓库不包含 Unreal Engine。需要在已安装 **Unreal Engine 5.5** 和 Visual Studio 2022（“使用 C++ 的游戏开发”工作负载）的 Windows 电脑上构建。

1. 把本分支代码放到 `D:\myGame`，确认该目录下有 `CalamityHunt.uproject`。
2. 安装 UE 5.5。若引擎不在默认路径 `C:\Program Files\Epic Games\UE_5.5`，先设置环境变量 `UE_ROOT` 为实际安装目录。
3. 任选一种方式生成并编译：
   - 右键 `D:\myGame\CalamityHunt.uproject` → Generate Visual Studio project files，然后用 Visual Studio 打开 `CalamityHunt.sln`，编译 `CalamityHuntEditor` 的 `Development Editor | Win64`。
   - 或在 `D:\myGame` 依次运行：
     - `Tools\GenerateProjectFiles.bat`
     - `Tools\BuildEditor.bat`
4. 启动编辑器：
   - 双击 `D:\myGame\CalamityHunt.uproject`，或
   - 运行 `Tools\LaunchEditor.bat`
5. 编辑器打开后直接按 **Play**。默认地图是引擎自带的 `/Engine/Maps/Entry`。GameMode 会在开局生成灰盒场地、出生点和玩法 Actor，无需先手工摆地图。
6. 进入游戏后使用下列操作：

| 操作 | 按键 |
| --- | --- |
| 移动 | W A S D |
| 视角 | 鼠标 |
| 跳跃 | Space |
| 射击 | 鼠标左键 |
| 换弹 | R |
| 交互（拾取掉落皇印 / 祭坛引导 / 驯服 / 领取觉醒） | E |
| 取消祭坛引导 | 松开 E |
| 丢弃皇印 | X |
| 觉醒冲刺 | Q（需先领取觉醒源） |
| 向最近玩家发起结盟 | F |
| 接受结盟 | G |
| 解除结盟 | H |

本地 listen server 测试：编辑器 Play 即可。Dedicated Server 可用 `CalamityHuntEditor.exe CalamityHunt.uproject /Engine/Maps/Entry -server -log`，客户端用 `open 127.0.0.1` 连接。

## 仍需在有 UE 的机器上完成的事

- 在 UE 5.5 中实际编译并按上面步骤打开、Play，确认本机工具链通过。
- 当前灰盒使用引擎基础几何体和 C++ 默认角色，没有正式骨骼网格、动画、音效或自制 `.umap`。
- 阶段时间仍是完整对局默认值（皇印争夺 480 秒、血月 660 秒）。若要快速验收后半段，可在 PIE 的 GameMode 默认值里临时缩短 `CrownContestStartSeconds` / `BloodMoonStartSeconds`。
- Dedicated Server 多客户端、反作弊和正式表现仍需后续验证。

所有交互入口继续走服务器校验。不要提交未获授权的模型、音效、动画、地图和其他资产。

## 开源边界

仓库中的原创代码和文档采用 MIT License。许可证不覆盖 Unreal Engine、第三方插件或外部素材。
