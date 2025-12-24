#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

uint8_t RxData;		// 接收到的数据

int main(void)
{
	/*模块初始化*/
	OLED_Init();						//OLED初始化
	Serial_Init();						//串口初始化（JDY-31蓝牙模块）
	
	OLED_ShowString(1, 1, "JDY-31 Ready");	// 显示就绪信息
	
	/*测试发送：通过JDY-31发送数据到手机/电脑*/
	Serial_SendString("JDY-31 BT Init OK!\r\n");	// 发送初始化信息
	
	while (1)
	{
		/* 方法1：接收单个字节数据 */
		if (Serial_GetRxFlag() == 1)				// 如果接收到数据
		{
			RxData = Serial_GetRxData();			// 获取接收到的数据
			Serial_SendByte(RxData);				// 将接收到的数据通过JDY-31回传（回显）
			OLED_ShowHexNum(2, 1, RxData, 2);		// OLED显示接收到的数据
		}
		
		/* 方法2：接收数据包（格式：@数据内容\r）*/
		if (Serial_GetRxPacket_RxFlag() == 1)		// 如果接收到数据包
		{
			OLED_ShowString(3, 1, "                ");	// 清空显示
			OLED_ShowString(3, 1, (char*)Serial_RxPacket);	// OLED显示接收到的数据包
			
			// 通过JDY-31回传接收到的数据包
			Serial_SendString("Recv: ");
			Serial_SendString((char*)Serial_RxPacket);
			Serial_SendString("\r\n");
			
			// 命令处理示例
			if (strcmp((char*)Serial_RxPacket, "LED_ON") == 0)
			{
				// LED点亮命令
				Serial_SendString("LED ON\r\n");
			}
			else if (strcmp((char*)Serial_RxPacket, "LED_OFF") == 0)
			{
				// LED熄灭命令
				Serial_SendString("LED OFF\r\n");
			}
		}
		
		/* 定时发送数据测试（每2秒发送一次） */
		static uint32_t lastTime = 0;
		if (++lastTime >= 2000000)	// 简单延时计数
		{
			lastTime = 0;
			Serial_Printf("Time: %d\r\n", lastTime);	// 通过JDY-31发送格式化字符串
		}
	}
}
