# 超声波测距仪

基于 Arduino Nano、HC-SR04、TM1637 四位数码管和低电平点亮 LED 的近距离测距提示装置。设备在 3–400 cm 范围内输出整数厘米读数，并在距离小于 100 cm 时点亮红色提示灯。

![超声波测距仪实物](docs/assets/hero-device.jpg)

## 功能特性

- HC-SR04 超声波触发与回波时间测量。
- TM1637 四位数码管显示整数厘米。
- D13 控制红色 LED，默认按本组样机的**低电平点亮**接线实现。
- 30 ms 回波超时，避免无回波时长时间阻塞。
- 仅接受 3–400 cm 的有效样本，5 次采样取中位数。
- 越界、无回波或全部样本无效时显示 `----`、熄灭 LED，并通过串口输出 `OUT_OF_RANGE`。
- 串口输出 `ULTRASONIC_READY v2.0` 与 `DIST_CM=xx`，便于记录和上位机解析。

## 硬件连接

| 模块 | 引脚 | Arduino Nano 引脚 | 说明 |
|---|---|---|---|
| HC-SR04 | VCC | 5V | 5 V 供电 |
| HC-SR04 | GND | GND | 与所有模块共地 |
| HC-SR04 | Trig | A2 / D16 | 至少 10 µs 高脉冲触发 |
| HC-SR04 | Echo | A3 / D17 | 输出回波高电平脉宽 |
| TM1637 | VCC | 5V | 5 V 供电 |
| TM1637 | GND | GND | 共地 |
| TM1637 | CLK | A4 / D18 | 库构造函数第 1 个参数 |
| TM1637 | DIO | A5 / D19 | 库构造函数第 2 个参数 |
| 红色 LED | 阳极经 220 Ω 电阻接 5V，阴极接 D13 | D13 | 低电平点亮；高电平接法可修改宏 |
| 4×AA 电池盒 | 正极 | VIN | 标称 6 V，经板载稳压 |
| 4×AA 电池盒 | 负极 | GND | 共地 |

![实机接线图](docs/assets/wiring-diagram.png)

## 快速开始

### 1. 安装依赖

在 Arduino IDE 中安装 `SevenSegmentTM1637` 库。报告使用版本为 `1.1.1`；如果 Library Manager 中找不到对应版本，使用课程项目资料中的库压缩包通过 **Sketch → Include Library → Add .ZIP Library** 安装。

### 2. 打开主固件

打开：

```text
firmware/UltrasonicRangefinder_Team/UltrasonicRangefinder_Team.ino
```

开发板选择 `Arduino Nano`，处理器选择 `ATmega328P`；如果上传失败，可尝试 `ATmega328P (Old Bootloader)`。

### 3. 烧录并查看串口

上传后打开串口监视器，波特率设置为 `9600`。正常输出示例：

```text
ULTRASONIC_READY v2.0
DIST_CM=45
DIST_CM=80
OUT_OF_RANGE
```

初版对照固件位于：

```text
firmware/UltrasonicRangefinder_Original/UltrasonicRangefinder_Original.ino
```

它保留了无超时、无量程保护、无滤波和直接截断取整等基线行为，只用于教学对照。

## 实测记录

课堂固定靶面复测摘要：

| 卷尺距离 | 显示读数 | LED | 现象 |
|---:|---:|---|---|
| 45 cm | 45 | 亮 | 近距离稳定触发 |
| 80 cm | 80 | 亮 | 阈值内保持亮灯 |
| 99 cm | 99 | 亮 | 临界内侧取整为 99 |
| 100 cm | 100 | 灭 | 等于 1 m 归入灭灯侧 |
| 150 cm | 150 | 灭 | 读数与卷尺一致 |
| 300 cm | 300 | 灭 | 正对靶面时稳定 |

完整 CSV 见 [`data/measurement.csv`](data/measurement.csv)，验证摘要见 [`verification/test-results.md`](verification/test-results.md)。

## 测距原理

声波往返总路程是距离的 2 倍：

\[
d=\frac{v t}{2}
\]

取室温声速约 \(340\ \text{m/s}\) 时，工程上常用回波时间微秒数除以 58 得到厘米数：

```cpp
distance_cm = echo_us / 58.0f;
```

## 目录结构

```text
ultrasonic-rangefinder/
├─ README.md
├─ docs/
│  ├─ index.html
│  └─ assets/
├─ firmware/
│  ├─ UltrasonicRangefinder_Team/
│  └─ UltrasonicRangefinder_Original/
├─ data/
│  └─ measurement.csv
└─ verification/
   └─ test-results.md
```

## GitHub Pages 展示页

仓库发布后，可在 **Settings → Pages** 中选择 `main` 分支和 `/docs` 目录，访问项目展示页：

```text
https://<你的GitHub用户名>.github.io/<仓库名>/
```

## 隐私说明

本公开仓库不包含课程报告封面上的学号、签字、联系方式等信息；完整报告和 Poster 按课程要求通过 Canvas 或纸质方式提交。
