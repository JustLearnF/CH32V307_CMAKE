#include <ctype.h>
#include <stdio.h>

#include "debug.h"
#include "handle_packet.h"
#include "tusb.h"

void USBHS_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
static void cdc_task(void);

void USBHS_RCC_Init(void) {
  RCC_USBCLK48MConfig(RCC_USBCLK48MCLKSource_USBPHY);
  RCC_USBHSPLLCLKConfig(RCC_HSBHSPLLCLKSource_HSE);
  RCC_USBHSConfig(RCC_USBPLL_Div2);
  RCC_USBHSPLLCKREFCLKConfig(RCC_USBHSPLLCKREFCLK_4M);
  RCC_USBHSPHYPLLALIVEcmd(ENABLE);
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_USBHS, ENABLE);
}

int main(void) {
  SystemCoreClockUpdate();
  Delay_Init();
  USART_Printf_Init(115200);

  printf("Build Time : %s %s\n", __DATE__, __TIME__);
  printf("Current System CLock Frequency : %d\n", SystemCoreClock);

  USBHS_RCC_Init();
  Delay_Ms(10);

  tusb_rhport_init_t dev_init = {.role = TUSB_ROLE_DEVICE,
                                 .speed = TUSB_SPEED_HIGH};
  tusb_init(BOARD_TUD_RHPORT, &dev_init);

  while (1) {
    tud_task();
    cdc_task();
  }
}

uint8_t buf[CFG_TUD_CDC_RX_BUFSIZE];
static void cdc_task(void) {
  if (tud_cdc_available()) {
    uint32_t count = tud_cdc_read(buf, sizeof(buf));
    handle_packet(buf, count);
  }
}

// Invoked when cdc when line state changed e.g connected/disconnected
// Use to reset to DFU when disconnect with 1200 bps
void tud_cdc_line_state_cb(uint8_t instance, bool dtr, bool rts) {
  (void)rts;

  // DTR = false is counted as disconnected
  if (!dtr) {
    // touch1200 only with first CDC instance (Serial)
    if (instance == 0) {
      cdc_line_coding_t coding;
      tud_cdc_get_line_coding(&coding);
      if (coding.bit_rate == 1200) {
      }
    }
  }
}

void USBHS_IRQHandler(void) { tusb_int_handler(BOARD_TUD_RHPORT, true); }