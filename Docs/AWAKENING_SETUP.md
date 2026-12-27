# 觉醒原型接入说明

`UCalamityAwakeningComponent` 已在 `ACalamityCharacter` 构造函数中创建，不必再手工加到 Blueprint。

运行时灰盒会生成觉醒源。靠近后按 **E** 领取，领取后按 **Q** 释放冲刺。服务器 RPC 负责最终验证。

若以后改用自定义角色 Blueprint，仍需保证角色上有该组件，并在本地输入中调用 `RequestClaimSource` 或 `RequestCastAbility`。

建议在有 UE 5.5 的机器上用 PIE listen server 或 Dedicated Server + 两客户端，测试竞争领取、网络拥有权、冲刺复制及能量冷却。
