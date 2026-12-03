# CodeLand

**A lightweight, completely free, offline desktop code editor built from scratch using C++20 and Qt 6.**

CodeLand has a simple philosophy:

> **Just code. Nothing else.**

No accounts. No cloud services. No telemetry. No subscriptions. No unnecessary online features.

Just a code editor that runs locally on your machine and lets you focus on what matters: writing code.

---

## Philosophy

Modern development tools can come with accounts, online services, background processes, subscriptions, and features that aren't always necessary.

CodeLand aims to take a different approach.

- **Completely free** — no paid editions, subscriptions, or artificial limitations.
- **Offline-first** — designed to work without an internet connection.
- **Privacy-focused** — no telemetry, tracking, or data collection.
- **Lightweight** — designed to keep resource usage as low as reasonably possible.
- **Custom-built** — its editor engine is being developed from scratch.
- **No unnecessary features** — focused on providing a straightforward coding experience.

Your code stays on your machine.

## Technology

CodeLand is being developed with:

| Technology | Purpose |
|---|---|
| C++20 | Core application and editor engine |
| Qt 6 | GUI and rendering |
| Qt Widgets | Desktop interface |
| QPainter | Custom editor rendering |
| CMake | Build system |
| GCC / Clang | C++ compilers |

The project currently targets **Linux first**, with the possibility of supporting Windows in the future.

## Development

CodeLand is currently in early development.

The long-term goal is to create a fully custom editor engine instead of relying on existing editor engines.

The project is being built step by step, with an emphasis on understanding and controlling the underlying systems.

### Planned features

- [ ] Custom editor widget
- [ ] Text rendering
- [ ] Line numbers
- [ ] Cursor movement and text editing
- [ ] Text selection
- [ ] Undo and redo
- [ ] Syntax highlighting
- [ ] Multiple file support
- [ ] File management
- [ ] Customizable interface and themes

These are development goals, not claims that the features are already implemented.

## Building from source

### Requirements

- C++20-compatible compiler (GCC or Clang)
- CMake
- Qt 6 Widgets
- Git

On Arch Linux and CachyOS, the main dependencies can be installed with:

```bash
sudo pacman -S --needed base-devel cmake qt6-base git
```

### Compile

Clone the repository:

```bash
git clone https://github.com/yasin2343jaberynsar/CodeLand.git
cd CodeLand
```

Configure the project:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build
```

Run:

```bash
./build/CodeLand
```

## Project status

**Current version:** Pre-release development  
**Next milestone:** CodeLand 0.01  
**Platform:** Linux  
**License:** MIT

There is currently no fixed release date. CodeLand 0.01 will be announced when it is ready.

## License

CodeLand is released under the **MIT License**.

See [LICENSE](LICENSE) for details.

---

*Built with C++, Qt, and a little stubbornness.*
