/*
 * LoraWrap.h
 *
 *  Created on: Oct 13, 2025
 *      Author: prath
 */

#ifndef LORA_LORAWRAP_H_
#define LORA_LORAWRAP_H_



#include <stdint.h>
#include "SX1278.h"
#include "main.h"


/****************************************************************************/
/* Telemetry Global Variables (extern declarations)                        */
/****************************************************************************/
extern char team_id[20];           // Team identifier (20 bytes)
extern uint16_t packet_count;      // Packet counter (2 bytes)
extern float alt;                  // Altitude in meters (4 bytes)
extern float pressure;             // Pressure in hPa (4 bytes)
extern float temp;                 // Temperature in °C (4 bytes)
extern float voltage;              // Battery voltage in V (4 bytes)
extern uint32_t gnss_time;         // GNSS timestamp (4 bytes)
extern float gnss_lat;             // GNSS latitude (4 bytes)
extern float gnss_long;            // GNSS longitude (4 bytes)
extern float gnss_alt;             // GNSS altitude in meters (4 bytes)
extern int gnss_sats;              // Number of GNSS satellites (4 bytes)
extern double accele;              // Acceleration in m/s² (8 bytes)
extern double gyro_spin_rate;      // Gyroscope spin rate in °/s (8 bytes)
extern short fs_state;             // Flight state (2 bytes)

/****************************************************************************/
/* Return Codes                                                             */
/****************************************************************************/

/**
 * @brief Operation completed successfully.
 * Example: if (LoRa_TransmitTelemetry() == LORA_OK) { ... }
 */
#define LORA_OK         1

/**
 * @brief Operation failed due to invalid parameters.
 * Example: Returned when buffer length is 0 or exceeds 256 bytes
 */
#define LORA_ERROR      0

/**
 * @brief Operation timed out waiting for TX/RX completion.
 * Example: No data received within timeout period
 */
#define LORA_TIMEOUT    0

/****************************************************************************/
/* Configuration Parameters                                                 */
/****************************************************************************/

/**
 * @brief Operating frequency in Hz.
 * Example: 433000000 (433 MHz), 868000000 (868 MHz), 915000000 (915 MHz)
 */
#define LORA_DEFAULT_FREQUENCY  433000000

/**
 * @brief Transmit power level.
 * Example: SX1278_POWER_20DBM (max range), SX1278_POWER_11DBM (low power)
 */
#define LORA_DEFAULT_POWER      SX1278_POWER_20DBM

/**
 * @brief Spreading factor - higher = longer range, lower speed.
 * Example: SX1278_LORA_SF_7 (fast), SX1278_LORA_SF_12 (long range)
 */
#define LORA_DEFAULT_SF         SX1278_LORA_SF_7

/**
 * @brief Bandwidth - higher = faster speed, lower range.
 * Example: SX1278_LORA_BW_125KHZ (balanced), SX1278_LORA_BW_500KHZ (fast)
 */
#define LORA_DEFAULT_BW         SX1278_LORA_BW_125KHZ

/**
 * @brief Coding rate for error correction - higher = more robust.
 * Example: SX1278_LORA_CR_4_5 (fast), SX1278_LORA_CR_4_8 (robust)
 */
#define LORA_DEFAULT_CR         SX1278_LORA_CR_4_5

/**
 * @brief Hardware CRC for packet integrity check.
 * Example: SX1278_LORA_CRC_EN (recommended), SX1278_LORA_CRC_DIS
 */
#define LORA_DEFAULT_CRC        SX1278_LORA_CRC_EN

/**
 * @brief Timeout for TX/RX operations in milliseconds.
 * Example: 3000 (3 seconds), 5000 (5 seconds)
 */
#define LORA_DEFAULT_TIMEOUT    3000

/**
 * @brief Binary packet size for telemetry data.
 * Example: 76 bytes total for all telemetry fields
 */
#define LORA_TELEMETRY_SIZE     76

/****************************************************************************/
/* Function Declarations                                                    */
/****************************************************************************/

/**
 * @brief Initialize LoRa module with hardware configuration.
 *
 * @param hspi Pointer to SPI handle (e.g., &hspi1)
 * @param nss_port NSS (chip select) GPIO port (e.g., GPIOA)
 * @param nss_pin NSS GPIO pin number (e.g., GPIO_PIN_4)
 * @param reset_port Reset GPIO port (e.g., GPIOA)
 * @param reset_pin Reset GPIO pin number (e.g., GPIO_PIN_0)
 * @param dio0_port DIO0 interrupt GPIO port (e.g., GPIOA)
 * @param dio0_pin DIO0 GPIO pin number (e.g., GPIO_PIN_1)
 *
 * @return None
 */
void LoRa_Init(SPI_HandleTypeDef *hspi,
               GPIO_TypeDef *nss_port, uint16_t nss_pin,
               GPIO_TypeDef *reset_port, uint16_t reset_pin,
               GPIO_TypeDef *dio0_port, uint16_t dio0_pin);

/**
 * @brief Transmit telemetry data via LoRa using binary serialization.
 *
 * Packs global telemetry variables into binary format using memcpy and transmits.
 * Total packet size: 76 bytes (fixed size, no parsing errors).
 *
 * @return LORA_OK if transmission successful
 *         LORA_TIMEOUT if transmission timeout
 */
int LoRa_TransmitTelemetry(void);

/**
 * @brief Receive telemetry data via LoRa and unpack binary format.
 *
 * Receives binary packet and unpacks using memcpy into global telemetry variables.
 * Updates all telemetry globals with received data.
 *
 * @return LORA_OK if data received successfully
 *         LORA_TIMEOUT if no data received within timeout
 *         LORA_ERROR if received data size mismatch (not 76 bytes)
 */
int LoRa_ReceiveTelemetry(void);

/**
 * @brief Populate telemetry variables with test data.
 *
 * Sets all telemetry variables to predefined test values for debugging.
 * Useful for testing transmission without sensor data.
 *
 * @return None
 */
void LoRa_LoadTestData(void);

#endif /* LORA_LORAWRAP_H_ */



