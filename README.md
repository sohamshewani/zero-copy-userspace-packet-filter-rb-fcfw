# zero-copy-userspace-packet-filter-rb-fcfw

## Badges, Executive Overview & Problem Statement

![GitHub license](https://img.shields.io/github/license/alibaba/zero-copy-userspace-packet-filter-rb-fcfw)
![GitHub stars](https://img.shields.io/github/stars/alibaba/zero-copy-userspace-packet-filter-rb-fcfw?style=social)
![GitHub issues](https://img.shields.io/github/issues-raw/alibaba/zero-copy-userspace-packet-filter-rb-fcfw)

### Executive Overview
`zero-copy-userspace-packet-filter-rb-fcfw` is a high-performance, scalable userspace packet filter designed to address the need for efficient network packet processing in modern data centers. The framework leverages Zero Copy I/O techniques and Rust for fast, safe data manipulation.

### Problem Statement
In today's data center environments, network traffic often requires complex filtering and transformation. Traditional approaches using kernel-space solutions can introduce significant latency due to context switching and memory management overheads. `zero-copy-userspace-packet-filter-rb-fcfw` aims to provide a more efficient solution by operating entirely in userspace, minimizing the aforementioned overheads.

## ASCII Architecture / Flow Diagram

```
+-----------------------------------+
|         Network Interface         |
+--------+-------------------------+
          |       (Ingress)        |
+--------v-------------------------+
|     Zero Copy I/O               |
+--------+-------------------------+
          |           ^            |
          |  Packet Filter Rules  |
+--------v-------------------------+
|    User Space Filtering Engine   |
+--------+-------------------------+
          |           |            |
          |  Packets (In)         |
+--------v-------------------------+
|     Zero Copy I/O               |
+--------+-------------------------+
          |           v            |
          | Packet Modification   |
+--------v-------------------------+
|    Network Interface            |
+-----------------------------------+
```

## Algorithmic & Design Decisions

### Concurrency Model
The framework employs a **worker-thread model** for handling packet processing tasks. Each worker thread is responsible for filtering and modifying packets according to the rules defined by the user. This model ensures that packet processing can be parallelized efficiently, taking full advantage of multi-core processors.

### Data Structures
- **Packet Buffers**: Packets are stored in ring buffers (`CircularBuffer`) to ensure low-latency access and efficient memory management.
- **Rule Engine**: Rules for filtering packets are implemented using a **trie data structure**. This allows for fast lookup times, ensuring that packet filtering rules can be applied efficiently.

### Trade-offs
- **Safety vs. Performance**: By leveraging Rust, the framework ensures memory safety while maintaining high performance through zero-copy techniques.
- **Complexity vs. Flexibility**: The use of a trie for rule engines introduces some complexity in implementation but provides flexibility and ease of extension with new filtering rules.

## Installation, Build Instructions & CLI Command Recipes

### Prerequisites
- Rust 1.50+
- Cargo (Rust's package manager)

### Clone the Repository
```bash
git clone https://github.com/alibaba/zero-copy-userspace-packet-filter-rb-fcfw.git
cd zero-copy-userspace-packet-filter-rb-fcfw
```

### Build and Install
```bash
cargo build --release
```

### Running the CLI
The CLI tool is available for testing purposes. To run it, use:
```bash
./target/release/packet_filter <command> [options]
```

Example commands include:

- **Start Filtering**:
  ```bash
  ./target/release/packet_filter start -i eth0 --rule-file rules.json
  ```

- **Stop Filtering**:
  ```bash
  ./target/release/packet_filter stop
  ```

### Configuration File (rules.json)
Example `rules.json` file:

```json
[
    {
        "protocol": "TCP",
        "src_ip": "192.168.1.100",
        "dst_port": 80,
        "action": "DROP"
    },
    {
        "protocol": "UDP",
        "src_ip": "192.168.1.200",
        "dst_port": 53,
        "action": "ACCEPT"
    }
]
```

## Test Coverage & Benchmark Results

### Unit Tests
The project includes a comprehensive suite of unit tests to ensure correctness and robustness.

To run the unit tests:
```bash
cargo test
```

### Performance Benchmarks
Performance benchmarks are conducted using various synthetic network traffic scenarios. The results demonstrate significant improvements in throughput and latency compared to traditional kernel-space packet filtering solutions.

For detailed benchmark results, refer to the `benchmarks` directory within the repository.

Example benchmark command:
```bash
./target/release/benchmarks -i eth0 --duration 60s
```

## Contributing

Contributions are welcome! Please ensure you follow our [Code of Conduct](CODE_OF_CONDUCT.md) and read through our [contributing guidelines](CONTRIBUTING.md).

## License

This project is licensed under the Apache-2.0 License - see the `LICENSE` file for details.

---

*Note: This README is a high-level overview designed to provide an introduction and guide contributors. Detailed documentation, code comments, and additional resources are available in the repository.*