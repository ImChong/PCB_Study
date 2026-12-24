# PCB 学习与实战工作区（PCBstudy）

本工作区结合 [`ImChong/Robotics_Notebooks`](https://github.com/ImChong/Robotics_Notebooks) 中的 [PCB 设计纵深路线（`roadmap/depth-pcb-design.md`）](https://github.com/ImChong/Robotics_Notebooks/blob/main/roadmap/depth-pcb-design.md)（Stage 0–4），面向**完全零电路与画板基础**、采用 **KiCad 10 + 嘉立创 SMT** 方式，从零完成可打样、可点亮、可用于机器人的电路板。

---

## 视频课 · 从 USB-C 点灯板到机器人节点

**[下载完整视频（1080p，约 69 分钟）](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Lab.mp4)** · [按章节学习](course/README.md) · [按学习计划查时间点](course/随课实验/计划对照表.md) · [下载随课工程](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Labs.zip)

视频带中文讲解和字幕，可以直接从第一章看起。想跟着操作时，再打开对应的 KiCad 工程。示例未做实板验证，请勿直接投产。

## 学习路线：两阶段实战项目

1. **v0.1 热身板（Stage 1 · 双层板 · 嘉立创单面 SMT）**
   - 尺寸：`50 × 40 mm`，2 层板
   - 内容：USB-C 5 V 供电输入 → `AMS1117-3.3` 线性稳压 → 电源指示灯 + 按键控制测试 LED + 电源测试点 + 扩展排针接口
   - 目标：彻底跑通「电路直觉 → 原理图 & ERC → 布局布线 & DRC → Gerber/BOM/CPL 导出 → 嘉立创下单 → 实测点亮」全过程。

2. **v1.0 核心板（Stage 2–4 · 四层板 · 机器人实战）**
   - 项目：**机器人 CAN-IMU 传感器节点板**
   - 内容：`STM32G431CBT6` 最小系统 + Buck + LDO 两级电源树 + `ICM-42688-P` SPI IMU + `TJA1051T/3` CAN 总线收发器 + 接口 ESD/反接保护
   - 目标：掌握通用机器人控制/传感硬件 80% 的工程套路，做好后可直接挂载到机械臂、移动底盘或关节测试台上使用。

---

## 第一步：在 Ubuntu 22.04 安装 KiCad 10

> ⚠️ **特别注意**：不要直接运行 `sudo apt install kicad`！Ubuntu 22.04（`jammy`）自带仓库里的版本是过时的 KiCad 6.0.2，菜单、规则语法和工程格式均与目前主流的 KiCad 10 差异较大。

### 方式一：官方 PPA 安装（推荐）

已确认 KiCad 10 官方 PPA 支持 Ubuntu 22.04（`jammy`），按顺序执行：

```bash
sudo add-apt-repository ppa:kicad/kicad-10.0-releases
sudo apt update
sudo apt install kicad
```

### 方式二：Flathub Flatpak 安装（备选）

如果不想添加第三方 PPA，系统已配置 `flathub` 源，可执行：

```bash
flatpak install flathub org.kicad.KiCad
```

### 安装验收

安装完成后，在终端运行以下命令查看版本号：

```bash
kicad-cli --version
```

（若使用 Flatpak 安装，可执行 `flatpak run --command=kicad-cli org.kicad.KiCad --version`）

---

## 目录结构索引

| 路径 | 用途 |
|---|---|
| [`STUDY_PLAN.md`](STUDY_PLAN.md) | **主学习计划（含每步可勾选 Checkbox）与成长追踪总表** |
| [`README.md`](README.md) | 学习总览、KiCad 10 安装指引与工程导航 |
| [`course/`](course/README.md) | 视频、离线播放器、字幕、KiCad 教学工程与固件源码 |
| [`checklist.md`](checklist.md) | 贯穿全程的**发板前检查单**（持续迭代维护）与 ECO 踩坑记录 |
| [`docs/stage0-circuit-basics.md`](docs/stage0-circuit-basics.md) | Stage 0 零基础电路手卡（原理图直觉 + v0.1 用到的 6 类元件 + 自测计算） |
| [`docs/jlcpcb-smt-guide.md`](docs/jlcpcb-smt-guide.md) | 嘉立创 SMT 省钱避坑指南（基础库、单面贴片、DNP、DRC 规则与一键导出） |
| [`projects/v0.1-usb-power-board/spec.md`](projects/v0.1-usb-power-board/spec.md) | v0.1 USB-C 稳压点灯热身板设计规格书与 BOM 骨架 |

---

## 进度跟踪

完整的分阶段学习任务与可勾选进度列表已统一维护在 **[`STUDY_PLAN.md`](STUDY_PLAN.md)** 中（已完成项标 `[x]`，待完成项保持 `[ ]`）。建议每完成一个节点就勾选并做一次 Git 提交。
