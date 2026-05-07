# FocusCam 项目

## 项目简介
UWB 高精度相机自动追踪云台 - 基于 ESP32-C3 和 UWB 室内定位技术，实现相机自动追踪携带 UWB 标签的目标。

## 技术栈
- 主控: ESP32-C3
- 驱动: TMC2208/TMC2209 步进电机驱动
- 定位: UWB 室内定位 (JZM08 芯片 + JZM04 标签)

## 文件结构
```
FocusCam/
├── firmware/          # 固件代码
│   ├── src/          # 主程序 (FocusCam.ino)
│   └── lib/           # 第三方库 (AccelStepper)
├── hardware/          # 硬件设计
│   ├── pcb/          # PCB 设计文件
│   └── schematics/   # 原理图
├── docs/              # 技术文档
│   ├── esp32c3引脚图.jpg
│   ├── esp32c3原理图.png
│   ├── JZM08规格书V1.0(uwb芯片).pdf
│   ├── JZM04规格书V1.0(uwb标签).pdf
│   └── AOA开发套件用户手册(UWB芯片).pdf
├── photos/            # 产品图片
└── CLAUDE.md          # 本项目 Claude Code 上下文文件
```

## GitHub 仓库
https://github.com/totti10hj/FocusCam

## 项目状态
- 硬件: 第一版已完成
- 固件: 已完成基础功能
- 待续: 根据需求开发