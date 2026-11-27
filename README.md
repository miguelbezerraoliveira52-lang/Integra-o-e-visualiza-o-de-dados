
# Prática Bônus — Integração e Visualização de Dados

Projeto desenvolvido para a disciplina de Sistemas Ciberfísicos e Colaborativos.

## 1. Objetivo

Desenvolver uma integração entre uma ESP32, um potenciômetro, um broker MQTT e um painel de visualização no Node-RED.

A ESP32 realiza a leitura analógica do potenciômetro, converte o valor para um percentual entre 0 e 100 e publica os dados utilizando MQTT.

O Node-RED recebe essas informações e apresenta os valores em um medidor e em um gráfico.

## 2. Componentes utilizados

- ESP32 DevKit V1.
- Potenciômetro de 10 kΩ.
- Protoboard.
- Jumpers.
- Cabo USB de dados.
- Arduino IDE.
- Node-RED.
- Rede Wi-Fi de 2,4 GHz.

## 3. Montagem física

As conexões do potenciômetro devem seguir esta configuração:

| Terminal | ESP32 | Função |
|---|---|---|
| Externo esquerdo | GND | Referência comum |
| Central | GPIO34 | Entrada analógica |
| Externo direito | 3V3 | Alimentação |

A alimentação do potenciômetro deve utilizar 3V3, nunca 5V.

## 4. Configuração da ESP32

O programa utiliza as seguintes bibliotecas:

- WiFi.h
- PubSubClient.h

A biblioteca PubSubClient deve ser instalada pela Arduino IDE.

Antes de carregar o código, configure as informações da rede Wi-Fi:

```cpp
const char* WIFI_SSID = "NOME_DA_REDE_WIFI";
const char* WIFI_PASSWORD = "SENHA_DA_REDE_WIFI";
```

Configure também o tópico MQTT:

```cpp
const char* MQTT_TOPIC = "unifor/t169/equipeXX-XXXX/pot";
```

Substitua o identificador pelo código exclusivo da equipe.

## 5. Configurações MQTT

| Parâmetro | Configuração |
|---|---|
| Broker | broker.hivemq.com |
| Porta | 1883 |
| TLS | Desativado |
| Usuário | Não utilizado |
| Senha | Não utilizada |
| QoS | 0 |
| Retain | Desativado |
| Intervalo | 10 segundos |
| Payload | Inteiro de 0 a 100 |
| Serial | 115200 baud |

O tópico utilizado na ESP32 deve ser exatamente igual ao tópico configurado no Node-RED.

## 6. Cálculo do percentual

A ESP32 utiliza um conversor analógico-digital de 12 bits, com valores entre 0 e 4095.

O percentual é calculado pela seguinte fórmula:

```text
Percentual = ADC × 100 / 4095
```

O resultado é arredondado para um número inteiro entre 0 e 100.

## 7. Configuração do Node-RED

Acesse:

```text
http://localhost:1880
```

Instale o pacote:

```text
@flowfuse/node-red-dashboard
```

Crie os seguintes nós:

```text
mqtt in → json → ui-gauge
                 ├→ ui-chart
                 └→ debug
```

### Nó MQTT IN

- Servidor: broker.hivemq.com
- Porta: 1883
- QoS: 0
- Tópico: igual ao configurado na ESP32
- Saída: string UTF-8

### Nó JSON

- Propriedade: msg.payload
- Ação: Always convert to JavaScript Object

### Nó DEBUG

- Saída: msg.payload
- Verificar se o valor recebido é do tipo number.

## 8. Configuração do Dashboard

Configure o Dashboard 2.0:

| Configuração | Valor |
|---|---|
| Base | /dashboard |
| Página | Painel da equipe |
| Grupo | Leituras |

### Gauge

| Configuração | Valor |
|---|---|
| Título | Leitura relativa (%) |
| Tipo | Half Gauge |
| Valor | msg.payload |
| Mínimo | 0 |
| Máximo | 100 |

### Chart

| Configuração | Valor |
|---|---|
| Título | Histórico da leitura |
| Tipo | Line |
| Eixo X | Timescale |
| Ação | Append |
| Limite de tempo | 1 hora |
| Eixo Y | 0 a 100 |
| Série | msg.topic |

Deixe os campos X e Y vazios para utilizar o horário de chegada e msg.payload.

## 9. Funcionamento

O sistema funciona seguindo esta sequência:

1. O potenciômetro altera a tensão de entrada analógica.
2. A ESP32 realiza a leitura pelo GPIO34.
3. O valor ADC é convertido para percentual.
4. A ESP32 publica o resultado no broker MQTT.
5. O Node-RED recebe a mensagem.
6. O nó JSON converte o conteúdo para número.
7. O Gauge apresenta a leitura atual.
8. O Chart registra os novos pontos recebidos.

## 10. Testes

Para verificar o funcionamento:

1. Conectar a ESP32 ao computador.
2. Abrir o Monitor Serial em 115200 baud.
3. Verificar a conexão Wi-Fi e MQTT.
4. Girar o potenciômetro.
5. Observar a alteração dos valores ADC e percentual.
6. Conferir os dados recebidos no Debug do Node-RED.
7. Verificar a atualização do Gauge.
8. Conferir a evolução dos dados no Chart.

## 11. Observações

- O broker HiveMQ utilizado é público.
- Não devem ser enviados dados pessoais ou senhas.
- Cada dispositivo deve possuir um ID MQTT diferente.
- O percentual representa uma leitura relativa do ADC.
- O gráfico apresenta o histórico recebido durante a atividade.
- O fluxo não realiza armazenamento permanente dos dados.

## 12. Checklist

- [ ] Circuito montado.
- [ ] Código carregado na ESP32.
- [ ] Wi-Fi conectado.
- [ ] MQTT conectado.
- [ ] Leituras exibidas no Monitor Serial.
- [ ] Dados recebidos no Node-RED.
- [ ] Gauge funcionando.
- [ ] Chart funcionando.
- [ ] Comunicação entre ESP32 e Node-RED validada.
