#ifndef BMS_PARSER_H_
#define BMS_PARSER_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

typedef struct {
    float toplam_voltaj;
    float anlik_akim;
    float soc_yuzdesi;

    float max_hucre_voltaji;
    float min_hucre_voltaji;

    int8_t max_sicaklik;
    int8_t min_sicaklik;

    float hucre_voltajlari[16];
} BYS_Veri_t;

extern BYS_Veri_t ana_batarya;

// --- SNIFFER DEĞİŞKENLERİ ---
extern uint32_t son_id;        // Gelen son paketin ID'si
extern uint8_t  son_ide;       // 0 = Standard (11-bit), 1 = Extended (29-bit)
extern uint8_t  son_dlc;       // Veri uzunluğu (byte sayısı)
extern uint8_t  son_data[8];   // Gelen 8 byte ham veri
extern uint32_t paket_sayaci;  // Kaç paket geldi (sayaç)

void BYS_CAN_Kurulum(CAN_HandleTypeDef *hcan);
void BYS_Veri_Ayrikla(uint32_t can_id, uint8_t *rx_data);

#endif /* BMS_PARSER_H_ */
