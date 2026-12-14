#include "BMS_Parser.h"
#include <stdio.h>
#include <string.h>

BYS_Veri_t ana_batarya;

uint32_t son_id = 0;
uint8_t  son_ide = 0;
uint8_t  son_dlc = 0;
uint8_t  son_data[8] = {0};
uint32_t paket_sayaci = 0;

extern UART_HandleTypeDef huart1;

void BYS_CAN_Kurulum(CAN_HandleTypeDef *hcan) {
    CAN_FilterTypeDef sFilterConfig;
    sFilterConfig.FilterBank = 0;
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = 0x0000;
    sFilterConfig.FilterIdLow = 0x0000;
    sFilterConfig.FilterMaskIdHigh = 0x0000;
    sFilterConfig.FilterMaskIdLow = 0x0000;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
    sFilterConfig.FilterActivation = ENABLE;
    sFilterConfig.SlaveStartFilterBank = 14;

    if (HAL_CAN_ConfigFilter(hcan, &sFilterConfig) != HAL_OK) { Error_Handler(); }
    if (HAL_CAN_Start(hcan) != HAL_OK) { Error_Handler(); }
    if (HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK) { Error_Handler(); }
}

void BYS_Veri_Ayrikla(uint32_t can_id, uint8_t *rx_data) {
    // Şimdilik boş
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t RxData[8];
    char buf[100];

    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK) {

        son_ide = (RxHeader.IDE == CAN_ID_EXT) ? 1 : 0;
        son_id  = (RxHeader.IDE == CAN_ID_EXT) ? RxHeader.ExtId : RxHeader.StdId;
        son_dlc = RxHeader.DLC;

        for (int i = 0; i < 8; i++) {
            son_data[i] = RxData[i];
        }

        paket_sayaci++;

        // UART'a gönder
        int len = snprintf(buf, sizeof(buf),
            "IDE:%d ID:0x%08lX D:%02X %02X %02X %02X %02X %02X %02X %02X\r\n",
            son_ide, son_id,
            RxData[0], RxData[1], RxData[2], RxData[3],
            RxData[4], RxData[5], RxData[6], RxData[7]);

        HAL_UART_Transmit(&huart1, (uint8_t*)buf, len, 100);
    }
}
