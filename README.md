# FarmTech Solutions - Fase 2
## Um Mapa do Tesouro: Sistema de Irrigação Inteligente para Pomar de Abacate

**Aluno:** Caio Felix Carrijo  
**RM:** 570459  
**Curso:** Inteligência Artificial - FIAP  
**Fase:** 2

---

## 📽️ Vídeo demonstrativo

🔗 **YouTube (não listado):** https://youtu.be/i3Kt2On4Y3c

> ℹ️ **Observação sobre o vídeo:** a demonstração gravada utiliza uma versão anterior do circuito, com **botões push (momentâneos)** e **LDR** como sensor de pH. Após a gravação, o circuito foi evoluído para **chaves slide** e **potenciômetro** (versão final presente neste repositório) para facilitar a interação simultânea com os três nutrientes durante os testes. **A lógica do código e o comportamento do sistema são idênticos nas duas versões** — o que muda é apenas o componente físico de entrada.

---

## 🥑 Contexto e motivação

Este projeto implementa um sistema de irrigação inteligente baseado em ESP32 para um pomar de abacate. A escolha da cultura não foi aleatória: a fazenda da família do aluno, localizada em Uberlândia/MG, produz abacate das variedades **Fortuna, Margarida, Breda, Quintal e Geada**.

O abacateiro é uma cultura particularmente sensível à irrigação, exigindo controle cuidadoso de umidade, pH e nutrição. Erros nesses parâmetros podem causar apodrecimento radicular e perda total da árvore em poucas semanas.

---

## 🎯 Objetivo

Desenvolver um protótipo funcional, simulado no **Wokwi**, que decida de forma automatizada quando acionar a irrigação, considerando:

- Umidade do solo
- pH do solo
- Presença dos macronutrientes essenciais (N, P, K)

---

## 🔌 Componentes utilizados (versão final)

| Componente | Função no projeto | Pino do ESP32 |
|---|---|---|
| ESP32 DevKit v4 | Microcontrolador | - |
| Sensor DHT22 | Simula umidade do solo (%) | GPIO 15 |
| Potenciômetro | Simula nível de pH (0-14) | GPIO 34 (ADC) |
| Chave slide N | Presença de Nitrogênio | GPIO 12 |
| Chave slide P | Presença de Fósforo | GPIO 13 |
| Chave slide K | Presença de Potássio | GPIO 14 |
| Módulo Relé | Acionamento da bomba de irrigação | GPIO 26 |
| LED azul | Indicador visual da bomba | GPIO 27 |

### Histórico de alterações

| Versão | Entrada de nutrientes | Entrada de pH |
|---|---|---|
| Inicial (vídeo) | Botões push (momentâneos) | LDR (fotorresistor) |
| Final (repositório) | Chaves slide (liga/desliga fixo) | Potenciômetro |

A troca foi motivada pela ergonomia da simulação: chaves slide permitem manter os três nutrientes ativos simultaneamente sem precisar segurar o mouse, e o potenciômetro oferece ajuste fino e estável do valor analógico de pH.

---

## 🖼️ Circuito no Wokwi

![Circuito](imagens/circuito.png)

---

## 🧠 Lógica agronômica aplicada ao abacate

### Parâmetros ideais adotados

| Parâmetro | Faixa ideal | Justificativa |
|---|---|---|
| Umidade do solo | 50% a 75% | Abaixo de 50% = solo seco. Acima de 75% = risco de apodrecimento radicular |
| pH do solo | 5,5 a 6,5 | Faixa ótima para absorção de nutrientes pelo abacateiro |
| Nitrogênio (N) | Presente | Essencial para crescimento vegetativo |
| Fósforo (P) | Presente | Essencial para desenvolvimento de raízes e frutificação |
| Potássio (K) | Presente | Essencial para qualidade dos frutos e resistência a estresses |

### Regras de decisão

A bomba de irrigação **só é acionada** se **todas** as condições abaixo forem verdadeiras:

1. ✅ Umidade do solo abaixo de 50% (solo seco)
2. ✅ pH do solo entre 5,5 e 6,5
3. ✅ Nitrogênio presente
4. ✅ Fósforo presente
5. ✅ Potássio presente

A bomba é **bloqueada** se:

- ❌ Solo encharcado (umidade > 75%) — **regra de ouro** do abacate
- ❌ pH fora da faixa 5,5 a 6,5
- ❌ Falta qualquer um dos macronutrientes (N, P ou K)

---

## 💻 Código fonte

O código principal está em `src/sketch.ino` e o diagrama do circuito em `src/diagram.json`.

### Saída no Serial Monitor (exemplo)

```
======================================================
  FarmTech - Irrigacao Inteligente | Pomar de Abacate
  Caio Felix Carrijo - RM 570459
======================================================
------------------------------------------------------
Umidade do solo : 42.5 %
Temperatura     : 24.0 C
pH do solo      : 6.10
Nitrogenio (N)  : presente
Fosforo    (P)  : presente
Potassio   (K)  : presente
>> Bomba        : LIGADA - Solo seco, pH ok e nutrientes completos
```

---

## 🚀 Como reproduzir o projeto

1. Acesse https://wokwi.com e crie um novo projeto ESP32
2. Cole o conteúdo de `src/diagram.json` na aba `diagram.json`
3. Cole o conteúdo de `src/sketch.ino` na aba `sketch.ino`
4. Instale a biblioteca **"DHT sensor library"** (Adafruit) no Library Manager
5. Clique em Play para iniciar a simulação
6. Interaja com as chaves e o potenciômetro para testar os cenários

---

**FIAP - Fase 2 - 2026**
