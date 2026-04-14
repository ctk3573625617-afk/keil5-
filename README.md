🧠 支持硬件结构

本工程实现 双 I2C 总线架构：

总线	引脚	设备
I2C1	PB8 / PB9	OLED（或其他显示设备）
I2C2	PB10 / PB11	MPR121 / 其他传感器
⚙️ 功能说明
✅ 扫描 I2C1 总线设备地址
✅ 扫描 I2C2 总线设备地址
✅ 串口输出检测结果
✅ 支持多设备共存检测
✅ 用于硬件调试与地址确认
🔧 硬件连接
📌 I2C1（OLED）
PB8  → SCL  
PB9  → SDA  
3.3V → VCC  
GND  → GND  
📌 I2C2（MPR121 / 其他）
PB10 → SCL  
PB11 → SDA  
3.3V → VCC  
GND  → GND  
📡 软件架构
main.c
 ├── I2C1_Init_Custom()   → OLED总线初始化
 ├── I2C2_Init_Custom()   → 传感器总线初始化
 ├── I2C_CheckDevice()    → 设备应答检测
 ├── ScanBus()            → 总线扫描函数
 └── USART_Printf()       → 串口输出
🔍 扫描逻辑原理

I2C 设备通过 ACK应答机制 判断是否存在：

STM32发送地址 → 设备返回ACK → 判定存在
STM32发送地址 → 无ACK → 判定不存在

扫描范围：

0x01 ~ 0x7F
📤 串口输出示例
--- Scan I2C1 PB8/PB9 ---
Found: 0x3C
------

--- Scan I2C2 PB10/PB11 ---
Found: 0x5A
------
🧪 使用方法
下载工程到 STM32F103
配置 Keil 编译环境
连接串口（115200）
下载程序运行
打开串口助手查看扫描结果
⚠️ 注意事项
必须确保 I2C 上拉电阻（4.7kΩ）存在
OLED 若为软件 I2C，不能用硬件扫描函数检测
PB8/PB9 使用 I2C1 重映射时必须开启 AFIO
所有设备必须共地
📌 常见问题
❌ 扫不到设备？

可能原因：

SDA / SCL 接反
没有上拉电阻
供电错误（3.3V vs 5V）
设备地址不匹配
使用了错误 I2C 总线
🚀 项目意义

该工程可用于：

I2C外设调试
多设备地址确认
嵌入式系统硬件排错
STM32驱动开发验证
🧠 扩展方向
OLED + 传感器数据融合显示
MPR121触摸计数系统
MPU6050 / LSM6DSR 姿态融合
SPI + I2C 混合系统架构
📜 License

MIT License（可自由修改与使用）
