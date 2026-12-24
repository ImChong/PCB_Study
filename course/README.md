# PCB 实验室 · 从 USB-C 点灯板到机器人节点

**[下载完整视频](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Lab.mp4)**　[随课工程](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Labs.zip)　[离线播放器](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Player.zip)　[中文字幕](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Lab.srt)

全片约 1 小时 9 分钟，1080p，中文男声讲解，画面自带字幕。只看视频时，下载 MP4 即可。要复习某一步，可以查 [88 个步骤的时间点](章节索引.md)，也可以从 [学习计划的 32 项任务](随课实验/计划对照表.md) 找到对应内容。

[![PCB 实验室视频封面](cover.jpg)](https://github.com/ImChong/PCB_Study/releases/tag/pcb-lab-v1)

## 从哪一章开始

| 起点 | 章节 | 对照材料 |
|---|---|---|
| 00:00:00 | 01　从三盏灯看懂一块板 | [Beacon 双层板](随课实验/Beacon/) |
| 00:03:30 | 02　把电源树画成原理图 | [Beacon 原理图](随课实验/Beacon/Beacon.pdf) |
| 00:10:40 | 03　从飞线到一块双层板 | [PCB 布线](随课实验/Beacon/Beacon.kicad_pcb) |
| 00:18:01 | 04　从制造文件到首次上电 | [物料和贴装坐标](随课实验/Beacon/production/) |
| 00:24:23 | 05　机器人节点的电源树 | [Vector 节点规格](随课实验/Vector/spec.md) |
| 00:29:54 | 06　主控、惯性传感器与 CAN | [Vector 原理图](随课实验/Vector/Vector.pdf) |
| 00:37:07 | 07　四层板的布局与回流 | [Blender 叠层模型](随课实验/stack.blend) |
| 00:45:02 | 08　把节点分成五个可验证的实验 | [固件源码](随课实验/firmware/main.c) |
| 00:51:47 | 09　从开源电路看懂三相电机 | [Axis 原理图](随课实验/Axis/Axis.pdf) |
| 01:00:10 | 10　高速转接板与受控阻抗 | [Link 互连试片](随课实验/Link/) |
| 01:04:17 | 11　从一次打样到可重复交付 | [检查脚本](随课实验/check.sh) · [故障案例](随课实验/故障案例/) |

## 离线观看与跟练

1. 下载视频和离线播放器，解压 `PCB_Player.zip`，把 `PCB_Lab.mp4` 放到解压后的 `index.html` 旁边。
2. 用浏览器打开 `index.html`，可以按章节跳转、搜索字幕和续播。播放器包已附 `PCB_Labs.zip`，无需重复下载。
3. 想跟练时，解压 `PCB_Labs.zip`，打开 `随课实验/先看这里.md`。用 KiCad 10 查看工程，保留同目录下的符号表。

如果已克隆仓库，也可以把视频和随课工程压缩包直接放进 `course/`，再打开这里的 `index.html`。

随课工程仅供教学。片中读数和故障情景为示意，未做实板上电、烧录或电机试转。请先查看[工程说明与验证范围](随课实验/README.md)和[资料出处](随课实验/资料出处.md)。学习进度仍由 [STUDY_PLAN.md](../STUDY_PLAN.md) 记录。
