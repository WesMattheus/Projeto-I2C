# Comunicação I2C com Módulo PCF8591 — STM32 NUCLEO-L476RG

Projeto desenvolvido na disciplina de **Sistemas Embarcados** (Ecomp — POLI/UPE) utilizando a placa **NUCLEO-L476RG** como cliente (Master I2C) e o módulo **PCF8591** como servidor (Slave I2C) para leitura de entradas analógicas (ADC) e controle da saída analógica (DAC) de forma **não bloqueante por interrupção (`_IT`)**.

## Arquitetura e Hardware

* **Microcontrolador:** STM32L476RG (`NUCLEO-L476RG`) operando como Master I2C.
* **Módulo de Sensores:** PCF8591 alimentado em **3,3 V** (compatível com a lógica da NUCLEO).
* **Comunicação I2C:** Barramento `I2C1` utilizando funções não bloqueantes da STM32 HAL (`_IT`).
* **Terminal Virtual:** Comunicação serial com o PC via `USART2` (`115200 bps`, 8 bits de dados, sem paridade, 1 stop bit).

### Mapa de Pinagem

| Periférico / Função | Interface | Pinos (NUCLEO-L476RG) | Observações |
| :--- | :--- | :--- | :--- |
| Módulo PCF8591 | `I2C1` (Interrupção) | `PB6` (SCL), `PB7` (SDA) | Alimentação em `3V3`, endereço padrão `0x48` |
| Terminal Virtual (PC) | `USART2` | `PA2` (TX), `PA3` (RX) | `115200 bps` (8N1) via ST-Link |

### Canais do Módulo PCF8591

| Canal | Tipo | Sensor / Componente Associado |
| :--- | :--- | :--- |
| `AIN0` | Entrada Analógica (ADC 8 bits) | LDR (Sensor de luminosidade) |
| `AIN1` | Entrada Analógica (ADC 8 bits) | Termistor NTC (Sensor de temperatura) |
| `AIN2` | Entrada Analógica | Não utilizado na placa |
| `AIN3` | Entrada Analógica (ADC 8 bits) | Potenciômetro (`10 kΩ`) |
| `AOUT` | Saída Analógica (DAC 8 bits) | Saída `0–3,3 V` (`0–255`), conectada ao LED indicador |

## Comandos Suportados (Terminal Serial)

Os comandos são enviados do computador (PuTTY, Tera Term ou similar) via `USART2` para a placa NUCLEO:

* `Read_AIN0` — Realiza a leitura do canal analógico `AIN0` (LDR).
* `Read_AIN1` — Realiza a leitura do canal analógico `AIN1` (Termistor NTC).
* `Read_AIN3` — Realiza a leitura do canal analógico `AIN3` (Potenciômetro).
* `Set_DAC_<valor>` — Define a tensão na saída analógica `AOUT`, onde `<valor>` varia de `0` a `255` (`0 V` a `3,3 V`).

Exemplo de resposta exibida no terminal:

```text
AIN0: XX
AIN1: XX
AIN3: XX
Valor do DAC: XX
```

## Tecnologias e Ferramentas

* **Placa:** STMicroelectronics NUCLEO-L476RG
* **IDE:** STM32CubeIDE
* **Biblioteca:** STM32 HAL (com interrupções I2C `_IT`)
* **Linguagem:** C

## Como Executar

1. Clone o repositório:
   ```bash
   git clone [https://github.com/WesMattheus/Projeto-I2C.git](https://github.com/WesMattheus/Projeto-I2C.git)
   ```
2. Abra o **STM32CubeIDE** e importe o projeto via *File → Import → Existing Projects into Workspace*.
3. Conecte o módulo **PCF8591** à NUCLEO (`3V3`, `GND`, `PB6` em `SCL` e `PB7` em `SDA`).
4. Compile e grave o firmware na placa (**Run → Debug** ou **Run**).
5. Abra um terminal serial (PuTTY, Tera Term, etc.) na porta COM do ST-Link configurado em `115200 bps` (8N1) e envie os comandos listados acima.

## Autores

* **Luca Fiorenzano**
* **Pedro Bezerra**
* **Weslley Mattheus**

— Engenharia da Computação (POLI/UPE)
