# Limit Order Book in C

A simplified limit order book implemented in C99. The program reads buy and sell orders from a text file and attempts to match each incoming order against orders on the opposite side.

This personal project is part of my studies in Computer Science at the University of São Paulo (ICMC-USP). I use it to practice data structures, algorithms, memory management, and software design in C.

## Implementation

Orders contain an ID, side, price, and quantity. The book uses an array-backed max-heap for bids and a min-heap for asks. At equal prices, the earlier-created order has priority. The command-line program creates orders in input order, so this preserves arrival order for ties. Each heap starts with 64 slots and doubles its capacity when full.

An incoming order matches against the best-priced order on the opposite side while their prices cross. Fully filled resting orders are removed, and any remaining quantity on the incoming order is added to its side. The program runs without printing the book or reporting executed trades. The public interfaces use opaque types for items, queues, the hash table, and the order book.

The book now maintains a hash index from order IDs to `ITEM` pointers. Orders with remaining quantity are added to the index on either side, and fully filled resting orders are removed from the index before their items are freed. The hash table uses open addressing with linear probing and starts with a fixed capacity of 1,024 entries. The order book API currently exposes the front of each queue. Lookup by ID is available through the hash table API.

Reading the best price is O(1). With `n` orders in a heap, insertion is amortized O(log n), including occasional growth, and removing the best order is O(log n). Matching against `k` resting orders takes O(k log n) heap work in the worst case, plus hash operations for orders added to or removed from the book.

## Project files

```text
include/       Public headers for items, queues, the hash table, and the order book
src/main.c     Command-line entry point and file input
src/item.c     Order representation and accessors
src/queue.c    Array-backed min-heap and max-heap priority queues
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

## Benchmark

From the project root, build and run the queue benchmark on Linux.

```sh
gcc -std=c99 -O2 -Wall -Wextra -Iinclude \
    bench/bench_queue.c src/queue.c src/item.c -o bench_queue
./bench_queue
```

The benchmark reports the elapsed time for 10,000 removals from a prefilled max-heap. The timed loop also stores the returned pointers. Setup, price-time order validation, and cleanup happen outside the timed interval.

## Roadmap

- Add cancellation by order ID. With the current heaps, efficient cancellation would also require tracking each order's heap position as entries move.
- Evolve the book toward price levels indexed by tick. Represent prices as integer multiples of the minimum price increment and keep a FIFO queue at each occupied price level. The price tick index locates a level, and the hash index locates an individual order by ID. The current `item_get_tick` accessor returns the creation sequence used to break ties.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for the full text.
