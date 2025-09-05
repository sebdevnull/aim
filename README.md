# ♟️ AIM – Absolutely IMprobable Chess Engine

**AIM** (**A**bsolutely **IM**probable) is a chess engine written in C++ for the sake of learning.  
It’s based on bitboards, (mostly) speaks UCI, and comes with a handful of unit tests.

## 🚧 Project status

Currently **paused**. In fact, it’s highly unlikely to ever be “finished”. In the best-case scenario, it might take the rest of my life. Don’t expect production-ready features or stability.

## ✨ Purpose & Vision

- Learn how chess engines work under the hood  
- Experiment with bitboards and UCI implementation  
- Maybe, someday, play an actual game of chess  

## 🛠 Build instructions

**Using CMake presets (recommended):**

1. Create and configure a build:

    ```bash
    cmake --preset debug   # or 'release'
    ```

2. Build the project:

    ```bash
    cmake --build --preset debug
    ```

3. Run tests:

    ```bash
    ctest --preset debug
    ```

## 🤷 Notes

Expect **obscure source code** and **unreliable, deprecated comments**.  
If you find anything useful, consider it a happy accident.

## 📜 License

Distributed under the **GPL‑3.0** license (check the LICENSE file for details).
