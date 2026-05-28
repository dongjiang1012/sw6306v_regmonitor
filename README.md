# SW6306V Register Monitor

基于 ESP32-S3 的 SW6306V 移动电源管理芯片寄存器监控工具，通过 I2C 读取芯片内部状态并通过串口实时输出。

## 关于 SW6306V

SW6306V 是一款高集成度的四口多协议升降压移动电源 SOC：

- 集成双向升降压控制器，支持 2~6 节电池串联，最大 100W 功率输入输出
- 支持 A+A+C<sub>inout</sub>+C<sub>inout</sub> 任意口快充
- 支持 UFCS / PPS / PD / SVOOC / VOOC / SCP / FCP / QC / AFC / BC1.2 等多种输入输出快充协议
- 集成高精度电量计、数码管/LED 显示驱动以及场景控制管理

目前该项目参考资料极少，希望这个仓库能帮助同样在研究这颗芯片的开发者。

## 功能

- **状态监控**：实时读取充放电状态、电池电量百分比、端口状态等
- **功率监测**：通过 ADC 读取 VBUS/VBAT 的电压和电流，计算实时功率
- **寄存器写入**：通过消息队列异步写入寄存器，支持配置充电参数、触发端口事件等
- **高/低页寄存器访问**：支持 SW6306V 全部寄存器空间（低页 0x00~0xFF + 高页 0x100~0x1FF）

## 串口输出示例

```
[Status] NOLOAD=0x01  VBUS_CHG=0x04  BATLVL=85%
[Power]  BUS: 5120mV 1500mA 7680mW | BAT: 3800mV 1200mA 4560mW
[Write] 0x022 = 0x10  OK
```

## 硬件连接

| ESP32-S3 | SW6306V |
|----------|---------|
| GPIO 41  | SDA     |
| GPIO 4   | SCL     |

I2C 地址：`0x3C`，频率 100kHz。

## 构建 & 烧录

使用 [PlatformIO](https://platformio.org/)：

```bash
cd esss
pio run -t upload
pio device monitor
```

## 项目结构

```
esss/src/
├── main.cpp          # 入口，初始化 I2C 和 FreeRTOS 任务
├── sw6306v.h         # 驱动头文件（数据结构、接口声明）
├── sw6306v.cpp       # 驱动实现（I2C 读写、双缓冲、寄存器访问）
├── sw6306v_reg.h     # 全部寄存器地址定义
├── tasks.h           # FreeRTOS 任务声明
└── tasks.cpp         # 读/写任务实现
```

## 架构

- **FreeRTOS 多任务**：读任务和写任务分别绑定到不同核心，通过互斥锁保护 I2C 总线
- **双缓冲**：后台任务刷新寄存器快照到一个 buffer，上层读取另一个稳定的 buffer，避免数据竞争
- **段表批量读取**：将寄存器空间划分为连续段，一次 I2C burst 读取，减少总线开销

## License

MIT
