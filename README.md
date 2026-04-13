# Monitoramento de Luminosidade com Arduino – Edge Computing CP1

## Montagem no Tinkercad

<p align="center">
  <img src="./img/Imagem do thinkercard.png" alt="Montagem no Tinkercad" width="800"/>
</p>

---

## Contexto Acadêmico

Este projeto foi desenvolvido como parte da disciplina de **Edge Computing**, com o objetivo de aplicar conceitos de coleta, processamento e tomada de decisão diretamente em dispositivos embarcados, sem depender de processamento em nuvem.

---

## Sobre o Projeto

Este projeto em **C++ para Arduino** implementa um sistema de **monitoramento de luminosidade em tempo real**, utilizando:

- **Fotoresistor (LDR)** – capta a intensidade da luz ambiente.
- **LEDs (verde, amarelo e vermelho)** – indicam visualmente o nível de luminosidade.
- **Buzzer** – emite alertas sonoros intermitentes em situações de luminosidade moderada.
- **Display LCD 16x2** – exibe o valor percentual de luminosidade em tempo real.
- **Potenciômetro** – controla o contraste do display LCD.

---

## Animação no LCD – Alien

Para tornar o projeto mais interativo, foi implementada uma animação de um **personagem alien** no display LCD 16x2.

O alien é criado com a função `lcd.createChar()`, utilizando um caractere customizado de 8x5 pixels. Ele se move horizontalmente na segunda linha do display, alternando de direção ao atingir os limites da tela — sem sobrescrever o valor de luminosidade exibido.

---

## Funcionamento

1. O **LDR** realiza a leitura analógica da luminosidade (0–1023).
2. O valor é **mapeado para escala percentual** (0% = escuro, 100% = muito claro).
3. Com base no percentual, o sistema aciona LEDs e o buzzer:
   - **0% – 30%** → LED verde aceso, sem som (baixa luminosidade).
   - **31% – 60%** → LED amarelo aceso, buzzer intermitente a cada 3 segundos (luminosidade moderada).
   - **Acima de 60%** → LED vermelho aceso, sem som (alta luminosidade).
4. O valor percentual é exibido no **LCD** em tempo real.
5. O **alien** se move continuamente pela segunda linha do display.

---

## Componentes Utilizados

| Componente                | Quantidade |
|---------------------------|------------|
| Arduino UNO               | 1x         |
| Protoboard                | 1x         |
| LDR (fotoresistor)        | 1x         |
| Resistor de 10kΩ (LDR)    | 1x         |
| LED Verde                 | 1x         |
| LED Amarelo               | 1x         |
| LED Vermelho              | 1x         |
| Resistores de 220Ω (LEDs) | 3x         |
| Buzzer piezoelétrico      | 1x         |
| Display LCD 16x2          | 1x         |
| Potenciômetro             | 1x         |
| Jumpers macho-macho       | varios     |
| Jumpers macho-fêmea       | varios     |

---

## Como Reproduzir o Projeto

### 1. Clonar o Repositório

```bash
git clone https://github.com/Tkkulesza/Edge-Computing-CP1.git
```

### 2. Carregar o Código no Arduino

Abra o arquivo `projeto.ino` na **Arduino IDE** e faça o upload para a placa.

### 3. Simulação no Tinkercad

Visualize e simule o circuito diretamente pelo Tinkercad:

[Simulação no Tinkercad](https://www.tinkercad.com/things/aRUElVllL78-copy-of-copy-of-display-lcd-16x2/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fall&sharecode=0Scxm_fMt2T4ilbdSb7mY5-iy8eXKUGSirNdUuqV2so)

### 4. Vídeo de Demonstração

[Assista à demonstração no YouTube](https://youtu.be/Y9-vWyEOqPE?si=47gF9_KiAUeHj9jL)

---

## Integrantes

| Nome completo         | RM     | Turma  | Função        |
|-----------------------|--------|--------|---------------|
| Enrico Vidal          | 569217 | 1 ESPG | Desenvolvedor |
| Guilherme de Rosa     | 569193 | 1 ESPG | Desenvolvedor |
| Marcella Pinheiro     | 569457 | 1 ESPG | Desenvolvedor |
| Thiago Kulesza        | 568922 | 1 ESPG | Desenvolvedor |
| Vinicius Cavalcanti   | 570818 | 1 ESPG | Desenvolvedor |
