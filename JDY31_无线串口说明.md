# JDY-31蓝牙模块无线串口使用说明

## 1. 硬件连接

### JDY-31模块引脚接线
```
JDY-31 模块    →    STM32F103C8
━━━━━━━━━━━━━━━━━━━━━━━━━━━━
VCC (3.3V/5V)  →    3.3V 或 5V
GND            →    GND
TXD            →    PB11 (USART1_RX重映射)
RXD            →    PB10 (USART1_TX重映射)
```

### 注意事项
- JDY-31支持3.3V和5V供电（推荐使用3.3V）
- TX连RX，RX连TX（交叉连接）
- 如果供电不稳定，可在VCC和GND间加一个0.1uF退耦电容

## 2. 软件配置

### 串口参数（已在代码中配置）
- 波特率：9600 bps（JDY-31默认值）
- 数据位：8位
- 停止位：1位
- 校验位：无
- 流控：无

### 代码已实现的功能

#### (1) 串口初始化
```c
Serial_Init();  // 配置USART1为收发模式，波特率9600，开启接收中断
```

#### (2) 发送数据函数
```c
Serial_SendByte(0x41);                      // 发送单个字节
Serial_SendArray(array, length);            // 发送数组
Serial_SendString("Hello JDY-31\r\n");      // 发送字符串
Serial_SendNumber(123, 3);                  // 发送数字
Serial_Printf("Value: %d\r\n", value);      // 格式化输出
```

#### (3) 接收数据函数

**方法1：单字节接收**
```c
if (Serial_GetRxFlag() == 1) {              // 检测是否收到数据
    uint8_t data = Serial_GetRxData();      // 获取接收到的数据
    // 处理数据...
}
```

**方法2：数据包接收**（格式：`@数据内容\r`）
```c
if (Serial_GetRxPacket_RxFlag() == 1) {     // 检测是否收到完整数据包
    // Serial_RxPacket[] 中存放接收到的数据
    OLED_ShowString(1, 1, (char*)Serial_RxPacket);
}
```

## 3. 使用步骤

### 步骤1：硬件连接
按照上述接线图连接JDY-31模块到STM32

### 步骤2：上电配对
1. 给STM32和JDY-31模块上电
2. JDY-31的LED会闪烁，表示等待配对
3. 使用手机蓝牙搜索设备（设备名称通常为"JDY-31"）
4. 配对密码默认为：1234 或 0000
5. 配对成功后LED常亮

### 步骤3：测试通信

#### 使用手机APP测试（推荐）
推荐使用的串口调试APP：
- Android: "串口调试助手" 或 "蓝牙串口"
- iOS: "LightBlue" 或 "Bluetooth Terminal"

#### 使用电脑测试
1. 电脑需要有蓝牙功能
2. 配对JDY-31设备
3. 查看COM口号（设备管理器 → 端口）
4. 使用串口调试助手连接对应COM口，波特率9600

### 步骤4：数据通信

**发送测试：**
- STM32通过`Serial_SendString()`发送的数据会通过JDY-31传输到手机/电脑
- 在手机APP中可以看到接收到的数据

**接收测试：**
- 在手机APP中发送数据
- STM32会通过中断接收数据
- 使用`Serial_GetRxFlag()`或`Serial_GetRxPacket_RxFlag()`检测并处理

## 4. 代码示例

### 示例1：简单回显（Echo）
```c
int main(void)
{
    OLED_Init();
    Serial_Init();
    
    Serial_SendString("JDY-31 Ready\r\n");
    
    while (1)
    {
        if (Serial_GetRxFlag() == 1) {
            uint8_t data = Serial_GetRxData();
            Serial_SendByte(data);      // 回显接收到的数据
        }
    }
}
```

### 示例2：命令控制LED
```c
int main(void)
{
    LED_Init();
    Serial_Init();
    
    while (1)
    {
        if (Serial_GetRxPacket_RxFlag() == 1) {
            if (strcmp((char*)Serial_RxPacket, "LED_ON") == 0) {
                LED_On();
                Serial_SendString("LED已点亮\r\n");
            }
            else if (strcmp((char*)Serial_RxPacket, "LED_OFF") == 0) {
                LED_Off();
                Serial_SendString("LED已熄灭\r\n");
            }
        }
    }
}
```

### 示例3：定时发送传感器数据
```c
int main(void)
{
    Serial_Init();
    uint16_t counter = 0;
    
    while (1)
    {
        // 每秒发送一次数据
        Serial_Printf("Count: %d\r\n", counter++);
        Delay_ms(1000);
    }
}
```

## 5. 数据包协议说明

代码中实现了一个简单的数据包协议：
- **包头**：`@`
- **数据内容**：任意字符
- **包尾**：`\r`（回车符）

### 示例：
发送命令：`@LED_ON\r`
- 中断函数会自动识别包头和包尾
- 提取出中间的数据 "LED_ON" 存入 `Serial_RxPacket[]`
- 设置标志位 `Serial_RxPacket_RxFlag = 1`

## 6. 常见问题

### Q1: 无法配对蓝牙？
- 检查JDY-31供电是否正常（LED是否闪烁）
- 确认蓝牙距离在有效范围内（约10米）
- 尝试重启模块

### Q2: 配对成功但无数据传输？
- 检查TX/RX是否正确交叉连接
- 确认波特率是否匹配（默认9600）
- 检查代码中是否调用了`Serial_Init()`

### Q3: 接收数据乱码？
- 检查波特率设置
- 确认供电电压稳定
- 检查接线是否有松动

### Q4: 只能发送不能接收？
- 检查PA10引脚连接
- 确认NVIC中断是否正确配置
- 检查中断服务函数`USART1_IRQHandler`是否被定义

## 7. 进阶功能

### 修改波特率
在`Serial_Init()`中修改：
```c
USART_InitStructure.USART_BaudRate = 115200;  // 改为115200
```
注意：需要先用AT命令配置JDY-31模块波特率

### AT命令配置JDY-31
JDY-31支持AT命令配置：
- 查询版本：`AT+VERSION`
- 修改名称：`AT+NAMEMyDevice`
- 修改波特率：`AT+BAUD4`（4代表9600）
- 修改密码：`AT+PIN1234`

## 8. 性能参数

- **通信距离**：空旷环境约10米
- **传输速率**：实际约6-7KB/s（波特率9600时）
- **功耗**：配对时约8-10mA，通信时约15-20mA
- **延迟**：约20-50ms

## 9. 项目文件说明

- `Hardware/Serial.c`：串口驱动实现（已更新支持JDY-31）
- `Hardware/Serial.h`：串口驱动头文件
- `User/main_jdy31_example.c`：JDY-31使用示例代码
- `JDY31_无线串口说明.md`：本说明文档

## 10. 技术支持

如有问题，请检查：
1. 硬件连接是否正确
2. 供电是否稳定
3. 代码是否正确编译
4. 蓝牙是否成功配对

祝使用愉快！
