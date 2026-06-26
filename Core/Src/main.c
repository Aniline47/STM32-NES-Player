/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dac.h"
#include "dma.h"
#include "dma2d.h"
#include "fatfs.h"
#include "ltdc.h"
#include "mdma.h"
#include "memorymap.h"
#include "quadspi.h"
#include "sdmmc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include <string.h>
#include "w25qxx_qspi.h"
#include "lcd_rgb.h"
//#include "lcd_test.h" // 仅用于测试，该文件不是必须，用户移植的时候可以舍弃
//#include "test.h"
//#include "converted_code.h"
#include "touch_800x480.h"
#include <stdbool.h>
#include "ff.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
#include "file_operate.h" 
#include "bsp_driver_sd.h"
#include "FreeRTOS.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "lvgl.h"
#include "lv_demos.h"
#include "simple_test.h"
#include "InfoNES.h"
#include <stdlib.h>
#include "InfoNES_System.h"
#include "file_simple_test.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RXBUFF_SIZE	(32*1024)
#define TXBUFF_SIZE	(32*1024)
#define SDRAM_TEST_SIZE	(i-1)/TXBUFF_SIZE
#define SDRAM_REAL_SIZE	SDRAM_Size/TXBUFF_SIZE
#define W25QXX_TEST_SIZE	(c-1)/TXBUFF_SIZE
#define W25QXX_REAL_SIZE	W25QxJV_FLASH_SIZE/TXBUFF_SIZE
#define W25Qxx_NumByteToTest   	32*1024					// 测试数据的长度，64K
#define MAX_INPUT_LENGTH 18
#define HOLD_TIME_MS 1000 // 长按识别阈值
#define COOL_DOWN_TIME_MS 150 // 冷却时间
#define POLL_INTERVAL_MS 50 // 轮询间隔时间
#define LONG_PRESS_THRESHOLD_COUNT (COOL_DOWN_TIME_MS / POLL_INTERVAL_MS) // 长按阈值计数
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__attribute__((section (".RAM_SDRAM"))) WORD WorkFrame[(NES_DISP_WIDTH * NES_DISP_HEIGHT * sizeof(WORD))];   
uint8_t rx_buff[RXBUFF_SIZE];
uint8_t tx_buff[TXBUFF_SIZE];
uint8_t check_buff[100]="一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一一";
int i=0;int j=0;
uint64_t c=0;
bool mount=0;
//int gSysTickDelay1EN,gSysTickDelay1,gSysTickStart1;
//int gSysTickDelay2EN,gSysTickDelay2,gSysTickStart2;
//int gSysTickDelay3EN,gSysTickDelay3,gSysTickStart3;
//int gSysTickDelay4EN,gSysTickDelay4,gSysTickStart4;
int line=5;
int row=5;
uint8_t keyboard[4][4]={{1,2,3,10},{4,5,6,11},{7,8,9,12},{13,0,14,15}};
uint8_t keycode=16;
uint8_t key_flag=0;
int key1,key2,key3,key4;
extern int sw1,sw2,sw3,sw4;
char data[MAX_INPUT_LENGTH+1] = ""; // 数据存储字符串
int mode=0;
int o=0;
int active = 0; // 默认a=0
uint8_t back_flag;
//uint8_t temp1[50] = "hello sudaroot\r\n";
//uint8_t temp2[50] = {0};
uint8_t *temp3 = (uint8_t*)QSPI_BASE;
//char SDPath[4];			// SD卡逻辑驱动路径
static uint32_t lastPressTime = 0; // 上次按键被按下时的时间戳
static int lastKeyCode = -1; // 上次按键的keyCode
static bool isKeyPressedHandled = false; // 标记按键是否已被处理
static bool isKeyContinuePressed = false; // 标记按键是否已被处理
static bool check = false; // 标记按键是否已被处理
static int pressCount = 0; // 连续检测到按键的次数
static uint32_t currentTime;
static uint32_t lastContinuePressTime = 0; // 上次按键被按下时的时间戳
char file_name_game[128];
uint8_t switch_flag = 0;
uint8_t nes_flag = 0;
int argc;
char *argv;
/********************************************** 变量定义 *******************************************/
FATFS 	SD_FatFs; 		// 文件系统对象
FRESULT 	MyFile_Res;    // 操作结果 

/********************************************** 函数声明 *******************************************/
void FatFs_Check(void);				// 判断FatFs是否挂载成功，若没有创建FatFs则格式化SD卡
void FatFs_GetVolume(void);		// 计算设备容量
uint8_t  FatFs_FileTest(void);	// 文件创建和写入测试
void SystemClock_Config(void);	// 系统时钟配置
extern const unsigned char _acContra[];
extern const unsigned char AnsiChar_data[];
int32_t QSPI_Status ; 		 //检测标志位
uint16_t ADC_Value_1;
uint16_t ADC_Value_2;
char file_full_path[128];
//uint32_t W25Qxx_TestAddr  =	0	;							// 测试地址
//uint8_t  W25Qxx_WriteBuffer[W25Qxx_NumByteToTest];		//	写数据数组
//uint8_t  W25Qxx_ReadBuffer[W25Qxx_NumByteToTest];		//	读数据数组

//uint64_t ExecutionTime_Begin_UART_1,ExecutionTime_End_UART_1,ExecutionTime_UART_1=0,ExecutionTime_UART=0;
//uint64_t ExecutionTime_Begin_UART_2,ExecutionTime_End_UART_2,ExecutionTime_UART_2=0,ExecutionTime_UART2=0;
//uint64_t ExecutionTime_Begin_PRINT_1,ExecutionTime_End_PRINT_1,ExecutionTime_PRINT_1=0,ExecutionTime_PRINT=0;
//uint64_t ExecutionTime_Begin_PRINT_2,ExecutionTime_End_PRINT_2,ExecutionTime_PRINT_2=0,ExecutionTime_PRINT2=0;
//uint64_t ExecutionTime_Begin_LTDC,ExecutionTime_End_LTDC,ExecutionTime_LTDC=0,ExecutionTime_LTDC2=0;
//#define	NumOf_Blocks	64

//#define 	Test_BlockSize  ((BLOCKSIZE * NumOf_Blocks) >> 2)	 //定义数据大小,SD块大小为512字节，因为是32位的数组，所以这里除以4
//#define	Test_Addr 	 0x00


int32_t SD_Status ; 		 //SD卡检测标志位
//uint32_t SD_WriteBuffer[Test_BlockSize];	//	写数据数组
//uint32_t SD_ReadBuffer[Test_BlockSize];	//	读数据数组
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#pragma import(__use_no_semihosting_swi)
struct __FILE { int handle; /* Add whatever you need here */ };
FILE __stdout;
FILE __stdin;

int fputc(int ch, FILE *f)  
{
	HAL_UART_Transmit(&huart1,(uint8_t *)&ch,1,0xFFFF);
	return ch;
}
int fgetc(FILE *f)
{
  uint8_t ch = 0;
  HAL_UART_Receive(&huart1,&ch,1,0xFFFF);
  return ch;
}
/*
//SDRAM内存测试	    
void fsmc_sdram_test()
{  
	__IO uint32_t i=0;  	  
	__IO uint32_t temp=0;	   
	__IO uint32_t sval=0;	//在地址0读到的数据	  				   
  
	//每隔16K字节,写入一个数据,总共写入2048个数据,刚好是32M字节
	for(i=0;i<32*1024*1024;i+=16*1024)
	{
		*(__IO uint32_t*)(SDRAM_BANK_ADDR+i)=temp; 
		temp++;
	}
	//依次读出之前写入的数据,进行校验		  
 	for(i=0;i<32*1024*1024;i+=16*1024) 
	{	
  		temp=*(__IO uint32_t*)(SDRAM_BANK_ADDR+i);
		if(i==0)sval=temp;
 		else if(temp<=sval)break;//后面读出的数据一定要比第一次读到的数据大.	   		   
		printf("SDRAM Capacity:%dKB\r\n",(uint16_t)(temp-sval+1)*16);//打印SDRAM容量
 	}					 
}


// @brief  Configure the QSPI in memory-mapped mode
// @retval QSPI memory status

static uint32_t QSPI_EnableMemoryMappedMode(QSPI_HandleTypeDef *QSPIHandle)
{
  QSPI_CommandTypeDef      s_command;
  QSPI_MemoryMappedTypeDef s_mem_mapped_cfg;
 
// Configure the command for the read instruction 
  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.Instruction       = QUAD_INOUT_FAST_READ_CMD;
  s_command.AddressMode       = QSPI_ADDRESS_4_LINES;
  s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DataMode          = QSPI_DATA_4_LINES;
  s_command.DummyCycles       = 6;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_HALF_CLK_DELAY;
  s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;
 
 //Configure the memory mapped mode 
  s_mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
  s_mem_mapped_cfg.TimeOutPeriod     = 0;
 
	if (HAL_QSPI_MemoryMapped(QSPIHandle, &s_command, &s_mem_mapped_cfg) != HAL_OK)	// 进行配置
	{
		return QSPI_ERROR; 	// 设置内存映射模式错误
	}

	return QSPI_OK; // 配置成功

}



uint8_t SDRAM_Test(void)
{
	uint32_t i = 0;			// 计数变量
	uint16_t ReadData = 0; 	// 读取到的数据
	uint8_t  ReadData_8b;

	uint32_t ExecutionTime_Begin;		// 开始时间
	uint32_t ExecutionTime_End;		// 结束时间
	uint32_t ExecutionTime;				// 执行时间	
	float    ExecutionSpeed;			// 执行速度
	
	printf("\r\n*****************************************************************************************************\r\n");		
	printf("\r\n进行速度测试>>>\r\n");
// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for (i = 0; i < SDRAM_Size/4; i++)
	{
 		*(__IO uint32_t*) (SDRAM_BANK_ADDR + 4*i) = (uint32_t)i;		// 写入数据
	}

	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以32位数据宽度写入数据，大小：%d MB，耗时: %d ms, 写入速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);

// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for (i = 0; i < SDRAM_Size/2; i++)
	{
 		*(__IO uint16_t*) (SDRAM_BANK_ADDR + 2*i) = (uint16_t)i;		// 写入数据
	}

	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以16位数据宽度写入数据，大小：%d MB，耗时: %d ms, 写入速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);

// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for (i = 0; i < SDRAM_Size; i++)
	{
 		*(__IO uint8_t*) (SDRAM_BANK_ADDR + i) = (uint8_t)i;		// 写入数据
	}

	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以8位数据宽度写入数据，大小：%d MB，耗时: %d ms, 写入速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);

// 读取	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for(i = 0; i < SDRAM_Size/4; i++ )
	{
		ReadData = *(__IO uint32_t*)(SDRAM_BANK_ADDR + 4 * i );  // 从SDRAM读出数据	
	}
	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以32位数据宽度读取数据完毕，大小：%d MB，耗时: %d ms, 读取速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);
	
// 读取	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for(i = 0; i < SDRAM_Size/2; i++ )
	{
		ReadData = *(__IO uint16_t*)(SDRAM_BANK_ADDR + 2 * i );  // 从SDRAM读出数据	
	}
	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以16位数据宽度读取数据完毕，大小：%d MB，耗时: %d ms, 读取速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);
	
// 读取	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	for(i = 0; i < SDRAM_Size; i++ )
	{
		ReadData = *(__IO uint8_t*)(SDRAM_BANK_ADDR + i );  // 从SDRAM读出数据	
	}
	ExecutionTime_End		= HAL_GetTick();											// 获取 systick 当前时间，单位ms
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 				// 计算擦除时间，单位ms
	ExecutionSpeed = (float)SDRAM_Size /1024/1024 /ExecutionTime*1000 ; 	// 计算速度，单位 MB/S	
	
	printf("\r\n以8位数据宽度读取数据完毕，大小：%d MB，耗时: %d ms, 读取速度：%.2f MB/s\r\n",SDRAM_Size/1024/1024,ExecutionTime,ExecutionSpeed);
	
// 数据校验 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>   
		
	printf("\r\n*****************************************************************************************************\r\n");		
	printf("\r\n进行数据校验>>>\r\n");
	// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	for (i = 0; i < SDRAM_Size/2; i++)
	{
 		*(__IO uint16_t*) (SDRAM_BANK_ADDR + 2*i) = (uint16_t)i;		// 写入数据
	}

	for(i = 0; i < SDRAM_Size/2;i++ )
	{
		ReadData = *(__IO uint16_t*)(SDRAM_BANK_ADDR + 2 * i );  // 从SDRAM读出数据	
		if( ReadData != (uint16_t)i )      //检测数据，若不相等，跳出函数,返回检测失败结果。
		{
			printf("\r\nSDRAM测试失败！！\r\n");
			return ERROR;	 // 返回失败标志
		}
	}
	
	printf("\r\n16位数据宽度读写通过，以8位数据宽度写入数据\r\n");
	for (i = 0; i < 255; i++)
	{
 		*(__IO uint8_t*) (SDRAM_BANK_ADDR + i) =  (uint8_t)i;
	}	
	printf("写入完毕，读取数据并比较...\r\n");
	for (i = 0; i < 255; i++)
	{
		ReadData_8b = *(__IO uint8_t*) (SDRAM_BANK_ADDR + i);
		if( ReadData_8b != (uint8_t)i )      //检测数据，若不相等，跳出函数,返回检测失败结果。
		{
			printf("8位数据宽度读写测试失败！！\r\n");
			printf("请检查NBL0和NBL1的连接\r\n");	
			return ERROR;	 // 返回失败标志
		}
	}		
	printf("8位数据宽度读写通过\r\n");
	printf("SDRAM读写测试通过，系统正常\r\n");
	return SUCCESS;	 // 返回成功标志
}



//	函 数 名: QSPI_W25Qxx_Test
//	入口参数: 无
//	返 回 值: QSPI_W25Qxx_OK - 测试成功并通过
//	函数功能: 进行简单的读写测试，并计算速度
//	说    明: 无	



int8_t QSPI_W25Qxx_Test(void)		//Flash读写测试
{
	uint32_t i = 0;	// 计数变量
	uint32_t ExecutionTime_Begin;		// 开始时间
	uint32_t ExecutionTime_End;		// 结束时间
	uint32_t ExecutionTime;				// 执行时间	
	float    ExecutionSpeed;			// 执行速度

// 擦除 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>   
	
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	QSPI_Status 			= W25Qx_QSPI_Erase_Block(W25Qxx_TestAddr);	// 擦除32K字节
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime = ExecutionTime_End - ExecutionTime_Begin; // 计算擦除时间，单位ms
	
	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\nW25Q64 擦除成功, 擦除32K字节所需时间: %d ms\r\n",ExecutionTime);		
	}
	else
	{
		printf ("\r\n 擦除失败!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}	
	
// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	for(i=0;i<W25Qxx_NumByteToTest;i++)  //先将数据写入数组
	{
		W25Qxx_WriteBuffer[i] = i;
	}
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	QSPI_Status				= W25Qx_QSPI_Write(W25Qxx_WriteBuffer,W25Qxx_TestAddr,W25Qxx_NumByteToTest); // 写入数据
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 		// 计算擦除时间，单位ms
	ExecutionSpeed = (float)W25Qxx_NumByteToTest/1024 / ExecutionTime *1000; // 计算写入速度，单位 KB/S
	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n写入成功,数据大小：%d KB, 耗时: %d ms, 写入速度：%.2f KB/s\r\n",W25Qxx_NumByteToTest/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n写入错误!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}		
		
	
	
// 读取整片Flash的数据，用以测试速度 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	
	printf ("\r\n*****************************************************************************************************\r\n");		
	printf ("\r\n上面的测试中，读取的数据比较小，耗时很短，加之测量的最小单位为ms，计算出的读取速度误差较大\r\n");		
	printf ("\r\n接下来读取整片flash的数据用以测试速度，这样得出的速度误差比较小\r\n");		
	printf ("\r\n开始读取>>>>\r\n");		
		ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms		
	
	for(i=0;i<W25QxJV_FLASH_SIZE/(W25Qxx_NumByteToTest);i++)	// 每次读取 W25Qxx_NumByteToTest 字节的数据
	{
		W25Qx_QSPI_FastRead(W25Qxx_ReadBuffer,W25Qxx_TestAddr,W25Qxx_NumByteToTest);   // 从 QSPI_Mem_Addr 地址处，拷贝数据到 W25Qxx_ReadBuffer
		W25Qxx_TestAddr = W25Qxx_TestAddr + W25Qxx_NumByteToTest;		
	}
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 					// 计算擦除时间，单位ms
	ExecutionSpeed = (float)W25QxJV_FLASH_SIZE/1024/1024 / ExecutionTime*1000 ; 	// 计算读取速度，单位 MB/S 

	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n间接模式读取成功,数据大小：%d MB, 耗时: %d ms, 读取速度：%.2f MB/s \r\n",W25QxJV_FLASH_SIZE/1024/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n读取错误!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}	
	
	W25Qxx_TestAddr=0;
	// 写入 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	for(i=0;i<W25Qxx_NumByteToTest;i++)  //先将数据写入数组
	{
		W25Qxx_WriteBuffer[i] = i;
	}
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	QSPI_Status				= W25Qx_QSPI_Write(W25Qxx_WriteBuffer,W25Qxx_TestAddr,W25Qxx_NumByteToTest); // 写入数据
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 		// 计算擦除时间，单位ms
	ExecutionSpeed = (float)W25Qxx_NumByteToTest/1024 / ExecutionTime *1000; // 计算写入速度，单位 KB/S
	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n写入成功,数据大小：%d KB, 耗时: %d ms, 写入速度：%.2f KB/s\r\n",W25Qxx_NumByteToTest/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n写入错误!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}		
	// 读取	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 
	
	printf ("\r\n*****************************************************************************************************\r\n");	
	
	QSPI_Status = QSPI_EnableMemoryMappedMode(&hqspi); // 配置QSPI为内存映射模式
	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n进入内存映射模式成功，开始读取>>>>\r\n");		
	}
	else
	{
		printf ("\r\n内存映射错误！！  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}			

	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms	
	memcpy(W25Qxx_ReadBuffer,(uint8_t *)W25QxJV_Mem_Addr+W25Qxx_TestAddr,W25Qxx_NumByteToTest);  // 从 QSPI_Mem_Addr +W25Qxx_TestAddr 地址处，拷贝数据到 W25Qxx_ReadBuffer
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 					// 计算擦除时间，单位ms
	ExecutionSpeed = (float)W25Qxx_NumByteToTest/1024/1024 / ExecutionTime*1000 ; 	// 计算读取速度，单位 MB/S 
	
	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n读取成功,数据大小：%d KB, 耗时: %d ms, 读取速度：%.2f MB/s \r\n",W25Qxx_NumByteToTest/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n读取错误!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}			
	
// 数据校验 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>   
	
	for(i=0;i<W25Qxx_NumByteToTest;i++)	//验证读出的数据是否等于写入的数据
	{
		if( W25Qxx_WriteBuffer[i] != W25Qxx_ReadBuffer[i] )	//如果数据不相等，则返回0	
		{
			printf ("\r\n数据校验失败!!!!!\r\n");	
			while(1);
		}
	}			
	printf ("\r\n校验通过!!!!! QSPI驱动W25Q64测试正常\r\n");		
	
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms		
	
	for(i=0;i<W25QxJV_FLASH_SIZE/(W25Qxx_NumByteToTest);i++)	// 每次读取 W25Qxx_NumByteToTest 字节的数据
	{
		memcpy(W25Qxx_ReadBuffer,(uint8_t *)W25QxJV_Mem_Addr+W25Qxx_TestAddr,W25Qxx_NumByteToTest);   // 从 QSPI_Mem_Addr 地址处，拷贝数据到 W25Qxx_ReadBuffer
		W25Qxx_TestAddr = W25Qxx_TestAddr + W25Qxx_NumByteToTest;		
	}
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 					// 计算擦除时间，单位ms
	ExecutionSpeed = (float)W25QxJV_FLASH_SIZE/1024/1024 / ExecutionTime*1000 ; 	// 计算读取速度，单位 MB/S 

	if( QSPI_Status == QSPI_OK )
	{
		printf ("\r\n读取成功,数据大小：%d MB, 耗时: %d ms, 读取速度：%.2f MB/s \r\n",W25QxJV_FLASH_SIZE/1024/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n读取错误!!!!!  错误代码:%d\r\n",QSPI_Status);
		while (1);
	}	
	


	return QSPI_OK ;  // 测试通过	
}

uint8_t ltdc_test(void)
{
	for(i=0;i<4;i++)
	{
		switch (i)		// 切换背景色
		{
			case 0: LCD_SetBackColor(LCD_RED); 		break;	
			case 1: LCD_SetBackColor(LCD_GREEN); 	break;				
			case 2: LCD_SetBackColor(LCD_BLUE); 		break;
			case 3: LCD_SetBackColor(LCD_WHITE); 		break;			
			default:	break;			
		}
		LCD_Clear();		// 清屏
		HAL_Delay(2000);	// 延时
	}
	LCD_Backlight_OFF;
	HAL_Delay(1000);
	LCD_Backlight_ON;
	LCD_SetColor(LCD_RED); 
	for(int i=0;i<480;i++){
		LCD_DrawLine(0,i,800,i);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_GREEN); 
	for(int i=0;i<480;i++){
		LCD_DrawLine(0,i,800,i);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_BLUE); 
	for(int i=0;i<480;i++){
		LCD_DrawLine(0,i,800,i);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_WHITE); 
	for(int i=0;i<480;i++){
		LCD_DrawLine(0,i,800,i);
		HAL_Delay(10);
	}
		LCD_SetColor(LCD_RED); 
	for(int i=0;i<800;i++){
		LCD_DrawLine(i, 0,i, 480);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_GREEN); 
	for(int i=0;i<800;i++){
		LCD_DrawLine(i, 0,i, 480);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_BLUE); 
	for(int i=0;i<800;i++){
		LCD_DrawLine(i, 0,i, 480);
		HAL_Delay(10);
	}
	LCD_SetColor(LCD_WHITE); 
	for(int i=0;i<800;i++){
		LCD_DrawLine(i, 0,i, 480);
		HAL_Delay(10);
	}
	LCD_SetBackColor(0XFF33FFFF);
	ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	LCD_Clear();
	ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
	printf("清屏需要的时间为%lld ms\n",ExecutionTime_LTDC);
	HAL_Delay(2000);
	ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//	LCD_Color_Fill(0,0,800,480,code_test);
	ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
	printf("显示图片需要的时间为%lld ms\n",ExecutionTime_LTDC);
	HAL_Delay(2000);
	LCD_SetColor(LCD_GREEN); 
	LCD_SetTextFont(&CH_Font32);		
	ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	LCD_DisplayText(0,10,"厦门大学厦门大学厦门大学厦门大学厦门大学厦门大学厦"); 
	ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
	printf("显示满一行32*32汉字需要的时间为%lld ms\n",ExecutionTime_LTDC);
	HAL_Delay(2000);
	return HAL_OK ;  // 测试通过	
}

void handleKeycode(int keycode, char data[]) {
    switch(keycode) {
        case 0 ... 9:
            if(strlen(data) < MAX_INPUT_LENGTH){
                char temp[2] = {keycode + '0', '\0'};
                strcat(data, temp);
            }
            break;
        case 10:
            if(strlen(data) < MAX_INPUT_LENGTH){
                strcat(data, "X");
            }
            break;
        case 11:
            if(strlen(data) > 0){
								data[strlen(data)-1] = '\0';
								LCD_DisplayText(100,110,"                  ");	
            }
            break;
        case 12:
            data[0] = '\0';;
						LCD_DisplayText(100,110,"                  ");	
            break;
        case 13:
            if(strlen(data) < MAX_INPUT_LENGTH){
                strcat(data, "*");
            }
            break;
        case 14:
            if(strlen(data) < MAX_INPUT_LENGTH){
                strcat(data, "#");
            }
            break;
        case 15:
            if(strcmp(data, "37120222203394") == 0) {
								LCD_DisplayText(30,390,"验证成功"); 
            } else {
                LCD_DisplayText(30,390,"验证失败"); 
            }
						check=1;
            break;
        default:
            // 对于其他情况不做处理
            break;
    }

    // 操作结束后将line和row恢复到不可用状态（设为5），keycode恢复到16
}
*/

// 函数：SD卡测试
//	功能：SD卡块读写测试
//	返回值：BSP_ERROR_NONE - 读写测试成功
//
/*
uint8_t SD_Test(void)
{
	uint32_t i = 0;	
	uint32_t ExecutionTime_Begin;		// 开始时间
	uint32_t ExecutionTime_End;		// 结束时间
	uint32_t ExecutionTime;				// 执行时间	
	float    ExecutionSpeed;			// 执行速度

// 擦除 >>>>>>>    
		
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	SD_Status = BSP_SD_Erase(Test_Addr, NumOf_Blocks);
	while(BSP_SD_GetCardState() != SD_TRANSFER_OK);	//等待通信结束	
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime = ExecutionTime_End - ExecutionTime_Begin; // 计算擦除时间，单位ms
	
	if( SD_Status == MSD_OK )
	{
		printf ("\r\n 擦除成功, 擦除所需时间: %d ms\r\n",ExecutionTime);		
	}
	else
	{
		printf ("\r\n 擦除失败!!!!!  错误代码:%d\r\n",SD_Status);
		while (1);
	}		
	
// 写入 >>>>>>>    
	for(i=0;i<Test_BlockSize;i++)	//将要写入SD卡的数据写入数组
	{
		SD_WriteBuffer[i] = i;
	}
	
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms	
	SD_Status = BSP_SD_WriteBlocks(SD_WriteBuffer, Test_Addr, NumOf_Blocks,0xffff);	//块写入	
	while(BSP_SD_GetCardState() != SD_TRANSFER_OK);	//等待通信结束	
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms
	
	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 		// 计算擦除时间，单位ms
	ExecutionSpeed = (float)BLOCKSIZE * NumOf_Blocks / ExecutionTime /1024 ; // 计算写入速度，单位 MB/S	
	if( SD_Status == MSD_OK )
	{
		printf ("\r\n写入成功,数据大小：%d KB, 耗时: %d ms, 写入速度：%.2f MB/s\r\n",BLOCKSIZE * NumOf_Blocks/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n写入错误!!!!!  错误代码:%d\r\n",SD_Status);
		while (1);
	}		
	
	
// 读取 >>>>>>>    
	ExecutionTime_Begin 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms		
	SD_Status = BSP_SD_ReadBlocks(SD_ReadBuffer, Test_Addr, NumOf_Blocks,0xffff);	//块读取
	while(BSP_SD_GetCardState() != SD_TRANSFER_OK);	//等待通信结束	
	ExecutionTime_End		= HAL_GetTick();	// 获取 systick 当前时间，单位ms

	ExecutionTime  = ExecutionTime_End - ExecutionTime_Begin; 						// 计算擦除时间，单位ms
	ExecutionSpeed = (float)BLOCKSIZE * NumOf_Blocks / ExecutionTime / 1024 ; 	// 计算读取速度，单位 MB/S 
	
	if( SD_Status == MSD_OK )
	{
		printf ("\r\n读取成功,数据大小：%d KB, 耗时: %d ms, 读取速度：%.2f MB/s \r\n",BLOCKSIZE * NumOf_Blocks/1024,ExecutionTime,ExecutionSpeed);		
	}
	else
	{
		printf ("\r\n读取错误!!!!!  错误代码:%d\r\n",SD_Status);
		while (1);
	}		

// 校验 >>>>>>>   
	for(i=0;i<Test_BlockSize;i++)	//验证读出的数据是否等于写入的数据
	{
		if( SD_WriteBuffer[i] != SD_ReadBuffer[i] )	//如果数据不相等，则返回0	
		{
			printf ("\r\n数据校验失败!!!!!\r\n");	
			while(1);
		}
	}		
	printf ("\r\n校验通过!!!!!SD卡测试正常\r\n");		
	return MSD_OK; 	//数据正确，读写测试通过
}

//创建文本文件
void FatFs_Write123File(TCHAR *filename,uint16_t year, uint8_t month, uint8_t day)
{
	FIL	file;
	UINT bytes_written;
	char str[4]; 
	printf("\r\n*** 创建文本文件: %s ***\r\n", filename);
	FRESULT res = f_open(&file, filename, FA_CREATE_ALWAYS | FA_WRITE);
	//打开/创建文件成功
	if(res == FR_OK)
	{
		
		//字符串必须有换行符"\n"
//		TCHAR str[]="Line1: Hello, FatFs***\n";  
		//不会写入结束符"\0"
//		f_puts(str, &file); 
		for (int i = 0; i <= 100; i++) {
				uint8_t num = (uint8_t)i;
				f_write(&file, &num, sizeof(num), &bytes_written);
		}
    for (int i = 0; i <= 100; i++) {
        sprintf(str, "%d", i);
        res = f_puts(str, &file);
    }
		f_puts("\n", &file); 
		printf("写入文件成功: %s\r\n", filename);
	}
	else
	{
		printf("打开文件失败，错误代码: %d\r\n", res);
	}
	//使用完毕关闭文件
	f_close(&file);
}
//读取一个文本文件的内容
void FatFs_ReadHexFile(TCHAR *filename)
{
	printf("\r\n*** 读取文本文件: %s ***\r\n", filename);
	FIL	file;
	uint8_t buffer[16];  // 每次读取 16 字节（可根据需求调整）
	char output[20];
	int x=0,y=0;
  UINT bytes_read;
	//以只读方式打开文件
	FRESULT res = f_open(&file, filename, FA_READ);  
	//打开成功
	if(res == FR_OK)
	{
		//读取缓存
//		TCHAR str[100];
		//没有读到文件内容末尾
//		while(!f_eof(&file))
//		{
//			f_gets(str,100, &file);	
//			printf("%s", str);
//		}
    while (1) {
        // 读取数据
        res = f_read(&file, buffer, sizeof(buffer), &bytes_read);
        if (res != FR_OK || bytes_read == 0) {
            break;  // 读取失败或到达文件末尾
        }

        // 以 HEX 格式输出
        for (UINT i = 0; i < bytes_read; i++) {
          printf("%02X ", buffer[i]);  // 每个字节占 2 位 HEX，后面加空格
					sprintf(output,"%02X ", buffer[i]);
					LCD_DisplayText(x,y,output);
					x+=20;
					if(x==800){
						x=0;
						y=y+20;
					}
        }
        printf("\n");  // 每行输出后换行
    }
		printf("\r\n");
	}
	//如果没有该文件
	else if(res == FR_NO_FILE)
		printf("文件不存在\r\n");
	//打开失败
	else
		printf("f_open() 函数执行失败，错误代码: %d\r\n", res);
	//关闭文件
	f_close(&file);
}
void FatFs_ReadGBKFile(TCHAR *filename)
{
	int y=240;
	printf("\r\n*** 读取文本文件: %s ***\r\n", filename);
	FIL	file;
	//以只读方式打开文件
	FRESULT res = f_open(&file, filename, FA_READ);  
	//打开成功
	if(res == FR_OK)
	{
		//读取缓存
		TCHAR str[100];
		//没有读到文件内容末尾
		while(!f_eof(&file))
		{
			f_gets(str,100, &file);	
			printf("%s", str);
			LCD_DisplayText(0,y,str);
			y=y+20;
		}
		printf("\r\n");
	}
	//如果没有该文件
	else if(res == FR_NO_FILE)
		printf("文件不存在\r\n");
	//打开失败
	else
		printf("f_open() 函数执行失败，错误代码: %d\r\n", res);
	//关闭文件
	f_close(&file);
}
*/

void StartTask02(void const * argument)
{
  /* USER CODE BEGIN StartTask02 */
  /* Infinite loop */
  for(;;)
  {
		LED0_Toggle;
    osDelay(1000);
  }
  /* USER CODE END StartTask02 */
}

 void vApplicationTickHook( void )
{
   /* This function will be called by each tick interrupt if
   configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
   added here, but the tick hook is called from an interrupt context, so
   code must not attempt to block, and only the interrupt safe FreeRTOS API
   functions can be used (those that end in FromISR()). */
	lv_tick_inc(1);
}

//void StartTask03(void const * argument)
//{
  /* USER CODE BEGIN StartTask03 */
  /* Infinite loop */
//  for(;;)
//  {
//		LCD_Test_DoubleLayer();
//		for(int i=0;i<4;i++)
//		{
//			switch (i)		// 切换背景色
//			{
//				case 0: LCD_SetBackColor(LCD_RED); 		break;	
//				case 1: LCD_SetBackColor(LCD_GREEN); 	break;				
//				case 2: LCD_SetBackColor(LCD_BLUE); 		break;
//				case 3: LCD_SetBackColor(LCD_WHITE); 		break;			
//				default:	break;			
//			}
//			LCD_Clear();		// 清屏
//			osDelay(2000);
//		}
//		if(i==4){i=0;}
//		LCD_Backlight_OFF;
//		osDelay(1000);
//		LCD_Backlight_ON;
//		LCD_SetColor(LCD_RED); 
//		for(int i=0;i<480;i++){
//			LCD_DrawLine(0,i,800,i);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_GREEN); 
//		for(int i=0;i<480;i++){
//			LCD_DrawLine(0,i,800,i);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_BLUE); 
//		for(int i=0;i<480;i++){
//			LCD_DrawLine(0,i,800,i);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_WHITE); 
//		for(int i=0;i<480;i++){
//			LCD_DrawLine(0,i,800,i);
//			osDelay(10);
//		}
//			LCD_SetColor(LCD_RED); 
//		for(int i=0;i<800;i++){
//			LCD_DrawLine(i, 0,i, 480);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_GREEN); 
//		for(int i=0;i<800;i++){
//			LCD_DrawLine(i, 0,i, 480);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_BLUE); 
//		for(int i=0;i<800;i++){
//			LCD_DrawLine(i, 0,i, 480);
//			osDelay(10);
//		}
//		LCD_SetColor(LCD_WHITE); 
//		for(int i=0;i<800;i++){
//			LCD_DrawLine(i, 0,i, 480);
//			osDelay(10);
//		}
//		LCD_SetBackColor(0XFF33FFFF);
//		ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//		LCD_Clear();
//		ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//		ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
//		printf("清屏需要的时间为%lld ms\n",ExecutionTime_LTDC);
//		osDelay(2000);
//		ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//	  LCD_Color_Fill(0,0,800,480,code_test);
//		LCD_DrawArea(0,0,800,480,code_test_rgb565);
//		LCD_SetColor(LIGHT_MAGENTA); 
//		LTDC_Fill(50,50,300,300,LIGHT_MAGENTA);
//		ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//		ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
//		printf("显示图片需要的时间为%lld ms\n",ExecutionTime_LTDC);
//		osDelay(2000);
//		LCD_SetColor(LCD_GREEN); 
//		LCD_SetTextFont(&CH_Font32);		
//		ExecutionTime_Begin_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//		LCD_DisplayText(0,10,"厦门大学厦门大学厦门大学厦门大学厦门大学厦门大学厦"); 
//		ExecutionTime_End_LTDC 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//		ExecutionTime_LTDC=ExecutionTime_End_LTDC-ExecutionTime_Begin_LTDC;
//		printf("显示满一行32*32汉字需要的时间为%lld ms\n",ExecutionTime_LTDC);
//		osDelay(2000);
//    osDelay(2000);
//  }
//  /* USER CODE END StartTask03 */
//}

void StartTask03(void const * argument)
{
  /* USER CODE BEGIN StartTask03 */
	SCB_CleanInvalidateDCache();
	Mount_FatFs();     //更新CUBEMX记得更新sd_diskio.c 276行   if (!((uint32_t)buff & 0x1f))  需要32位对齐，不然用不了
	SCB_CleanInvalidateDCache();
	mount=1;
	lv_init();	
	lv_port_disp_init();
	lv_port_indev_init();
	lv_100ask_file_explorer_simple_test();

//	lv_demo_widgets();
//	lv_demo_benchmark();
//	lv_demo_music();
//	lv_100ask_2048_simple_test();
//  /* Infinite loop */
  for(;;)
  {
		if(nes_flag==1){
			lv_obj_clean(lv_scr_act());
			lv_task_handler();
			back_flag=0;
			if (0 != InfoNES_Load(file_name_game)) {
					while (1);  // 游戏加载失败
			} else {
					InfoNES_Main();  // 成功，进入主循环
					nes_flag=2;
			}
		}else if(nes_flag==2){
			if ( InfoNES_Menu() == -1 )
      break;  // Quit
      InfoNES_Cycle();
		}else if(nes_flag==0){
			SCB_CleanInvalidateDCache();
			lv_task_handler();
			Touch_Scan();			// 触摸扫描，扫描频率不能低于10ms   
		// 检查是否需要切换到 2048 游戏
			if (switch_flag==1)
			{
					// 清除当前的界面
					lv_obj_clean(lv_scr_act());
					// 初始化 2048 游戏
					lv_100ask_2048_simple_test();
					// 重置标志位
					switch_flag = 0;
			}else if(switch_flag==2){
					// 清除当前的界面
					lv_obj_clean(lv_scr_act());
					// 初始化 文件夹
					lv_100ask_file_explorer_simple_test();
					// 重置标志位
					switch_flag = 0;
			}
			osDelay(10);
		}
	}
}

void StartTask04(void const * argument)
{
  /* USER CODE BEGIN StartTask04 */
  /* Infinite loop */
  for(;;)
  {
		osDelay(1);
	}
  /* USER CODE END StartTask04 */
//	InfoNES_Fin();
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_MDMA_Init();
  MX_FMC_Init();
  MX_USART1_UART_Init();
  MX_QUADSPI_Init();
  MX_LTDC_Init();
  MX_DMA2D_Init();
  MX_SDMMC1_SD_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_FATFS_Init();
  MX_DAC1_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */
//	fsmc_sdram_test();
//	SDRAM_Test();	
	HAL_ADC_Start_IT(&hadc1);
	HAL_ADC_Start_IT(&hadc2);
	LCD_SetBackColor(LCD_WHITE); 
	LCD_Clear();		// 清屏
	LCD_SetLayer(1);	//切换到层1
	LCD_SetBackColor(LCD_BLACK & 0x00FFFFFF);  // 透明度100%，高8位的数字越小透明度越高
	LCD_Clear();										 // 此时前景层完全透明，否则无法看到 layer0 的图像	
	LCD_SetLayer(0);	//切换到层1
	Touch_Init();				// 触摸屏初始化	

//	int mode=0;
//	if(mode==0){
//		SD_Status = BSP_SD_Init();	//SD卡初始化
//		if( SD_Status == MSD_OK )	//检测是否初始化成功
//		{		
//			printf("SD卡初始化成功 \r\n");	
//		}
//		else{
//			printf("检测不到SD卡，ERROR: %d\r\n",SD_Status);	
//		}
////		SD_Test();	// 进行读写测试
//	}

//	FatFs_GetDiskInfo();
//	HAL_Delay(50);
//	FatFs_ScanDir("0:/");
//	if(mode==0){
//		HAL_Delay(50);
////		FatFs_DeleteFile("37120222203394.txt");
//		FatFs_WriteTXTFile("37120222203394.txt",1980,0,0);
//		HAL_Delay(50);
//		FatFs_ReadTXTFile("37120222203394.txt");
//		FatFs_GetFileInfo("37120222203394.txt");
//		HAL_Delay(50);
//		FatFs_DeleteFile("37120222203394.txt");
//		FatFs_ScanDir("0:/");
////		FatFs_Write123File("37120222203394LRH.txt",1980,0,0);
//		FatFs_ScanDir("0:/");
//	}
//	if(mode==1){
//		LCD_SetBackColor(LCD_WHITE);
//		LCD_Clear();		// 清屏
//		LCD_SetTextFont(&CH_Font16);
//		LCD_SetColor(LCD_BLUE);	//设置画笔颜色
////		FatFs_ReadHexFile("37120222203394LRH.txt");
////		FatFs_ReadGBKFile("37120222203394LRH.txt");
//	}
	


	
//	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rx_buff, RXBUFF_SIZE);
//	__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);	

//	W25Qx_QSPI_Init();
//	ltdc_test();

//	Touch_Init();				// 触摸屏初始化		

//  printf("\r\n[SD CARD TEST]\r\n");

//  if (Disk_Mount() < 0)
//  {
//    Error_Handler();
//    printf("SD CARD TEST failed!");
//  }
//  else
//  {
//    printf("SD CARD TEST succeeded!");
//  }

//  HAL_SD_CardInfoTypeDef SDCardInfo;
//  HAL_SD_GetCardInfo(&hsd1, &SDCardInfo); // HAL_SD_CardInfoTypeDef *pCardInfo);
//  printf("Card Type:%d\r\n", SDCardInfo.CardType);
//  printf("Card CardVersion:%d\r\n", SDCardInfo.CardVersion);
//  printf("Card RCA:%d\r\n", SDCardInfo.RelCardAdd);
//  printf("Card Capacity:%d MB\r\n", (uint32_t)(SDCardInfo.LogBlockNbr) >> 11);
//  printf("Card BlockSize:%d\r\n\r\n", SDCardInfo.LogBlockSize);


//	LCD_DisplayText( 42, 20,"电容触摸测试");
//	LCD_DisplayText( 42, 70,"核心板型号：FK743M2-IIT6");
//	LCD_DisplayText( 42, 120,"屏幕分辨率：800*480");		



//	LCD_DisplayString(44, 170,"X1:       Y1:");	
//	LCD_DisplayString(44, 220,"X2:       Y2:");	
//	LCD_DisplayString(44, 270,"X3:       Y3:");	
//	LCD_DisplayString(44, 320,"X4:       Y4:");		
//	LCD_DisplayString(44, 370,"X5:       Y5:");		
//	LCD_FillRect(100,144,290,3);	

//	NES_Main("Mario.nes");
	
  /* USER CODE END 2 */

  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//		ADC_Value_1 = HAL_ADC_GetValue(&hadc1);  
//		ADC_Value_2 = HAL_ADC_GetValue(&hadc2);
//		printf("%d,%d\n",ADC_Value_1,ADC_Value_2);

//		uint32_t idr_value = GPIOF->IDR;  // 读取 GPIOF 的输入数据寄存器
//    printf("GPIOF->IDR = 0x%08lX\n", idr_value);  // 打印十六进制值

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_ADC|RCC_PERIPHCLK_SDMMC;
  PeriphClkInitStruct.PLL2.PLL2M = 5;
  PeriphClkInitStruct.PLL2.PLL2N = 36;
  PeriphClkInitStruct.PLL2.PLL2P = 6;
  PeriphClkInitStruct.PLL2.PLL2Q = 2;
  PeriphClkInitStruct.PLL2.PLL2R = 2;
  PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2VCIRANGE_2;
  PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2VCOMEDIUM;
  PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
  PeriphClkInitStruct.SdmmcClockSelection = RCC_SDMMCCLKSOURCE_PLL2;
  PeriphClkInitStruct.AdcClockSelection = RCC_ADCCLKSOURCE_PLL2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef * huart, uint16_t Size)
{
//		SCB_CleanInvalidateDCache_by_Addr((uint32_t *)rx_buff, RXBUFF_SIZE);
    if(huart->Instance == USART1)
    {
        if (Size <= RXBUFF_SIZE)
        {			
//						ExecutionTime_Begin_UART_2 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
            HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rx_buff, RXBUFF_SIZE); // 接收完毕后重启
//						ExecutionTime_End_UART_2 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//						ExecutionTime_UART_2=ExecutionTime_End_UART_2-ExecutionTime_Begin_UART_2;
//						printf("UART读取%d B需要的时间为%lld ms(数据直接通过DMA传输 没有通过CPU 故时间几乎为0ms) DMA不计算速度\n",Size, ExecutionTime_UART_2);
//						ExecutionTime_UART2=ExecutionTime_UART2+ExecutionTime_UART_2;
						if(mode != 1){
							__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);		   // 手动关闭DMA_IT_HT中断
							memset(rx_buff, 0, RXBUFF_SIZE);							   // 清除接收缓存
							return;
						}
//						HAL_UART_Transmit(&huart1, rx_buff, Size, 0xffff);
//						printf("\n%d,%d,%d\n",c,Size,strcmp((const char*)rx_buff,(const char*)check_buff));
//						HAL_UART_Transmit(&huart1, check_buff, Size, 0xffff);
						
//						for (int k = 0; k < Size; k++)
//						{
//							*(__IO uint8_t*) (SDRAM_BANK_ADDR + k + i) = rx_buff[k];		// 写入数据
//						}
						if(strcmp((const char*)rx_buff,(const char*)check_buff)==0){
							printf("check pass!\n");
							LED0_Toggle;
						}
//						W25Qx_QSPI_Erase_Block(i);
						
//						ExecutionTime_Begin_UART_1 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
						W25Qx_QSPI_Write(rx_buff,c,Size); // 写入数据
//						ExecutionTime_End_UART_1 	= HAL_GetTick();	// 获取 systick 当前时间，单位ms
//						ExecutionTime_UART_1=ExecutionTime_End_UART_1-ExecutionTime_Begin_UART_1;
//						printf("写入%d B需要的时间为%lld ms 速度为%lf MB/s\n",Size, ExecutionTime_UART_1,Size*1000/1024.0/1024.0/ExecutionTime_UART_1);
//						ExecutionTime_UART=ExecutionTime_UART+ExecutionTime_UART_1;
						c=c+Size;
//						printf("已写入%lf MB数据 \n",c/1024.0/1024.0);
						if(c>=W25QxJV_FLASH_SIZE){
							c=0;
//							printf("完全写入8MB使用FLASH的时间 %lld ms 速度为%lf MB/s\n",ExecutionTime_UART,8*1000.0/ExecutionTime_UART);
//							printf("UART传输8MB的时间 %lld ms DMA不计算速度/s\n",ExecutionTime_UART2);
						}
            __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);		   // 手动关闭DMA_IT_HT中断
            memset(rx_buff, 0, RXBUFF_SIZE);							   // 清除接收缓存
        }
        else  // 接收数据长度大于BUFF_SIZE，错误处理
        {
            
        }
//		SCB_CleanInvalidateDCache_by_Addr((uint32_t *)rx_buff, RXBUFF_SIZE);
    }
		
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef * huart)
{
    if(huart->Instance == USART1)
    {
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rx_buff, RXBUFF_SIZE); // 接收发生错误后重启
		__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);		   // 手动关闭DMA_IT_HT中断
		memset(rx_buff, 0, RXBUFF_SIZE);							   // 清除接收缓存
//    SCB_CleanInvalidateDCache_by_Addr((uint32_t *)rx_buff, RXBUFF_SIZE);    
    }
}
/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x24000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  MPU_InitStruct.SubRegionDisable = 0x0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER1;
  MPU_InitStruct.BaseAddress = 0xC0000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_32MB;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER2;
  MPU_InitStruct.BaseAddress = 0x60000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_64KB;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER3;
  MPU_InitStruct.BaseAddress = 0x30000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_128KB;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER4;
  MPU_InitStruct.BaseAddress = 0x30020000;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER5;
  MPU_InitStruct.BaseAddress = 0x30040000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_32KB;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER6;
  MPU_InitStruct.BaseAddress = 0x38000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_64KB;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_HFNMI_PRIVDEF);

}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM7 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
