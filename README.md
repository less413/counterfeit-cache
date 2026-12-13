# counterfeit-cache

a trace-driven multi-core cache coherence simulator

## Build
This simulator currently only runs on Linux.

Run `make`.

You should see a `CC-Simulate` binary (and `DCC-Simulate`, but that's for debugging).

## Usage
Run `./CC-Simulate <protocol> <input_file> [<cache_size>] [<associativity>] [<block_size>]`.
- `<protocol>`: `MESI`, `Dragon` or `MESIF`.
- `<cache_size>`, `<associativity>`, and `<block_size>`: assumed to be powers of two, with `<block_size>` ≥ 4, and `<cache_size>` / `<associativity>` ≥ `<block_size>`.
  - Default configuration: 4096 B cache, 2-way, 32 B blocks.
- `<input_file>`: The prefix of trace file names (see below).

The simulator prints the simulation settings (to stderr), followed by eight lines (to stdout) in this order:
1. for each core, total number of execution cycles
2. for each core, number of compute cycles
3. for each core, number of load/store instructions
4. for each core, number of idle cycles
5. for each core, number of cache hits:misses
6. amount of bus data traffic in bytes
7. number of invalidation/update signals sent, that affect at least one other copy
8. for each core, number of hits to private:shared data

## Trace Format
Given `<input_file>`, there should be four files `<input_file>_0.data` to `<input_file>_3.data`, one for each of the four cores.

Each line in the files should have the following form: `<instruction type> 0x<32-bit field>`.
- `<instruction type>`: `0` for read (load), `1` for write (store), `2` for compute.
- `<32-bit field>`: hexadecimal address for memory instructions, or number of compute cycles for compute instructions.

Valid examples:
- `0 0x1e2fffd`
- `1 0xBaDa`
- `2 0x67`
