# Electronics Workshop Assistant

An AI-powered assistant that helps locate electronic components inside a workshop using natural language.

The system combines an ESP32, MQTT, MCP (Model Context Protocol), and a local Large Language Model (LLM) to provide an intuitive interface for inventory lookup.

## Current Status

🚧 Proof of Concept (PoC) under development.

## Features (Planned)

- Component location by natural language
- MQTT communication
- ESP32-controlled NeoPixel indicators
- MCP Server integration
- Local LLM using Ollama
- Telegram/WhatsApp interface
- Future computer vision module for tool tracking

## Architecture

![Architecture](docs/images/architecture_v1.png)

## Technology Stack

- ESP32
- ESP-IDF
- MQTT
- EMQX
- Ollama
- OpenClaw
- MCP
- FreeRTOS

## Project Roadmap

- [x] Create repository
- [x] Define architecture
- [ ] Connect ESP32 to WiFi
- [ ] Connect ESP32 to MQTT
- [ ] Implement Last Will & Testament
- [ ] Implement heartbeat
- [ ] Control onboard LED
- [ ] Integrate NeoPixels
- [ ] Build MCP Server
- [ ] Integrate OpenClaw
- [ ] Add inventory database
- [ ] Enable AI component lookup