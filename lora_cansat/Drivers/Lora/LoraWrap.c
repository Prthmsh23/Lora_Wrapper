/*
 * LoraWrap.c
 *
 *  Created on: Oct 12, 2025
 *      Author: prath
 */

#include "LoraWrap.h"
#include <string.h>

/****************************************************************************/
/*  Global Variable Definitions                                   */
/****************************************************************************/


/****************************************************************************/
/* Private Variables                                                        */
/****************************************************************************/
static SX1278_hw_t LoRa_hw;
static SX1278_t LoRa_module;
static uint8_t LoRa_BinaryBuffer[LORA_TELEMETRY_SIZE];

/****************************************************************************/
/* Function Implementations                                                 */
/****************************************************************************/

void LoRa_Init(SPI_HandleTypeDef *hspi,
               GPIO_TypeDef *nss_port, uint16_t nss_pin,
               GPIO_TypeDef *reset_port, uint16_t reset_pin,
               GPIO_TypeDef *dio0_port, uint16_t dio0_pin)
{
    // Configure hardware structure
    LoRa_hw.spi = hspi;
    LoRa_hw.nss.port = nss_port;
    LoRa_hw.nss.pin = nss_pin;
    LoRa_hw.reset.port = reset_port;
    LoRa_hw.reset.pin = reset_pin;
    LoRa_hw.dio0.port = dio0_port;
    LoRa_hw.dio0.pin = dio0_pin;

    // Assign hardware to module
    LoRa_module.hw = &LoRa_hw;

    // Initialize with default parameters
    SX1278_init(&LoRa_module,
                LORA_DEFAULT_FREQUENCY,
                LORA_DEFAULT_POWER,
                LORA_DEFAULT_SF,
                LORA_DEFAULT_BW,
                LORA_DEFAULT_CR,
                LORA_DEFAULT_CRC,
                SX1278_MAX_PACKET);
}

void LoRa_LoadTestData(void)
{
	strcpy(team_id, "Test 0");
    packet_count = 1;
    alt = 2.0f;
    pressure = 3.0f;
    temp = 4.0f;
    voltage = 5.0f;
    gnss_time = 5;
    gnss_lat = 6.0f;
    gnss_long = 7.0f;
    gnss_alt = 12.0f;
    gnss_sats = 8;
    accele = 9.0;
    gyro_spin_rate = 10.0;
    fs_state = 11;
}

int LoRa_TransmitTelemetry(void)
{
    int ret;
    uint8_t *ptr = LoRa_BinaryBuffer;

    // Pack telemetry data into binary buffer using memcpy
    memcpy(ptr, team_id, 20);                    ptr += 20;  // 20 bytes
    memcpy(ptr, &packet_count, sizeof(uint16_t)); ptr += 2;   // 2 bytes
    memcpy(ptr, &alt, sizeof(float));            ptr += 4;   // 4 bytes
    memcpy(ptr, &pressure, sizeof(float));       ptr += 4;   // 4 bytes
    memcpy(ptr, &temp, sizeof(float));           ptr += 4;   // 4 bytes
    memcpy(ptr, &voltage, sizeof(float));        ptr += 4;   // 4 bytes
    memcpy(ptr, &gnss_time, sizeof(uint32_t));   ptr += 4;   // 4 bytes
    memcpy(ptr, &gnss_lat, sizeof(float));       ptr += 4;   // 4 bytes
    memcpy(ptr, &gnss_long, sizeof(float));      ptr += 4;   // 4 bytes
    memcpy(ptr, &gnss_alt, sizeof(float));       ptr += 4;   // 4 bytes
    memcpy(ptr, &gnss_sats, sizeof(int));        ptr += 4;   // 4 bytes
    memcpy(ptr, &accele, sizeof(double));        ptr += 8;   // 8 bytes
    memcpy(ptr, &gyro_spin_rate, sizeof(double)); ptr += 8;   // 8 bytes
    memcpy(ptr, &fs_state, sizeof(short));       ptr += 2;   // 2 bytes

    // Enter TX mode
    ret = SX1278_LoRaEntryTx(&LoRa_module, LORA_TELEMETRY_SIZE, LORA_DEFAULT_TIMEOUT);
    if (ret == 0) {
        return LORA_TIMEOUT;
    }

    // Transmit binary packet
    ret = SX1278_LoRaTxPacket(&LoRa_module, LoRa_BinaryBuffer, LORA_TELEMETRY_SIZE, LORA_DEFAULT_TIMEOUT);

    return (ret == 1) ? LORA_OK : LORA_TIMEOUT;
}

int LoRa_ReceiveTelemetry(void)
{
    int ret;
    uint8_t rxLength;

    // Enter RX mode
    ret = SX1278_LoRaEntryRx(&LoRa_module, SX1278_MAX_PACKET, LORA_DEFAULT_TIMEOUT);
    if (ret == 0) {
        return LORA_TIMEOUT;
    }

    // Wait and receive packet
    ret = SX1278_LoRaRxPacket(&LoRa_module);

    if (ret > 0) {
        // Read received binary data
        rxLength = SX1278_read(&LoRa_module, LoRa_BinaryBuffer, SX1278_MAX_PACKET);

        // Verify packet size matches expected telemetry size
        if (rxLength != LORA_TELEMETRY_SIZE) {
            return LORA_ERROR;
        }

        // Unpack binary buffer into telemetry variables using memcpy
        uint8_t *ptr = LoRa_BinaryBuffer;

        memcpy(team_id, ptr, 20);                    ptr += 20;
        memcpy(&packet_count, ptr, sizeof(uint16_t)); ptr += 2;
        memcpy(&alt, ptr, sizeof(float));            ptr += 4;
        memcpy(&pressure, ptr, sizeof(float));       ptr += 4;
        memcpy(&temp, ptr, sizeof(float));           ptr += 4;
        memcpy(&voltage, ptr, sizeof(float));        ptr += 4;
        memcpy(&gnss_time, ptr, sizeof(uint32_t));   ptr += 4;
        memcpy(&gnss_lat, ptr, sizeof(float));       ptr += 4;
        memcpy(&gnss_long, ptr, sizeof(float));      ptr += 4;
        memcpy(&gnss_alt, ptr, sizeof(float));       ptr += 4;
        memcpy(&gnss_sats, ptr, sizeof(int));        ptr += 4;
        memcpy(&accele, ptr, sizeof(double));        ptr += 8;
        memcpy(&gyro_spin_rate, ptr, sizeof(double)); ptr += 8;
        memcpy(&fs_state, ptr, sizeof(short));       ptr += 2;

        return LORA_OK;
    }

    return LORA_TIMEOUT;
}
