#include "handle_packet.h"

#include "tusb.h"

void handle_packet(uint8_t packet[], uint32_t count) {
  uint8_t *command_ptr = &packet[0];
  uint8_t operation_code = *command_ptr;
  switch (operation_code) {
    case OPERATION_BIT:
      tud_cdc_write_char(0x0);
      break;

    case OPERATION_BYTE:
      tud_cdc_write_char(0x1);
      break;

    default:
      tud_cdc_write_char(0xEF);
      tud_cdc_write_char(0xFF);
      tud_cdc_write_char(0xFF);
      tud_cdc_write_char(0xEF);
      break;
  }
  tud_cdc_write_flush();
}