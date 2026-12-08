# Limit Order Book in C

A simplified limit order book implemented in C99. The program reads buy and sell orders from a text file and attempts to match each incoming order against orders on the opposite side.

This personal project is part of my studies in Computer Science at the University of São Paulo (ICMC-USP). I use it to practice data structures, algorithms, memory management, and software design in C.

## Implementation

Orders contain an ID, side, price, and quantity. The order book keeps buy and sell orders in separate dynamically allocated singly linked FIFO queues. When an order arrives, the program compares it with orders at the front of the opposite queue and reduces quantities for any matches. Fully filled orders are removed; any remaining quantity is added to the queue for its side.

Matching uses arrival order on each side, so an order at the front can block a better-priced order behind it. The program runs without printing the book or reporting executed trades. The public interfaces use opaque types for items, queues, the hash table, and the order book.

The book now maintains a hash index from order IDs to `ITEM` pointers. Orders with remaining quantity are added to the index on either side, and fully filled resting orders are removed from the index before their items are freed. The hash table uses open addressing with linear probing and starts with a fixed capacity of 1,024 entries. The order book API currently exposes the front of each queue. Lookup by ID is available through the hash table API.

Enqueue and dequeue are O(1). Matching against `k` resting orders takes O(k) queue work, plus hash operations for orders added to or removed from the book.

## Project files

```text
include/       Public headers for items, queues, the hash table, and the order book
src/main.c     Command-line entry point and file input
src/item.c     Order representation and accessors
src/queue.c    Dynamic linked FIFO queue
src/hash_table.c Hash index from order IDs to item pointers
src/orderbook.c Order book and matching logic
```

## Build and run

Compile with GCC and C99:

```sh
gcc -std=c99 -Wall -Wextra -Iinclude src/main.c src/item.c src/queue.c src/orderbook.c src/hash_table.c -o orderbook
```

The repository includes `compile_flags.txt` so clangd can find the headers under `include/`.

Run the program with an order file:

```sh
./orderbook orders.txt
```

## Input format

Each line contains a side character, order ID, price, and quantity, separated by whitespace. `C` or `c` means buy; any other character is treated as sell.

```text
C 101 10.50 20
V 202 10.25 8
C 303 10.00 5
```

## Roadmap

1. Implement heap-based priority queues for matching. Use a max-heap for bids and a min-heap for asks, with arrival order breaking ties at the same price. Keep the hash table as the index by order ID. Efficient cancellation will also require tracking where each order is stored in its heap.
2. Evolve the book toward price levels indexed by tick. Represent prices as integer multiples of the minimum price increment and keep a FIFO queue at each occupied tick. The tick index locates a price level, and the hash index locates an individual order by ID.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for the full text.
