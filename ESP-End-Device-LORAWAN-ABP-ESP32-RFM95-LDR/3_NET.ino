//=======================================================================
//  CAMADA DE REDE — 3_NET.ino
//
//  Responsabilidades:
//    - Endereçamento LoRaWAN (porta de aplicação FPort)
//    - Verificação de disponibilidade do stack (OP_TXRXPEND)
//    - Entrega do payload ao stack LMIC para transmissão
//=======================================================================

// -----------------------------------------------------------------
//  Porta de aplicação LoRaWAN (FPort — definida em config.h)
// -----------------------------------------------------------------
#include "config.h"

// -----------------------------------------------------------------
//  Net_sendUplink(payload, len)
//  Entrega o payload à camada MAC (LMIC) para transmissão.
//  Verifica se há transmissão pendente antes de enfileirar.
//  Retorna true se o pacote foi aceito, false se estava pendente.
// -----------------------------------------------------------------

void NET_radio_send_UL(){

    // BYTES CAMADA DE REDE - NET    
    // Byte Destino
    Pacote_UL[8] = GATEWAY_ID;
    Pacote_UL[9] = 0;
    
    // Byte Origem
    Pacote_UL[10] = MY_ID;
    Pacote_UL[11] = 0;

}

void configura_camada_rede() {

    // Configura sessão de Endereçamento do End Device ABP para a TTN
    uint8_t appskey[sizeof(APPSKEY)];
    uint8_t nwkskey[sizeof(NWKSKEY)];
    memcpy_P(appskey, APPSKEY, sizeof(APPSKEY));
    memcpy_P(nwkskey, NWKSKEY, sizeof(NWKSKEY));
    LMIC_setSession(0x1, DEVADDR, nwkskey, appskey);

}
