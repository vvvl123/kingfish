# 基于 51 单片机的智能家居监控系统

使用 AT89C52、Keil C51 和 Proteus 搭建的课程仿真项目。系统根据室温和光照输入控制制冷、加热、照明和窗帘，支持按键调整温度设置。上电默认室温目标为 26 °C，报警阈值为 45 °C。

![系统框图](HomeMonitor_pLUS.png)

## 运行仿真

1. 下载并完整解压 [Proteus.zip](Proteus.zip)，保留 Firmware 子目录。
2. 用 Proteus 打开 HomeMonitor_Plus.pdsprj，检查 U1 的时钟为 11.0592 MHz。
3. 若软件提示找不到固件，手动将 U1 的 Program File 指向 [home_monitor.hex](home_monitor.hex)。
4. 启动仿真，调节 RV1 和 RV2，观察模拟煤气和烟雾输入的变化。显示值代表 ADC 满量程百分比，仅用于教学仿真。

## 修改与编译

- home_monitor.c 包含主程序和外设控制，中文注释采用 GBK 编码。
- control.c 和 control.h 包含温控、照明及窗帘逻辑。
- 使用 Keil C51 安装包中的标准 STARTUP.A51 放入源码目录。打开 home_monitor.Uv2，或在 PowerShell 中运行 ./build.ps1。若安装路径不同，请先调整脚本中的 Keil 路径。
- 重新编译后，在 Proteus 中将 U1 指向新生成的 home_monitor.hex。

## 设计资料

[电路原理图](HomeMonitor_原理图.png) · [黑白原理图](HomeMonitor_BlackWhite.pdf) · [软件设计](HomeMonitor_软件设计.docx) · [元器件清单与预算](HomeMonitor_元器件清单和预算.docx)
