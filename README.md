# CodeLand

<div align="center">
  <img src="assets/logo.png" alt="CodeLand Logo" width="200">
</div>

**A lightweight, completely free, offline desktop code editor built from scratch using C++20 and Qt 6.**

> Just code. Nothing else.

> [!WARNING]
> **CodeLand is currently in very early development and is NOT ready for general use.**
>
> The application is incomplete, many features are still being implemented, and existing functionality may be unstable or broken.
>
> It has not been thoroughly tested, and its reliability and safety have not been established. Do not use it for important work or trust it with your only copies of important files.
>
> Use it for experimentation and development testing only. Expect bugs, crashes, data loss, and breaking changes.

---

## About

CodeLand is an independent desktop code editor project focused on simplicity, performance, freedom, and giving developers a clean environment to write code.

The goal is to create a lightweight, customizable, and completely offline code editor without unnecessary features, subscriptions, accounts, cloud services, or other distractions.

CodeLand is being developed from scratch, including its own editor engine and supporting systems, rather than relying on existing editor engines.

## Philosophy

CodeLand follows a simple philosophy:

**Just code.**

- Completely free, with no paid features or subscriptions.
- No accounts or registration.
- No cloud services or online dependencies.
- No telemetry or user tracking.
- No forced updates.
- No unnecessary background services.
- Your code and files stay on your machine.

CodeLand is designed to work entirely offline. An internet connection should never be required to use the editor.

## Technology

CodeLand is built using:

- **C++20** — Main application and editor integration.
- **C** — Low-level components and custom data structures.
- **Qt 6** — GUI, widgets, events, and rendering support.
- **QPainter** — Custom editor rendering.
- **CMake** — Build system.
- **GCC / Clang** — C and C++ compilers.

The editor engine is being developed independently, with the goal of having full control over text handling, rendering, cursor movement, selection, and other editor functionality.

## Development Benchmarks (Pre-0.01)

CodeLand is being built from scratch, including its own C-based string engine (`cdstring.c`). We ran benchmarks against C++'s `std::string` to ensure this custom engine is actually worth the effort. 

*Environment: Linux (GCC 16.2.1), 100,000 single-character operations, compiled with `-O0`.*

| Operation | CodeLand (C) | `std::string` (C++) | Result |
| :--- | :--- | :--- | :--- |
| **100k Appends** | **5,670 µs** | 4,749 µs | C++ is slightly faster |
| **100k Pops (Backspace)** | **386 µs** | 4,277 µs | **CodeLand is ~11x faster** |
| **100k Newline Tracking** | **1,726 µs** | O(N) scan | **O(1) vs O(N)** |
| **Memory (100k chars)** | **100,000 bytes** | 122,880 bytes | **CodeLand uses 22% less memory** |

**Why is backspacing 11x faster?** CodeLand's `PopLastLetter` is a simple O(1) operation: decrement the length, update the line cache, and null-terminate. `std::string::pop_back()` carries more generic overhead. 

**Why does it use less memory?** CodeLand uses hybrid reallocation: when the buffer is full, it allocates the required length plus a small fixed headroom (e.g., length + 64 bytes) to avoid reallocating on every keystroke. std::string uses geometric growth (typically doubling), which grows much larger over time (e.g., 122,880 bytes for 100,000 characters). CodeLand’s strategy keeps capacity close to the actual text size while still providing headroom for smooth typing.

(Updated: We fixed a reallocation logic bug in AppendToString that caused the engine to lose its 64-byte padding on single-character appends. The engine now correctly maintains headroom, drastically reducing the number of realloc calls during rapid typing. The results above reflect this optimized string engine and are the closest current benchmarks to reality.)

*Note: These benchmarks reflect the current development state of the engine. More optimizations and features (like the GUI integration) are still in progress for the 0.01 milestone.*

*Note on compiler optimizations: During testing, we found that compiling with `-O2` actually made the custom C string engine slower due to compiler-induced loop unrolling and pointer aliasing issues. Because CodeLand prioritizes predictable, low-level performance, the project intentionally uses `-O0` and relies on algorithmic optimization (like O(1) backspacing and exact-capacity reallocation) rather than the compiler.*

## Planned Features

The following features represent the development goals of CodeLand. Not all of them are implemented yet.

- [ ] Custom editor widget and engine.
- [ ] Text rendering and editing.
- [ ] Line numbers.
- [ ] Cursor movement and navigation.
- [ ] Text selection.
- [ ] Undo and redo.
- [ ] Syntax highlighting.
- [ ] Multiple open files.
- [ ] File management and project navigation.
- [ ] Customizable themes and appearance.
- [ ] Keyboard shortcuts.
- [ ] Lightweight resource usage.

## Design Goals

CodeLand aims to be:

- **Lightweight:** Keep resource usage as low as reasonably possible.
- **Fast:** Responsive interaction and efficient text handling.
- **Customizable:** Allow users to personalize the editor's appearance.
- **Independent:** Avoid unnecessary external services and dependencies.
- **Offline-first:** All core functionality should work without internet access.

These are development goals, not performance guarantees.

## Building

### Requirements

On Arch Linux and Arch-based distributions:

```bash
sudo pacman -S --needed base-devel cmake qt6-base git
```

You also need a C and C++ compiler, such as GCC.

### Clone the repository

```bash
git clone https://github.com/yasin2343jaberynsar/CodeLand.git
cd CodeLand
```

### Build

```bash
cmake -S . -B build
cmake --build build
```

### Run

```bash
./build/CodeLand
```

## Development Status

<badge color="warning">Early Development — Unstable</badge>

CodeLand is currently under active development.

The project is still in its early stages. Many planned features have not been implemented, the user interface is incomplete, and existing functionality may contain bugs.

Expect unfinished features, frequent changes, and potential breaking changes.

There is currently no stable release.

The next milestone is **CodeLand 0.01**.

## Platform Support

- Linux — Primary development platform.
- Windows — Potential future support.

## License

CodeLand is licensed under the **MIT License**.

See [LICENSE](LICENSE) for details.

---

**CodeLand — Just code.**
