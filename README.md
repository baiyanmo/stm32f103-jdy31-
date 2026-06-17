# STM32 蓝牙串口通信 (JDY-31)

基于 STM32F103C8T6 + JDY-31 蓝牙模块的无线串口通信项目，配套 OLED 显示与 PC 端 Winform 调试工具。

[![Stars](https://img.shields.io/github/stars/baiyanmo/stm32f103-jdy31-?style=flat)](https://github.com/baiyanmo/stm32f103-jdy31-/stargazers)
[![STM32](https://img.shields.io/badge/STM32-F103-blue)](https://www.st.com)
[![Keil](https://img.shields.io/badge/Keil-uVision5-green)](https://www.keil.com)

## 硬件配置
- MCU: STM32F103C8T6
- 蓝牙: JDY-31 模块
- 显示: OLED 显示屏
- 其他: LED 指示灯、按键

## 功能特性
- 串口数据收发
- JDY-31 蓝牙无线通信
- OLED 实时信息显示
- LED 状态指示
- 配套 Winform 上位机调试工具
- 自动检测串口脚本

## 项目结构
- Hardware/: 硬件驱动 (Serial, OLED, LED, Key)
- User/main.c: 主程序
- winform/: C# Winform 调试工具
- JDY31 说明: 模块使用文档
- 手动连接指南: 蓝牙配对指南

## 开发环境
- IDE: Keil uVision 5
- 编译器: ARM Compiler
- 调试器: ST-Link

## 快速开始
1. Keil 打开 Project.uvprojx
2. 编译，ST-Link 下载到 STM32
3. 配置 JDY-31 蓝牙模块
4. 使用串口助手或 Winform 工具测试

## 注意事项
- 确保 JDY-31 波特率与程序一致
- 上电前检查接线
- 首次使用先配对蓝牙设备

## 许可证
MIT
