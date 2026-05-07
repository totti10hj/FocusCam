# FocusCam

UWB 高精度相机自动追踪云台

## 项目简介

FocusCam 是一款基于 UWB (Ultra-Wideband) 技术的自动追踪云台，能够精确跟随携带 UWB 标签的目标移动，实现相机自动追踪功能。

## 硬件架构

- **主控**: ESP32-C3
- **驱动**: TMC2208/TMC2209 步进电机驱动
- **定位**: UWB 室内定位技术
- **结构**: 42 步进电机 + 支架

## 文件结构

```
FocusCam/
├── firmware/          # 固件代码
│   ├── src/          # 主程序
│   └── lib/           # 第三方库 (AccelStepper)
├── hardware/          # 硬件设计
│   ├── pcb/          # PCB 设计文件
│   └── schematics/   # 原理图
├── docs/              # 相关文档
│   ├── esp32c3引脚图.jpg
│   ├── esp32c3原理图.png
│   └── 规格书及手册
└── photos/            # 产品图片
```

## 相关文档

详见 `docs/` 目录：
- JZM08 规格书 V1.0 (UWB 芯片)
- JZM04 规格书 V1.0 (UWB 标签)
- AOA 开发套件用户手册