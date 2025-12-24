#include "stm32f10x.h"
#include "Delay.h"
#include "Serial.h"

// 超级简单的测试程序
int main(void)
{
	Serial_Init();		// 串口初始化
	
	// 启动提示
	Serial_SendString("=== STM32 Started ===\r\n");
	
	while (1)
	{
		// 每秒发送一次
		Serial_SendString("Test\r\n");
		Delay_ms(1000);
	}
}
