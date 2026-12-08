/*
 * spi_driver.h
 *
 *  Created on: Dec 6, 2026
 *      Author: wiktor
 */

#ifndef SPI_DRIVER_H
#define SPI_DRIVER_H

#include <stdint.h>

#define SPI_TIMEOUT_MS 3000u

typedef enum {
	SPI_OK,
	SPI_ERROR_TIMEOUT,
	SPI_ERROR_INVALID_ARGUMENT
} SPI_Status;

void spi_init(void);
SPI_Status spi_transfer(const uint8_t data, uint8_t *received);
SPI_Status spi_bsy_check(void);


#endif /* SPI_DRIVER_H */
