# Firmware do CyberDeck-Tama

Firmware do projeto CyberDeck-Tama, desenvolvido em C++ com Arduino Framework e PlatformIO para a placa ESP32-S3 DevKit C1. O sistema implementa um Tamagotchi com interface em display TFT, botões físicos, sensor de luminosidade LDR e buzzer.

## Funcionalidades

- Menu com escolha de nome, início de novo jogo e tela de informações
- Criatura com estados de ovo, nascimento, normal, feliz, triste, bravo, dormindo e morto
- Status de fome e energia
- Alimentação, brincadeira e banho
- Detecção de ambientes claros ou escuros com o LDR
- Recuperação de energia durante o sono
- Sons associados às mudanças de estado
- Interface em display TFT ST7735
- Execução em tarefas paralelas utilizando os dois núcleos do FreeRTOS

## Hardware

| Componente      | Conexão no projeto        |
| --------------- | -------------------------- |
| Placa           | ESP32-S3 DevKit C1         |
| Display         | TFT ST7735, interface SPI  |
| LDR             | GPIO 4, entrada analógica |
| Buzzer          | GPIO 44                    |
| Botão cima     | GPIO 5                     |
| Botão baixo    | GPIO 18                    |
| Botão esquerdo | GPIO 6                     |
| Botão meio     | GPIO 7                     |
| Botão direito  | GPIO 17                    |

### Conexão do display

| Sinal do display | GPIO do ESP32  |
| ---------------- | -------------- |
| CS               | 10             |
| DC               | 8              |
| RST              | 9              |
| MOSI             | 11             |
| SCLK             | 12             |
| BL               | Não utilizado |

O display deve ser alimentado com 3.3 V.

## Mapa dos botões

| Botão   | Função no menu            | Função no jogo              |
| -------- | --------------------------- | ----------------------------- |
| Cima     | Move a seleção para cima  | Não utilizado diretamente    |
| Baixo    | Move a seleção para baixo | Não utilizado diretamente    |
| Meio     | Confirma a opção          | Confirma a ação selecionada |
| Esquerdo | Não utilizado diretamente  | Seleciona a ação anterior   |
| Direito  | Não utilizado diretamente  | Seleciona a próxima ação   |

No jogo, as ações disponíveis são:

- Brincar
- Alimentar
- Dar banho

## Sensor LDR

O LDR é conectado ao GPIO 4 e utilizado para detectar a luminosidade do ambiente.

1. O ADC configura uma resolução de 12 bits, produzindo valores entre 0 e 4095.
2. São realizadas cinco leituras consecutivas.
3. O código calcula a média das leituras.
4. Valores menores que 1900 são classificados como escuros.
5. O estado só muda após três leituras consecutivas da mesma classificação.
6. A leitura é realizada a cada 500 ms.

Esse processo reduz oscilações causadas por mudanças rápidas ou ruídos na leitura.

### Comportamento da criatura

- Quando fica escuro, a criatura entra no estado `DORMINDO`, exceto durante o ovo e a eclosão.
- Quando volta a ficar claro, ela retorna ao estado anterior.
- Durante o sono, a energia aumenta e a fome diminui mais lentamente.
- O LDR não altera o estado no menu ou depois que a criatura morre.

Os parâmetros podem ser ajustados em [src/drivers/ldr.cpp](src/drivers/ldr.cpp).

## Máquina de estados

A criatura começa no menu e, ao iniciar um novo jogo, passa pelos estados:

1. `OVO`
2. `CHOCANDO`
3. `NORMAL`

Durante o jogo, os estados podem variar conforme fome e energia:

- `FELIZ`: fome superior a 70
- `NORMAL`: fome entre 30 e 70
- `TRISTE`: fome entre 15 e 29
- `BRAVO`: fome menor que 15
- `DORMINDO`: ambiente escuro
- `MORTO`: fome ou energia chegam a zero

Os limites e tempos são definidos em [include/config.h](include/config.h).

## Estrutura do projeto

```text
firmware/
├── include/
│   ├── config.h
│   └── pins.h
├── src/
│   ├── drivers/
│   │   ├── buttons.cpp/h
│   │   ├── buzzer.cpp/h
│   │   ├── display.cpp/h
│   │   ├── imu.cpp/h
│   │   └── ldr.cpp/h
│   ├── services/
│   │   ├── game_engine.cpp/h
│   │   ├── power_manager.cpp/h
│   │   └── wifi_manager.cpp/h
│   ├── tasks/
│   │   ├── task_input.cpp
│   │   ├── task_jogo.cpp
│   │   ├── task_net.cpp
│   │   ├── task_sensores.cpp
│   │   └── task_ui.cpp
│   ├── ui/
│   │   ├── screen_game.cpp/h
│   │   ├── screen_menu.cpp/h
│   │   ├── screen_name.cpp/h
│   │   ├── screen_about.cpp/h
│   │   └── sprites.h
│   └── main.cpp
└── platformio.ini
```

## Tarefas do FreeRTOS

| Tarefa                  | Núcleo | Prioridade | Período |
| ----------------------- | ------: | ---------: | -------: |
| Interface e animações |       1 |          2 |    50 ms |
| Entrada dos botões     |       1 |          2 |    20 ms |
| Sensores                |       0 |          1 |   500 ms |
| Relógio do jogo        |       0 |          1 |      1 s |
| Rede                    |       0 |          0 |      1 s |

A inicialização das tarefas ocorre em [src/main.cpp](src/main.cpp).

## Compilação e gravação

### Pré-requisitos

- Visual Studio Code
- Extensão PlatformIO IDE
- Cabo USB conectado à ESP32-S3
- Drivers USB adequados ao seu computador

### Passos

1. Abra a pasta `firmware/` no VS Code.
2. Aguarde o PlatformIO instalar as dependências.
3. Conecte a placa ao computador.
4. Selecione a porta serial correspondente.
5. Clique em **Upload**.
6. Abra o **Serial Monitor** com velocidade de 115200 baud.

Também é possível utilizar os comandos do PlatformIO:

```powershell
pio run
pio run --target upload
pio device monitor --baud 115200
```

## Dependências

Configuradas em [platformio.ini](platformio.ini):

- Adafruit GFX Library
- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO
- Adafruit ST7735 and ST7789 Library

## Estado atual da implementação

Implementados:

- Interface no display TFT
- Menu e criação do nome
- Botões
- Máquina de estados do jogo
- Sensor LDR
- Buzzer
- Tarefas FreeRTOS

Em desenvolvimento ou com implementação futura:

- Inicialização e leitura do acelerômetro MPU6050
- Gerenciamento completo da bateria
- Conexão Wi-Fi e sincronização por NTP
