#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

/**
  * JDY-31蓝牙配对测试程序
  * 功能：测试蓝牙连接，显示配对状态，回显接收数据
  */

int main(void)
{
	uint8_t counter = 0;
	
	/*模块初始化*/
	OLED_Init();
	Serial_Init();
	
	/*显示初始信息*/
	OLED_ShowString(1, 1, "JDY-31 BT Test");
	OLED_ShowString(2, 1, "Waiting...");
	
	/*发送启动信息（如果配对成功会在手机/电脑端看到）*/
	Serial_SendString("\r\n=============================\r\n");
	Serial_SendString("JDY-31 Bluetooth Ready!\r\n");
	Serial_SendString("STM32 is waiting for data...\r\n");
	Serial_SendString("=============================\r\n\r\n");
	
	while (1)
	{
		/*方法1：单字节回显测试*/
		if (Serial_GetRxFlag() == 1)
		{
			uint8_t data = Serial_GetRxData();
			
			/*显示接收到的数据*/
			OLED_ShowString(2, 1, "Connected!  ");
			OLED_ShowString(3, 1, "RX: ");
			OLED_ShowHexNum(3, 5, data, 2);
			OLED_ShowChar(3, 8, data);  // 显示字符
			
			/*回显数据（重要：证明连接成功）*/
			Serial_SendByte(data);
			Serial_SendString(" <- Echo\r\n");
		}
		
		/*方法2：数据包处理（格式：@内容\r）*/
		if (Serial_GetRxPacket_RxFlag() == 1)
		{
			OLED_ShowString(4, 1, "                ");
			OLED_ShowString(4, 1, (char*)Serial_RxPacket);
			
			/*回复数据包*/
			Serial_SendString("Received: ");
			Serial_SendString((char*)Serial_RxPacket);
			Serial_SendString("\r\n");
			
			/*命令测试*/
			if (strcmp((char*)Serial_RxPacket, "PING") == 0)
			{
				Serial_SendString("PONG\r\n");
			}
			else if (strcmp((char*)Serial_RxPacket, "STATUS") == 0)
			{
				Serial_Printf("System OK, Count=%d\r\n", counter);
			}
			else if (strcmp((char*)Serial_RxPacket, "HELP") == 0)
			{
				Serial_SendString("Commands:\r\n");
				Serial_SendString("  @PING\\r   - Test connection\r\n");
				Serial_SendString("  @STATUS\\r - Get status\r\n");
				Serial_SendString("  @HELP\\r   - Show this\r\n");
			}
		}
		
		/*定时发送心跳包（每3秒）*/
		static uint32_t lastTime = 0;
		lastTime++;
		if (lastTime >= 3000000)
		{
			lastTime = 0;
			counter++;
			
			/*发送心跳信息*/
			Serial_Printf("Heartbeat #%d - System Running\r\n", counter);
			OLED_ShowNum(2, 10, counter, 3);
		}
	}
}
