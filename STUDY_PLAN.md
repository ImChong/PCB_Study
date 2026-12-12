# PCB 学习计划（对齐 `Robotics_Notebooks` Stage 0–7）

> **使用方式**：每完成一项，把对应的 `- [ ]` 改为 `- [x]`。建议每完成一个小阶段或一次打勾，就用 Git 做一次 `commit`，完整记录你从零基础到独立画板的成长轨迹。  
> 总路线参考：[`ImChong/Robotics_Notebooks / roadmap/depth-pcb-design.md`](https://github.com/ImChong/Robotics_Notebooks/blob/main/roadmap/depth-pcb-design.md)

---

## Phase 0：环境搭建与电路零基础（Stage 0）

- [x] 初始化 `PCBstudy` Git 仓库、`.gitignore` 与学习文档脚手架
- [x] 在 Ubuntu 22.04 通过官方 PPA（`ppa:kicad/kicad-10.0-releases`）或 Flathub 安装 KiCad 10，运行 `kicad-cli --version` 验证成功
- [x] 在 KiCad 插件管理器（`Plugin and Content Manager`）中安装 `JLCPCB Fabrication Toolkit` 插件
- [x] 阅读 [`docs/stage0-circuit-basics.md`](docs/stage0-circuit-basics.md)，建立电压 / 电流 / 电阻 / 功率与闭合回路直觉
- [x] 独立完成手卡文末 3 道手算题（LED 限流与 BOM 归一化、LDO 发热估算、USB-C 双独立 5.1 kΩ 原因）
- [x] 在 Wokwi 或 Tinkercad 仿真搭一次「按钮控制 LED」电路，加深对限流与上下拉电阻的直觉
- [ ] 阅读 [`docs/jlcpcb-smt-guide.md`](docs/jlcpcb-smt-guide.md)，掌握基础库优先、单面贴片、DNP 排针与 3D 方向复核要点

---

## Phase 1：v0.1 热身双层板 — USB-C 稳压点灯板（Stage 1）

- [ ] 通读 [`projects/v0.1-usb-power-board/spec.md`](projects/v0.1-usb-power-board/spec.md)，核对系统框图与电源树
- [ ] 在嘉立创 SMT 元器件库（勾选**基础库**）查齐 v0.1 全部器件的 `LCSC (Cxxxxx)` 料号并填入 `spec.md`
- [ ] 在 `projects/v0.1-usb-power-board/` 下新建 KiCad 工程
- [ ] 绘制 v0.1 原理图（USB-C + 双独立 5.1 kΩ CC 下拉 + `AMS1117-3.3` + 输入/输出滤波去耦电容 + 3 颗 LED + 轻触按键 + 排针标 DNP + 测试点 + 4×M3 安装孔）
- [ ] 为所有贴片器件填写 `LCSC` 料号字段并绑定正确 PCB 封装（重点核对 `AMS1117` 引脚与 `Tab = VOUT`、按键内部脚位）
- [ ] 运行原理图 **ERC 检查至 0 Error**，将网表同步到 PCB（`F8`）
- [ ] 按嘉立创工艺能力配置 KiCad DRC 规则，绘制 `50 × 40 mm` 闭合板框与 4 个 M3 安装孔
- [ ] 完成单面顶层（`F.Cu`）布局：USB-C 靠边对齐、滤波与去耦电容紧贴 `AMS1117` 引脚、按键 / LED 布局整齐
- [ ] 完成双层板布线（电源线 `0.6–0.8 mm` 加粗、底层完整铺 GND 地平面、就近打地过孔、清晰丝印不压焊盘）
- [ ] 运行 **DRC 检查至 0 Error & 0 未连接**，用 KiCad 3D 视图（`Alt+3`）检查无物理干涉
- [ ] 按 [`checklist.md`](checklist.md) 逐条核对打勾，用插件一键导出 Gerber + 钻孔 + BOM + CPL
- [ ] 用 KiCad **Gerber 查看器**逐层核对制造文件
- [ ] 上传嘉立创下单页面，在网页端 **3D 贴片预览**逐一核对 LED 极性、`AMS1117` 与 USB-C 朝向后提交打样
- [ ] 板子到货后执行安全上电 Bring-up：目检 → 万用表冷测 `5V`/`3V3` 对 GND 无短路 → 插 USB-C 测电压与电源灯 → 测试按键点亮 LED
- [ ] 将 v0.1 实测结果与踩坑记入 [`checklist.md`](checklist.md) 的 ECO 表，并 Git commit 归档 v0.1

---

## Phase 2：v1.0 核心四层板 — 机器人 CAN-IMU 传感器节点板（Stage 2–4）

### Stage 2：架构与原理图设计
- [ ] 编写 `projects/v1.0-can-imu-node/spec.md`，定义系统框图与两级电源树（12–24 V 输入保护 → Buck 5 V → LDO 3.3 V + USB-C）
- [ ] 精读 `STM32G431CBT6` 官方硬件设计指南与 Datasheet，完成 MCU 最小系统原理图（电源去耦、晶振、复位、BOOT0、SWD）
- [ ] 完成外设原理图：SPI IMU（如 `ICM-42688-P`）+ CAN FD 收发器（如 `TJA1051T/3` + 120 Ω 终端跳线 + ESD）+ 0 Ω 分段隔离调试电阻
- [ ] 逐颗芯片逐引脚核对 Datasheet 典型应用电路，通过 **ERC 0 Error**，升级 `checklist.md` 至 `v1`

### Stage 3：四层板 Layout 基本功
- [ ] 精读 TI `AN-1149`（开关电源布局）与 ADI `MT-031` / `MT-101`（接地与去耦）
- [ ] 确定 4 层板叠层（`L1 Signal / L2 GND / L3 PWR / L4 Signal`），用 KiCad PCB 计算器（IPC-2152）核算电源线宽与过孔
- [ ] 完成四层板功能分区布局：Buck 高频功率环路最小化、去耦电容贴脸放、晶振紧贴包地、TVS 置接口入口第一站
- [ ] 完成关键信号布线（功率主干 → 晶振 → USB/CAN 差分对 → SPI → 普通 GPIO），换层补回流地过孔，不跨地平面分割
- [ ] 通过 **DRC 0 Error** + 3D 视图检查 + 更新 `checklist.md` 至 `v2` + Gerber 逐层检查，提交嘉立创 SMT 打样

### Stage 4：调试与 Bring-up
- [ ] 编写 v1.0 Bring-up 检查单，严格按「目检 → 冷测短路 → 限流上电 → 测各轨电压与温升」流程首次上电
- [ ] 烧录最小测试固件逐项验证：SWD 连接 → 点灯 → UART 串口回显 → 读出 IMU `WHO_AM_I` → CAN 环回收发
- [ ] 整理实测记录与 ECO 改版清单，回填 `checklist.md` 并 Git 归档 v1.0

---

## Phase 3：进阶选修路线（Stage 5–7，按机器人方向选做）

- [ ] 【Stage 5 · 电机驱动】精读开源 KiCad 驱动板（`moteus` / `VESC` / `SimpleFOC`）原理图与 Layout，标出功率换流回路与开尔文电流采样走线
- [ ] 【Stage 5 · 电机驱动】设计并 Bring-up 一块低压三相 FOC 无刷电机驱动板
- [ ] 【Stage 6 · 高速载板】掌握 50 Ω 单端 / 90 Ω USB / 100 Ω 以太网受控阻抗与叠层计算，完成一块高速转接 / 载板
- [ ] 【Stage 7 · 工程量产】配置 `kicad-cli` 自动导出 Gerber / BOM 与 DRC 检查门禁，补齐 DFT 测试点与 EMC 预兼容复核
