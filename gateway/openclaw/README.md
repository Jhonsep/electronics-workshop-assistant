# OpenClaw Gateway

This directory contains the reproducible configuration for the
Electronics Workshop Assistant gateway.

## Current PoC

Current message flow:

Telegram
→ OpenClaw
→ Ollama
→ Qwen2.5 1.5B
→ OpenClaw
→ Telegram

The next development phase adds:

OpenClaw
→ MCP Inventory Server
→ SQLite

## Runtime

- OpenClaw
- Ollama
- Qwen2.5 1.5B Q4_K_M
- Telegram Bot
- WSL2
- Windows host running Ollama

## Local configuration

Copy:

`openclaw.example.json`

and configure the local values for:

- Ollama host address
- Telegram bot token
- Gateway authentication token
- Workspace absolute path

Never commit the real OpenClaw configuration or credentials.

## Inventory workspace

The inventory agent intentionally uses a small workspace and
minimal tool profile to reduce LLM context size on constrained
on-premise hardware.

Current model context:

- 4096 tokens
- No skills
- Minimal tool profile
- Qwen2.5 1.5B

## Current status

Working:

- Telegram → OpenClaw
- OpenClaw → Ollama
- Ollama → OpenClaw
- OpenClaw → Telegram

Pending:

- Inventory MCP server
- SQLite inventory database
- MCP tool calling
- ESP32/MQTT integration
