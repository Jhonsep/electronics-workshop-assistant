# Local LLM Performance Notes

## Test environment

- Ollama
- Qwen2.5 1.5B Q4_K_M
- Intel Core i5-7500T
- 4 cores / 4 threads
- 8 GB RAM
- CPU inference
- WSL2 → Windows Ollama host

## Observations

Small direct Ollama request:

- ~39 input tokens
- ~0.5 s total
- ~22 output tokens/s

Large prompt test:

- 3080 input tokens
- ~34.65 s prompt evaluation
- ~0.60 s generation
- ~35.58 s total

Near-full 4096-token context:

- 4095 input tokens
- ~49.47 s prompt evaluation
- ~0.18 s generation
- ~49.97 s total

## Conclusion

The main latency bottleneck on the PoC hardware is prompt
evaluation on CPU rather than token generation or WSL networking.

The inventory agent therefore uses a minimal workspace and tool
profile to reduce prompt size.
