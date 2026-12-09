# Limit Order Book
A C++ 17 order book and matching engine supporting limit and market orders, cancellation, modification, and partial fills. Matching follows price-time priority the best price trades first with FIFO (First In, First Out).

Requires a C++ 17-compatible compiler to build.

<details>
<summary>Read</summary>

```text
This Order Book is not designed for production. It uses list to store orders and is not optimized for handling hundreds of thousands of orders per second. This is a toy project that started out of curiosity. The CLI is vibecoded with Codex.

</details>
