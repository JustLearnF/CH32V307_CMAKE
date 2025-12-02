#include "MAIN.h"

#include <stdio.h>
/*看门狗变量*/
#if (DEF_WWDG_FUN_EN == 0x01)
UINT8 WWDG_Tr, WWDG_Wr;
#endif

int main() {
  RCC_ClocksTypeDef RCC_Clocks;
  /*初始化系统时钟以及初始化调试接口*/
  Delay_Init();
  USART_Printf_Init(115200);
  RCC_Configuration();  /* 系统时钟配置 */
  NVIC_Configuration(); /* 系统中断配置 */
  RCC_GetClocksFreq(&RCC_Clocks);
  SystemCoreClockUpdate();

  /*打印系统信息*/
  printf("System build Date: %s %s\nAuthor: %s\n", __DATE__, __TIME__,
         "Hunter");
  printf("System Character Set: %s\n", "UTF-8");
  printf("System Description: %s\n",
         "This Application is to debug target machine via jtag using USB;");
  printf("Pin function defined below:\n%s\n",
         "TMS(PB12)\nTCK(PB13)\nTDO(PB14)\nTDI(PB15)\nTRST(PC6)");
  printf("Current System Clock frequency:%d\n\n\n", SystemCoreClock);
  printf("USB Mode: %s\n", "HS");
  printf("JTAG Function Description:\n%s\n",
         "    JTAG模式:\n      0:协议模式\n      1:bit-bang模式\n    "
         "JTAG速度:\n      0-4,4速度最快");

  /*初始化定时器*/
  TIM2_Init();

  /* JTAG初始化 */
  JTAG_Init();
  JTAG_SPI_Init(SPI_BaudRatePrescaler_4);
  printf("JTAG Mode:%x\n", JTAG_Mode);
  printf("JTAG Speed:%x\n", JTAG_Speed);

  /* SPI接口初始化 */
  SPIx_Cfg_DefInit();
  SPIx_Tx_DMA_Init(DMA1_Channel5, (u32)&SPI2->DATAR, (u32)&SPI_TxDMA_Buf[0],
                   0x00);
  SPIx_Rx_DMA_Init(DMA1_Channel4, (u32)&SPI2->DATAR, (u32)&SPI_Com_Buf[0],
                   0x00);

  /*****************************USB从机相关初始化******************************/
  USBHS_Device_Init(ENABLE);
  NVIC_EnableIRQ(USBHS_IRQn);

/*初始化看门狗*/
#if (DEF_WWDG_FUN_EN == 0x01)
  /* WWDG看门狗初始化 */
  WWDG_Config(0x7F, 0x5F, WWDG_Prescaler_8);
  WWDG_Wr = WWDG->CFGR & 0x7F;
#endif

  while (1) {
    /*************************************************************/
    /* USB转JTAG处理 */
    if (JTAG_Mode == 0) {
      COMM_CMDPack_Deal();
    } else {
      JTAG_Mode1_Deal();
    }

/*************************************************************/
/* 看门狗喂狗 */
#if (DEF_WWDG_FUN_EN == 0x01)
    WWDG_Tr = WWDG->CTLR & 0x7F;
    if (WWDG_Tr < WWDG_Wr) {
      WWDG->CTLR = WWDG_CNT;
    }
#endif
  }
  return 0;
}