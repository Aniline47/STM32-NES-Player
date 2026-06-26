#include "InfoNES_System.h"
#include "InfoNES.h"
#include "InfoNES_pAPU.h"
#include "nes_port.h"
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "lcd_rgb.h"
#include "adc.h"
#include "gpio.h"
// Palette data  调色板数据
WORD NesPalette[ 64 ] =
{
//  0x39ce, 0x1071, 0x0015, 0x2013, 0x440e, 0x5402, 0x5000, 0x3c20,
//  0x20a0, 0x0100, 0x0140, 0x00e2, 0x0ceb, 0x0000, 0x0000, 0x0000,
//  0x5ef7, 0x01dd, 0x10fd, 0x401e, 0x5c17, 0x700b, 0x6ca0, 0x6521,
//  0x45c0, 0x0240, 0x02a0, 0x0247, 0x0211, 0x0000, 0x0000, 0x0000,
//  0x7fff, 0x1eff, 0x2e5f, 0x223f, 0x79ff, 0x7dd6, 0x7dcc, 0x7e67,
//  0x7ae7, 0x4342, 0x2769, 0x2ff3, 0x03bb, 0x0000, 0x0000, 0x0000,
//  0x7fff, 0x579f, 0x635f, 0x6b3f, 0x7f1f, 0x7f1b, 0x7ef6, 0x7f75,
//  0x7f94, 0x73f4, 0x57d7, 0x5bf9, 0x4ffe, 0x0000, 0x0000, 0x0000
	
//0x738E, 0x20D1, 0x0015, 0x4013, 0x880E, 0xA802, 0xA000, 0x7840,
//0x4140, 0x0200, 0x0280, 0x01C2, 0x19CB, 0x0000, 0x0000, 0x0000,
//0xBDD7, 0x039D, 0x21DD, 0x801E, 0xB817, 0xE00B, 0xD940, 0xCA41,
//0x8B80, 0x0480, 0x0540, 0x0487, 0x0411, 0x0000, 0x0000, 0x0000,
//0xFFDF, 0x3DFF, 0x5C9F, 0x445F, 0x3DFF, 0xFB96, 0xFB8C, 0xFC77,
//0xF5C7, 0x8682, 0x4EC9, 0x5FD3, 0x075B, 0x0000, 0x0000, 0x0000,
//0xFFDF, 0xAF1F, 0xC69F, 0xD65F, 0xFE1F, 0xFE1B, 0xFD66, 0xFED5,
//0xFF14, 0xE7D4, 0xAF97, 0xB7D9, 0x9FDE, 0x0000, 0x0000, 0x0000,
	
0x73AE,0x20D1,0x0015,0x4013,0x880E,0xA802,0xA000,0x7840,
0x4160,0x0220,0x0280,0x01E2,0x19EB,0x0000,0x0000,0x0000,
0xBDF7,0x039D,0x21DD,0x801E,0xB817,0xE00B,0xD940,0xCA61,
0x8B80,0x04A0,0x0540,0x0487,0x0411,0x0000,0x0000,0x0000,
0xF79E,0x3DFF,0x5CBF,0xA45F,0xF3DF,0xFBB6,0xFBAC,0xFCC7,
0xF5E7,0x8682,0x4EE9,0x5FD3,0x075B,0x0000,0x0000,0x0000,
0xF79E,0xAF3F,0xC6BF,0xD65F,0xFE3F,0xFE3B,0xFDF6,0xFED5,
0xFF34,0xE7F4,0xAF97,0xB7F9,0x9FFE,0x0000,0x0000,0x0000
};

const uint16_t Sine12bit[100]={	0x0800,0x0881,0x0901,0x0980,0x09FD,0x0A79,0x0AF2,0x0B68,0x0BDA,0x0C49,
0x0CB3,0x0D19,0x0D79,0x0DD4,0x0E29,0x0E78,0x0EC0,0x0F02,0x0F3C,0x0F6F,	0x0F9B,0x0FBF,0x0FDB,0x0FEF,0x0FFB,0x0FFF,0x0FFB,0x0FEF,0x0FDB,0x0FBF,
0x0F9B,0x0F6F,0x0F3C,0x0F02,0x0EC0,0x0E78,0x0E29,0x0DD4,0x0D79,0x0D19,
0x0CB3,0x0C49,0x0BDA,0x0B68,0x0AF2,0x0A79,0x09FD,0x0980,0x0901,0x0881,
0x0800,0x077F,0x06FF,0x0680,0x0603,0x0587,0x050E,0x0498,0x0426,0x03B7,	0x034D,0x02E7,0x0287,0x022C,0x01D7,0x0188,0x0140,0x00FE,0x00C4,0x0091,
0x0065,0x0041,0x0025,0x0011,0x0005,0x0001,0x0005,0x0011,0x0025,0x0041,
0x0065,0x0091,0x00C4,0x00FE,0x0140,0x0188,0x01D7,0x022C,0x0287,0x02E7,
0x034D,0x03B7,0x0426,0x0498,0x050E,0x0587,0x0603,0x0680,0x06FF,0x077F,
};

extern uint16_t ADC_Value_1;
extern uint16_t ADC_Value_2;
extern uint8_t switch_flag;
extern uint8_t nes_flag;
extern uint8_t back_flag;
extern char file_full_path[128];
uint8_t dac_flag=1;
extern TIM_HandleTypeDef htim6;
extern DAC_HandleTypeDef hdac1;
__attribute__((section (".RAM_SDRAM"))) uint16_t wave[rec_freq];
__attribute__((section (".RAM_SDRAM"))) BYTE ROM[0x140000];
__attribute__((section (".RAM_SDRAM"))) BYTE VROM[0x140000];
/*===================================================================*/
/*                                                                   */
/*                  InfoNES_Menu() : Menu screen                     */
/*                                                                   */
/*===================================================================*/
//返回到Menu
int InfoNES_Menu()
{
/*
 *  Menu screen
 *
 *  Return values
 *     0 : Normally
 *    -1 : Exit InfoNES
 */
  if ( PAD_PUSH( PAD_System, PAD_SYS_QUIT) )
    return -1;	 	

	// Nothing to do here
  return 0;
}


/*===================================================================*/
/*                                                                   */
/*               InfoNES_ReadRom() : Read ROM image file             */
/*                                                                   */
/*===================================================================*/
//这个函数的功能是解析并加载一个NES文件到内存
//int InfoNES_ReadRom( const char *pszFileName )
//{
/////* 
//// *  Read ROM image file
//// *
//// *  Parameters
//// *    const char *pszFileName          (Read)
//// *
//// *  Return values
//// *     0 : Normally
//// *    -1 : Error
//// */
//	
//	ReadFile(&NesHeader, sizeof NesHeader, 1,(const unsigned char *)pszFileName);
//	
//	  if ( memcmp( NesHeader.byID, "NES\x1a", 4 ) != 0 )
//  {
//    /* 不是正确的NES文件 */
//    return -1;
//  }
// /* 清空 SRAM */
//  memset( SRAM, 0, SRAM_SIZE );//8KB
//	
//	  /* If trainer presents Read Triner at 0x7000-0x71ff */
//  if ( NesHeader.byInfo1 & 4 )
//  {
//		ReadFile(&SRAM[ 0x1000 ], 512, 1, (const unsigned char *)pszFileName);
//  }
//	
//	ROM=	Mem_malloc(EXSRAM,0x4000*NesHeader.byRomSize);

//	ReadFile(ROM, 0x4000, NesHeader.byRomSize, (const unsigned char *)pszFileName);
//	
//	if ( NesHeader.byVRomSize > 0 )
//  {

//	VROM=	Mem_malloc(EXSRAM,0x2000*NesHeader.byVRomSize);

//	ReadFile(VROM, 0x2000, NesHeader.byVRomSize, (const unsigned char *)pszFileName);
//  }
//	 /* Successful */
// return 0;
//}


//int InfoNES_ReadRom(const char *pszFileName)
//{
//    // Read ROM image file
//    // Parameters:
//    // const char *pszFileName          (Read)
//    //
//    // Return values:
//    // 0 : Normally
//    // -1 : Error

//    // 注意：这里假设 ReadFile 是一个自定义函数，能够从 pszFileName 文件中读取数据到指定地址。
//    // 如果 ReadFile 需要 FILE* 类型的参数，请先 fopen 打开文件。
//    ReadFile(&NesHeader, sizeof(NesHeader), 1, (const unsigned char *)pszFileName);

//    if (memcmp(NesHeader.byID, "NES\x1a", 4) != 0)
//    {
//        /* Not a valid NES file */
//        return -1;
//    }
//    /* Clear SRAM */
//    memset(SRAM, 0, SRAM_SIZE); // 8KB

//    /* If trainer presents read Trainer at 0x7000-0x71ff */
//    if (NesHeader.byInfo1 & 4)
//    {
//        ReadFile(&SRAM[0x1000], 512, 1, (const unsigned char *)pszFileName);
//    }

//    // 使用 malloc 替代 Mem_malloc 分配内存
//    ROM = (unsigned char *)malloc(0x4000 * NesHeader.byRomSize);
//    if (!ROM)
//    {
//        // 内存分配失败处理
//        return -1;
//    }

//    ReadFile(ROM, 0x4000, NesHeader.byRomSize, (const unsigned char *)pszFileName);

//    if (NesHeader.byVRomSize > 0)
//    {
//        // 同样用 malloc 替代 Mem_malloc
//        VROM = (unsigned char *)malloc(0x2000 * NesHeader.byVRomSize);
//        if (!VROM)
//        {
//            // 内存分配失败处理
//            free(ROM); // 释放之前分配的内存
//            return -1;
//        }

//        ReadFile(VROM, 0x2000, NesHeader.byVRomSize, (const unsigned char *)pszFileName);
//    }
//    /* Successful */
//    return 0;
//}
// InfoNES_ReadRom 使用 FATFS 实现
int InfoNES_ReadRom(const char *pszFileName)
{
    FIL fil;             // FATFS 文件对象
    FRESULT fr;          // FATFS 返回结果

		DIR dir;
		FILINFO fno;

		char path[127 + 1];  // 路径缓冲区
    strncpy(path, file_full_path, sizeof(path));
    path[sizeof(path) - 1] = '\0';  // 确保字符串以 null 结尾

    char *token;
    char current_dir[127 + 1] = "/";
    char next_path_part[127 + 1];

    token = strtok(path, "/");
while (token != NULL) {
    printf("[DEBUG] Processing path token: %s\n", token);

    // 构造下一个要检查的路径部分
    if (current_dir[0] == '\0') {  // 如果是根目录
        snprintf(next_path_part, sizeof(next_path_part), "/%s", token);
    } else {
        snprintf(next_path_part, sizeof(next_path_part), "%s/%s", current_dir, token);
    }
    printf("[DEBUG] Constructed path part: %s\n", next_path_part);

    // 尝试打开当前目录或文件
    fr = f_opendir(&dir, current_dir);
    if (fr != FR_OK) {
        printf("[ERROR] Failed to open directory: %s (%d)\n", current_dir, fr);
        return -1;
    }
    printf("[DEBUG] Successfully opened directory: %s\n", current_dir);

    // 查找当前目录下的项
    int found = 0;
    while (f_readdir(&dir, &fno) == FR_OK && fno.fname[0]) {
        printf("         [ENTRY] Found: %s (type: %s)\n",
               fno.fname,
               (fno.fattrib & AM_DIR) ? "DIR" : "FILE");
        if (!strcmp(fno.fname, token)) {
            found = 1;
            printf("[DEBUG] Matched token: %s in current directory.\n", token);
            break;
        }
    }
    f_closedir(&dir);

    if (!found) {
        printf("[ERROR] Path part not found: %s\n", token);
        return -1;
    }

    // 如果是最后一个部分，则尝试打开文件
    char *next_token = strtok(NULL, "/");
    if (next_token == NULL) {
        printf("[DEBUG] This is the last token. Attempting to open file...\n");
        fr = f_open(&fil, next_path_part, FA_READ);
        if (fr == FR_OK) {
            printf("[SUCCESS] File opened successfully: %s\n", next_path_part);
						break;
        } else {
            printf("[ERROR] Failed to open file: %s (%d)\n", next_path_part, fr);
            return -1;
        }
    }

    // 更新当前目录为包含下一部分的路径
    snprintf(current_dir, sizeof(current_dir), "%s", next_path_part);
    printf("[DEBUG] Moving into directory: %s\n", current_dir);

    token = next_token;
}
	
	
//    // 打开文件
//    fr = f_open(&fil, pszFileName, FA_READ);
//    if (fr != FR_OK) {
//        return -1;
//    }

    // 读取 ROM 头部
    if (ReadFile_FATFS(&NesHeader, sizeof(NesHeader), 1, &fil) != 0) {
        f_close(&fil);
        return -1;
    }

    // 检查是否是有效的 NES 文件
    if (memcmp(NesHeader.byID, "NES\x1a", 4) != 0) {
        f_close(&fil);
        return -1;
    }

    // 清空 SRAM
    memset(SRAM, 0, SRAM_SIZE); // 8KB

    // 如果存在 Trainer 数据，则读取
    if (NesHeader.byInfo1 & 4) {
        if (ReadFile_FATFS(&SRAM[0x1000], 512, 1, &fil) != 0) {
            f_close(&fil);
            return -1;
        }
    }

    // 分配 ROM 内存空间（每块 16KB = 0x4000 字节）
//    ROM = (unsigned char *)malloc(0x4000 * NesHeader.byRomSize);
//    if (!ROM) {
//        f_close(&fil);
//        return -1;
//    }

    // 读取 ROM 数据
    if (ReadFile_FATFS(ROM, 0x4000, NesHeader.byRomSize, &fil) != 0) {
        free(ROM);
//        ROM = NULL;
        f_close(&fil);
        return -1;
    }

    // 如果有 VROM 数据，分配内存并读取
    if (NesHeader.byVRomSize > 0)
    {
//        VROM = (unsigned char *)malloc(0x2000 * NesHeader.byVRomSize);
//        if (!VROM) {
//            free(ROM);
//            ROM = NULL;
//            f_close(&fil);
//            return -1;
//        }

        if (ReadFile_FATFS(VROM, 0x2000, NesHeader.byVRomSize, &fil) != 0) {
            free(VROM);
//            VROM = NULL;
            free(ROM);
//            ROM = NULL;
            f_close(&fil);
            return -1;
        }
    }

    // 关闭文件
    f_close(&fil);

    return 0; // 成功
}
/*===================================================================*/
/*                                                                   */
/*           InfoNES_ReleaseRom() : Release a memory for ROM           */
/*                                                                   */
/*===================================================================*/
//这个函数的功能是 退出游戏后 释放游戏占用的内存
void InfoNES_ReleaseRom()
{
/*
 *  Release a memory for ROM
 *
 */

//  if ( ROM )
//  {
//    free(ROM);
//    ROM = NULL;
//  }

//  if ( VROM )
//  {
//		free(VROM);
//    
//    VROM = NULL;
//  }
	

}

/*===================================================================*/
/*                                                                   */
/*      InfoNES_LoadFrame() :                                        */
/*           Transfer the contents of work frame on the screen       */
/*                                                                   */
/*===================================================================*/
//这个函数的功能是绘制一帧画面到显示设备 （比如液晶）
void InfoNES_LoadFrame()
{
/*
 *  Transfer the contents of work frame on the screen
 *
 */
//WorkFrame 一帧画面缓冲，  分辨率是240*256 ,大小是240*256*2=122880 Byte,每条扫描线是256像素,共240条
//	LCD_DrawAreaLGVL(1,1,240,256,WorkFrame);
	//扫描方式是从下到上，从左到右 
}


/*===================================================================*/
/*                                                                   */
/*             InfoNES_PadState() : Get a joypad state               */
/*                                                                   */
/*===================================================================*/
//这个函数的功能是获取游戏手柄输入控制
void InfoNES_PadState( DWORD *pdwPad1, DWORD *pdwPad2, DWORD *pdwSystem )
{
/*
 *  Get a joypad state
 *
 *  Parameters
 *    DWORD *pdwPad1                   (Write)
 *      Joypad 1 State
 *
 *    DWORD *pdwPad2                   (Write)
 *      Joypad 2 State
 *
 *    DWORD *pdwSystem                 (Write)
 *      Input for InfoNES
 *
 */
	
		
		ADC_Value_1 = HAL_ADC_GetValue(&hadc1);  
		ADC_Value_2 = HAL_ADC_GetValue(&hadc2);
//		printf("%d,%d\n",ADC_Value_1,ADC_Value_2);
			*pdwPad1 =0;
		if(ADC_Value_1>48000){
			*pdwPad1 |= (1<<4);
		}else if(ADC_Value_1<10000){
			*pdwPad1 |= (1<<5);
		}
		if(ADC_Value_2>50000){
			*pdwPad1 |= (1<<7);  
		}else if(ADC_Value_2<10000){
			*pdwPad1 |= (1<<6);
		}
		if(HAL_GPIO_ReadPin(KEY_UP_GPIO_Port,KEY_UP_Pin)==0){
			if(back_flag==0){
				*pdwPad1 |= (1<<3);
			}else{
			}
			back_flag++;
		}
		if(HAL_GPIO_ReadPin(KEY_RIGHT_GPIO_Port,KEY_RIGHT_Pin)==0){
			*pdwPad1 |= (1<<1);
		}
		if(HAL_GPIO_ReadPin(KEY_LEFT_GPIO_Port,KEY_LEFT_Pin)==0){
			*pdwPad1 |= (1<<0);
		}
		if(HAL_GPIO_ReadPin(KEY_DOWN_GPIO_Port,KEY_DOWN_Pin)==0){
			*pdwPad1 |= (1<<2);
		}
		if(HAL_GPIO_ReadPin(KEY_ENTER_GPIO_Port,KEY_ENTER_Pin)==0){
			nes_flag=0;
			switch_flag=2;
		}
		
		
//手柄控制定义,由一个DWORD类型数据表示,手柄1和手柄2定义相同  
//   case Key_Right:
//    pdwPad1 |= (1<<7);  第七位表示 右
//    break;
//  case Key_Left:
//    pdwPad1 |= (1<<6); 第六位表示左
//    break;
//  case Key_Down:
//    pdwPad1 |= (1<<5);第五位表示下
//    break;
//  case Key_Up:
//    pdwPad1 |= (1<<4);第四位表示上
//    break;
//  case Key_S:
//    pdwPad1 |= (1<<3);第三位表示 Start
//    break;
//  case Key_A:
//    pdwPad1 |= (1<<2); A键
//    break;
//  case Key_Z: 
//    pdwPad1 |= (1<<1); Z键
//    break;
//  case Key_X:
//    pdwPad1 |= (1<<0); X键
	
	pdwPad2=0;

}
/*===================================================================*/
/*                                                                   */
/*             InfoNES_MemoryCopy() : memcpy                         */
/*                                                                   */
/*===================================================================*/
//里面封装了内存拷贝函数 ，这个函数由模拟器内部调用
void *InfoNES_MemoryCopy( void *dest, const void *src, int count )
{
/*
 *  memcpy
 *
 *  Parameters
 *    void *dest                       (Write)
 *      Points to the starting address of the copied block?s destination
 *
 *    const void *src                  (Read)
 *      Points to the starting address of the block of memory to copy
 *
 *    int count                        (Read)
 *      Specifies the size, in bytes, of the block of memory to copy
 *
 *  Return values
 *    Pointer of destination
 */

  memcpy( dest, src, count );
  return dest;
}

/*===================================================================*/
/*                                                                   */
/*             InfoNES_MemorySet() : Get a joypad state              */
/*                                                                   */
/*===================================================================*/
//内存块设定函数 把一个制定内存区域设置成形参c代表的数值，这个函数由模拟器内部调用
void *InfoNES_MemorySet( void *dest, int c, int count )
{
/*
 *  memset
 *
 *  Parameters
 *    void *dest                       (Write)
 *      Points to the starting address of the block of memory to fill
 *
 *    int c                            (Read)
 *      Specifies the byte value with which to fill the memory block
 *
 *    int count                        (Read)
 *      Specifies the size, in bytes, of the block of memory to fill
 *
 *  Return values
 *    Pointer of destination
 */


  memset( dest, c, count);  
  return dest;
}

/*===================================================================*/
/*                                                                   */
/*                DebugPrint() : Print debug message                 */
/*                                                                   */
/*===================================================================*/
//调试输出，可不用理睬
void InfoNES_DebugPrint( char *pszMsg )
{
 // _RPT0( _CRT_WARN, pszMsg );
}

/*===================================================================*/
/*                                                                   */
/*        InfoNES_SoundInit() : Sound Emulation Initialize           */
/*                                                                   */
/*===================================================================*/
//初始化音频播放硬件,也可以在主函数执行硬件的初始化,这个函数不是必要的
void InfoNES_SoundInit( void ) {}

/*===================================================================*/
/*                                                                   */
/*        InfoNES_SoundOpen() : Sound Open                           */
/*                                                                   */
/*===================================================================*/
	//打开声音函数
int InfoNES_SoundOpen( int samples_per_sync, int sample_rate ) 
{
//静音是否开启,0表示关闭静音,1表示开启静音
	/* APU Mute ( 0:OFF, 1:ON ) */
	if(1==APU_Mute) APU_Mute=0;

	return 1;
 // return(TRUE);
}


/*===================================================================*/
/*                                                                   */
/*        InfoNES_SoundClose() : Sound Close                         */
/*                                                                   */
/*===================================================================*/
void InfoNES_SoundClose( void ) 
{
	//静音是否开启,0表示关闭静音,1表示开启静音
	/* APU Mute ( 0:OFF, 1:ON ) */
	if(0==APU_Mute) APU_Mute=1;
}


/*===================================================================*/
/*                                                                   */
/*            InfoNES_SoundOutput4() : Sound Output 4 Waves          */           
/*                                                                   */
/*===================================================================*/
void InfoNES_SoundOutput(int samples, BYTE *wave1, BYTE *wave2, BYTE *wave3, BYTE *wave4, BYTE *wave5)
{

   int i ;
  for (  i = 0; i < rec_freq; i++)
  {
		wave[i]=0;
	  wave[i] = ( wave1[i] + wave2[i]  + wave4[i] + (wave3[i] >> 2) + wave5[i])*16;
//		printf("%d,%hu\n",i,wave[i]);
  }
	
	if(dac_flag){
		HAL_TIM_Base_Start(&htim6);//开启定时器6
		HAL_DAC_Start_DMA(&hdac1,DAC_CHANNEL_1,(uint32_t*)wave,rec_freq/2,DAC_ALIGN_12B_R);//开启输出
		HAL_DAC_Start_DMA(&hdac1,DAC_CHANNEL_2,(uint32_t*)wave,rec_freq/2,DAC_ALIGN_12B_R);//开启输出
		dac_flag=0;
	}
//wave[] 是合成后的WAVE波形数据,可以直接送到DAC播放游戏音乐
}



/*===================================================================*/
/*                                                                   */
/*            InfoNES_Wait() : Wait Emulation if required            */
/*                                                                   */
/*===================================================================*/
//无视这个函数就好,它的原本功能是如果有请求,等待模拟器，
void InfoNES_Wait()
{

}


/*===================================================================*/
/*                                                                   */
/*            InfoNES_MessageBox() : Print System Message            */
/*                                                                   */
/*===================================================================*/
//信息提示 无视它就好 电脑程序为了弹出对话框信息才会用到
void InfoNES_MessageBox( char *pszMsg ,...)
{
 // MessageBox( hWndMain, pszMsg, APP_NAME, MB_OK | MB_ICONSTOP );
}




