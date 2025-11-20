# STM32F7 Modbus TCP/RTU 项目

## 项目概述

本项目是基于STM32F7系列微控制器的Modbus通信实现，支持Modbus TCP和RTU两种通信模式。项目使用FreeModbus协议栈实现Modbus功能，并通过LwIP协议栈实现TCP/IP通信。

## 硬件平台

- 主控芯片：STM32F767IGT6 (或兼容型号)
- 网络接口：以太网（RMII接口）
- 串口接口：RS485（支持Modbus RTU）
- 调试接口：JTAG/SWD

## 软件环境

- IDE：Keil MDK-ARM v5.30 或更高版本
- 编译器：ARMCC v5.06 或 ARMCLANG
- HAL库：STM32F7xx_HAL_Driver v1.2.0
- 操作系统：FreeRTOS
- 网络协议栈：LwIP v2.0.3

## 功能特性

### Modbus TCP模式
- 支持标准Modbus TCP协议
- 固定IP地址：192.168.8.100
- 默认端口：502
- 支持多连接管理

### Modbus RTU模式
- 支持标准Modbus RTU协议
- 串口配置：USART1，9600波特率，8数据位，无校验，1停止位
- 支持RS485半双工通信
- 从站地址：1

## 项目结构

```
F7_ModbusTCP/
├── F7_modbustcp/                    # 主项目目录
│   ├── Drivers/                     # STM32驱动程序
│   │   └── STM32F7xx_HAL_Driver/    # HAL库文件
│   ├── Inc/                         # 用户头文件
│   ├── Middlewares/                 # 中间件
│   │   ├── Third_Party/             # 第三方库
│   │   │   ├── FreeRTOS/            # FreeRTOS源码
│   │   │   └── LwIP/                # LwIP源码
│   ├── modbus/                      # FreeModbus协议栈
│   │   ├── ascii/                   # ASCII模式实现
│   │   ├── functions/               # Modbus功能码实现
│   │   ├── include/                 # Modbus头文件
│   │   ├── rtu/                     # RTU模式实现
│   │   ├── tcp/                     # TCP模式实现
│   │   ├── mb.c/h                   # Modbus核心文件
│   ├── ModbusPort/                  # Modbus移植层
│   ├── MDK-ARM/                     # Keil项目文件
│   ├── Src/                         # 用户源文件
│   └── Utilities/                   # 工具类文件
└── README.md                        # 项目说明文件
```

## 编译说明

### 环境配置
1. 安装Keil MDK-ARM开发环境
2. 安装STM32F7系列器件支持包
3. 确保项目路径中不包含中文字符

### 编译步骤
1. 打开[F7_modbustcp\MDK-ARM\LWIPOS.uvprojx](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/MDK-ARM/LWIPOS.uvprojx)项目文件
2. 根据需要选择通信模式：
   - Modbus TCP：确保[mbconfig.h](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/mbconfig.h)中`MB_TCP_ENABLED`为1，`MB_RTU_ENABLED`为0
   - Modbus RTU：确保[mbconfig.h](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/mbconfig.h)中`MB_RTU_ENABLED`为1，`MB_TCP_ENABLED`为0
3. 添加必要的源文件到项目中：
   - TCP模式：确保包含[porttcp.c](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/porttcp.c)等TCP相关文件
   - RTU模式：确保包含[mbrtu.c](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/modbus/rtu/mbrtu.c)、[mbcrc.c](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/modbus/rtu/mbcrc.c)等RTU相关文件
4. 执行Project -> Clean清理项目
5. 执行Project -> Rebuild编译整个项目

## 硬件连接

### Modbus TCP连接
```
PC/服务器 ----(网线)-----> STM32开发板(以太网接口)
```
- 开发板需要通过以太网接口连接到局域网
- 默认IP地址：192.168.8.100
- 确保网络中没有IP地址冲突

### Modbus RTU连接
```
PC/服务器 ---(USB转RS485)----> STM32开发板(RS485接口)
```
- 使用RS485接口进行通信
- 通信参数：9600,N,8,1
- 从站地址：1

## 使用说明

### Modbus TCP模式
1. 配置[mbconfig.h](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/mbconfig.h)启用TCP模式
2. 编译并下载程序到开发板
3. 使用Modbus TCP测试工具连接到192.168.8.100:502
4. 发送Modbus功能码进行测试

### Modbus RTU模式
1. 配置[mbconfig.h](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/mbconfig.h)启用RTU模式
2. 编译并下载程序到开发板
3. 使用Modbus RTU测试工具通过RS485接口连接
4. 设置通信参数：9600,N,8,1，从站地址：1
5. 发送Modbus功能码进行测试

## 常见问题

### 编译错误
1. **Undefined symbol eMBInit**：
   - 确保[mb.c](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/modbus/mb.c)中[eMBInit](file://f:\TN\F7_ModbusTCP-master\F7_modbustcp\modbus\mb.h#L150-L151)函数未被注释
   - 确保相关模式的源文件已添加到项目中

2. **UART_CLEAR_RTOF undefined**：
   - STM32F7系列没有接收超时标志清除位
   - 已替换为[UART_CLEAR_IDLEF](file://f:\TN\F7_ModbusTCP-master\F7_modbustcp\Drivers\STM32F7xx_HAL_Driver\Inc\stm32f7xx_hal_uart.h#L693-L694)

### 通信问题
1. **无法ping通TCP设备**：
   - 检查网络连接和IP地址配置
   - 确保开发板和PC在同一网段
   - 检查网络指示灯状态

2. **RTU通信失败**：
   - 检查RS485接线是否正确
   - 确认通信参数设置一致
   - 检查收发方向控制信号

## 注意事项

1. 在切换通信模式时，需要重新配置[mbconfig.h](file:///f:/TN/F7_ModbusTCP-master/F7_modbustcp/ModbusPort/mbconfig.h)文件
2. TCP模式和RTU模式不能同时启用
3. 修改IP地址时，确保与网络环境匹配
4. 使用RS485通信时，注意收发方向控制
5. 在实际应用中，建议根据具体需求调整缓冲区大小和超时参数

## 联系方式

如有问题，请联系项目维护人员或提交issue。