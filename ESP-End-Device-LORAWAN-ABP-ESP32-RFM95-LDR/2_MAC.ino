//=======================================================================
//  CAMADA MAC — 2_MAC.ino
//
//  Responsabilidades:
//    - Configuração da sessão ABP no LMIC (DEVADDR, NwkSKey, AppSKey)
//    - Callback de eventos LMIC (onEvent)
//    - Gerenciamento do frame counter (FCntUp) com wear leveling no NVS
//
//  Wear Leveling:
//    O FCntUp é salvo em NVS_SLOT_COUNT slots rotativos.
//    A cada salvamento, usa o próximo slot circular.
//    Na leitura, percorre todos os slots e retorna o maior valor.
//    Isso distribui as escritas, multiplicando a vida útil da flash
//    por ~NVS_SLOT_COUNT vezes.
//
//    Layout NVS (namespace "lorawan"):
//      "fcnt_00" … "fcnt_99"  → valores do frame counter (uint32)
//      "fcnt_idx"             → índice do último slot gravado (uint8)
//=======================================================================

// -----------------------------------------------------------------
//  Constantes NVS (definidas em config.h)
// -----------------------------------------------------------------
#include "config.h"

void MAC_send_UL(){

    // BYTES CAMADA MAC
    Pacote_UL[4] = (fcntUp/256);   // Inteiro - Frame Counter Uplink
    Pacote_UL[5] = (fcntUp%256);   // Resto - Frame Counter Uplink
    Pacote_UL[6] = 0;   // 
    Pacote_UL[7] = 0;   // 

}

// -----------------------------------------------------------------
//  LMIC - CALLBACK DE EVENTOS
// -----------------------------------------------------------------
void onEvent(ev_t ev) {
    switch (ev) {
        case EV_TXCOMPLETE:
            Serial.println(F("[LMIC] EV_TXCOMPLETE"));

            // Atualiza fcntUp com o valor atual do LMIC
            fcntUp = LMIC.seqnoUp;
            fcntSinceSave++;

            // Persiste a cada FCNT_SAVE_EVERY uplinks
            // Salva com margem (+FCNT_SAVE_EVERY) para cobrir possível crash
            // antes do próximo ciclo de salvamento
            if (fcntSinceSave >= FCNT_SAVE_EVERY) {
                saveFrameCounter(fcntUp + FCNT_SAVE_EVERY);
                fcntSinceSave = 0;
            }

            if (LMIC.txrxFlags & TXRX_ACK)
                Serial.println(F("  ACK recebido"));
            if (LMIC.dataLen)
                Serial.printf("  Downlink %d byte(s) na porta %d\n",
                              LMIC.dataLen, LMIC.frame[LMIC.dataBeg - 1]);

            // Agenda próximo uplink
            os_setTimedCallback(&Envia_pkt_UL,
                os_getTime() + ms2osticks(TX_INTERVAL_MS), PHY_Envia_UL);
            break;

        case EV_TXSTART:
            Serial.println(F("[LMIC] EV_TXSTART"));
            Serial.print("Freq: ");
            Serial.print(LMIC.freq);
            Serial.print("\n");
            break;

        case EV_RXSTART:
            // Dispara frequentemente — suprimido para manter serial limpo
            break;

        case EV_JOIN_FAILED:
        case EV_REJOIN_FAILED:
            // Não deve ocorrer em ABP — ignorado
            break;

        case EV_RESET:
            Serial.println(F("[LMIC] EV_RESET"));
            break;

        case EV_LINK_DEAD:
            Serial.println(F("[LMIC] EV_LINK_DEAD — verifique FCnt no servidor"));
            break;

        default:
            Serial.printf("[LMIC] Evento: %u\n", (unsigned)ev);
            break;
    }
}

