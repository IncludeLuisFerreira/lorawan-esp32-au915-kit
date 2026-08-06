# LoRaWAN ESP32 AU915 Kit

![C++](https://img.shields.io/badge/Linguagem-C%2B%2B%20%7C%20Arduino-blue.svg)
![ESP32](https://img.shields.io/badge/Placa-ESP32%20DevKit%20v1-e7352c.svg)
![LoRaWAN](https://img.shields.io/badge/LoRaWAN-AU915%20%7C%20916.8%20MHz-1fa832.svg)
![Modo](https://img.shields.io/badge/Ativa%C3%A7%C3%A3o-ABP%20%2F%20OTAA-6f42c1.svg)
![Licença](https://img.shields.io/badge/Licen%C3%A7a-MIT-yellow.svg)

---

## Sobre o Projeto

**`lorawan-esp32-au915-kit`** é um kit *open-source* de experimentação e prototipagem LoRaWAN na banda **AU915**, pronto para ser usado como *sandbox* em aulas, projetos de inovação e pesquisa. O kit entrega uma infraestrutura LoRaWAN completa e funcional com três componentes integrados:

| Componente | Papel |
|---|---|
| **End Device** (`ESP-End-Device-...`) | Nó sensor ESP32 + RFM95 (SX1276) que coleta dados de luminosidade (LDR), bateria, botão e GPS e transmite em **916,8 MHz (Canal 8 / AU915)** como dispositivo **Classe A** em modo **ABP**. |
| **Gateway Monocanal** (`ESP_sc_gway_pk`) | Gateway ESP32 + RFM95 com detecção **CAD** multi-SF, atualização **OTA**, painel web e comunicação com o servidor via protocolo **Semtech UDP**. |
| **Network Server** (`chirpstack-docker`) | **ChirpStack v4** dockerizado (PostgreSQL, Redis, Mosquitto MQTT, Gateway Bridge e REST API), pré-configurado para a região `au915_0`. |

> Público-alvo: estudantes, pesquisadores e desenvolvedores IoT que buscam uma base pronta para prototipar soluções LoRaWAN no Brasil e na América Latina.

## Recursos Principais

- **Firmware ESP32 modular** — arquitetura em 5 camadas (PHY, MAC, NET, TRANSP, APP) baseada na metodologia TpM, com stack **MCCI LoRaWAN LMIC** na banda **AU915 (916,8 MHz – Canal 8)** e suporte a **ABP** e **OTAA**.
- **Persistência inteligente de Frame Counter na NVS** — técnica de *wear leveling* com 100 slots rotativos que distribui as escritas na flash, multiplicando a vida útil em ~100x (≈10 milhões de uplinks, contra ≈100 mil sem a técnica).
- **Leitura de sensores** — LDR (ADC 12-bits), estado de bateria, botão e LEDs de indicação TX/status/RX, com payload MoT (Management Over Tunneling) de 36 bytes.
- **Integração com Gateway Single-Channel** — comunicação com o Network Server via protocolo **Semtech UDP** (porta 1700), com CAD multi-SF e modo *strict* monocanal.
- **Comissionamento guiado** — servidor ChirpStack v4 pronto em Docker Compose, configurado para a região `au915_0`.

## Esquema de Ligação (Hardware & Pinout)

O mesmo *wiring* RFM95 ⇔ ESP32 é utilizado no End Device e no Gateway (diretiva `_PIN_OUT == 4`).

### Módulo RFM95 (SX1276) ⇔ ESP32 DevKit v1

| Pino RFM95 | GPIO ESP32 | Função |
|---|---|---|
| `SCK` | GPIO 5 | Serial Clock (SPI) |
| `MISO` | GPIO 19 | Master In / Slave Out |
| `MOSI` | GPIO 27 | Master Out / Slave In |
| `NSS` | GPIO 18 | Chip Select (CS) |
| `RST` | GPIO 14 | Reset do rádio |
| `DIO0` | GPIO 26 | Interrupção TX/RX done |
| `DIO1` | GPIO 35 | Interrupção CAD detect |
| `DIO2` | GPIO 34 | Reserva |
| `3.3V` | 3.3V | Alimentação (nunca 5V) |
| `GND` | GND | Terra |

### Periféricos do End Device

| Componente | Pino ESP32 | Função |
|---|---|---|
| Sensor LDR | GPIO 36 (`ADC1_CH0`) | Leitura de luminosidade (com resistor pull-down 10k) |
| Medição de bateria | GPIO 32 (`ADC1_CH4`) | Tensão da bateria |
| Botão | GPIO 39 (`VN`) | Entrada digital |
| LED Vermelho | GPIO 4 | Indicação de TX |
| LED Amarelo | GPIO 2 | Indicação de status |
| LED Verde | GPIO 15 | Indicação de RX/OK |

## Estrutura de Pastas

```
lorawan-esp32-au915-kit/
├── ESP-End-Device-LORAWAN-ABP-ESP32-RFM95-LDR/   # Firmware do End Device (Classe A / ABP)
│   ├── ESP-End-Device-...ino                     # Sketch principal (setup, loop, pinagem, chaves)
│   ├── 1_PHY.ino                                 # Camada física: canal único 916,8 MHz, SF7, TX
│   ├── 2_MAC.ino                                 # Camada MAC: sessão ABP, eventos LMIC, FCnt
│   ├── 3_NET.ino                                 # Camada de rede: endereçamento origem/destino
│   ├── 4_TRANSP.ino                              # Camada de transporte: contadores e persistência NVS
│   ├── 5_APP.ino                                 # Camada de aplicação: leitura de sensores (LDR, bateria, botão)
│   ├── config.h                                  # Constantes globais, NVS e intervalo de uplink
│   └── lmic_project_config.h                     # Configuração da biblioteca LMIC (SX1276 + AU915)
│
├── ESP_sc_gway_pk/                               # Firmware do Gateway Monocanal (Semtech UDP)
│   ├── ESP_sc_gway_pk.ino                        # Sketch principal (setup, loop, conexão WiFi/UDP)
│   ├── configGway.h                              # Configurações de compilação (banda, SF, pinos, servidor)
│   ├── configNode.h.template                     # Modelo de credenciais WiFi e identificação (copie p/ configNode.h)
│   ├── loraModem.h                               # Pinagem do rádio e frequências por região
│   └── _*.ino                                    # Módulos: WiFi, UDP Semtech, OLED, OTA, web server, etc.
│
├── chirpstack-docker/                            # Network Server ChirpStack v4 (Docker Compose)
│   ├── docker-compose.yml                        # Serviços: chirpstack, bridge, MQTT, Postgres, Redis, app
│   ├── configuration/                            # Configurações de região, gateway bridge e broker
│   └── README.md                                 # Guia de uso do ChirpStack
│
└── manuais_de_config_e_impl/                     # Documentação e tutoriais (PDF)
    ├── Manual_Implementacao_LoRaWAN_PKLoRaWAN.pdf        # Manual completo da infraestrutura
    └── Configuração Gateway Monocanal - Firmware PKLoRaWAN.pdf  # Configuração do gateway
```

## Guias e Tutoriais

O kit já inclui documentação passo a passo pronta para uso. Consulte os materiais abaixo conforme a necessidade:

- **Manual de Implementação da Rede LoRaWAN Completa** — instalação do ambiente (Docker, Arduino IDE), configuração do Gateway e do End Device, comissionamento no ChirpStack e troubleshooting:
  [Consulte o manual completo em `manuais_de_config_e_impl/Manual_Implementacao_LoRaWAN_PKLoRaWAN.pdf`](manuais_de_config_e_impl/Manual_Implementacao_LoRaWAN_PKLoRaWAN.pdf)

- **Configuração do Gateway Monocanal (Firmware PKLoRaWAN)** — pinagem `_PIN_OUT == 4`, bibliotecas e versões exigidas e declaração do gateway:
  [Consulte o guia em `manuais_de_config_e_impl/Configuração Gateway Monocanal - Firmware PKLoRaWAN.pdf`](manuais_de_config_e_impl/Configura%C3%A7%C3%A3o%20Gateway%20Monocanal%20-%20Firmware%20PKLoRaWAN.pdf)

- **Network Server (ChirpStack v4)** — como iniciar os serviços, reconfigurar regiões e acessar a interface web:
  [Consulte o guia em `chirpstack-docker/README.md`](chirpstack-docker/README.md)

- **Referências de configuração no código**:
  - Gateway: [Espaços de configuração em `ESP_sc_gway_pk/configGway.h`](ESP_sc_gway_pk/configGway.h) e credenciais em [`ESP_sc_gway_pk/configNode.h.template`](ESP_sc_gway_pk/configNode.h.template)
  - End Device: [Constantes e NVS em `ESP-End-Device-LORAWAN-ABP-ESP32-RFM95-LDR/config.h`](ESP-End-Device-LORAWAN-ABP-ESP32-RFM95-LDR/config.h)

## Apoio Institucional

Este repositório é uma iniciativa de experimentação e validação tecnológica do **IFSULDEMINAS**, integrada ao contexto de projetos de inovação e pesquisa da instituição. Seu objetivo é servir de base didática e de aceleração para que estudantes, pesquisadores e desenvolvedores IoT validem soluções LoRaWAN de baixo custo no cenário brasileiro.

## Licença

Distribuído sob a **MIT License**. Consulte o arquivo `LICENSE` em cada componente para detalhes.
