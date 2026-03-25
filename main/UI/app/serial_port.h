#ifndef __SERIAL_PORT_H__
#define __SERIAL_PORT_H__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * 上位机串口参数（可按接线修改）：
 * - 默认 UART1
 * - 默认 TX=GPIO43, RX=GPIO44
 * - 默认 115200 8N1
 */
bool serial_port_init(void);
int serial_port_write(const uint8_t *data, size_t len);
int serial_port_read(uint8_t *buf, size_t max_len, uint32_t timeout_ms);

#endif
