# CalamityHunt module

C++ module source for the UE 5.5 graybox.

默认 GameMode 使用 `ACalamityCharacter`、`ACalamityPlayerController` 和 `ACalamityHUD`。角色在 C++ 中创建第一人称相机、占位网格和输入；开局由 `ACalamityGrayboxArena` 生成可玩灰盒场地。射击、换弹、交互、皇印、结盟、驯服和觉醒仍由服务器判定。

本模块需要在安装了 Unreal Engine 5.5 的机器上运行 UHT 并编译 `CalamityHuntEditor`。本地启动步骤见仓库根目录 `README.md`。
