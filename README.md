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
## Development Notes (Pre-0.01)

CodeLand is built on a custom C string engine (`cdstring.c`), a custom C file loader (`files/files.c`), and a custom C list (`lists/lists.c`), wrapped in a thin C++/Qt 6 shell.

**Design Decisions:**
- The text buffer, line tracking, and memory management are written entirely in C. We use a custom `String` struct with O(1) line counting and exact-fit reallocation.
- We use a custom `StringList` (a `String**` array) to manage multiple strings. It stores pointers to heap-allocated `String` structs, which avoids copying the struct itself and keeps memory tight.
- Qt is used strictly for window management, event handling, and pixel rendering. It does not own or manage the text data.
- File loading is handled by our own C code, not `QFile`.

**Current Status:**
The file loader is currently slower than Qt's native `QFile` for large files. It reads in 10KB chunks and copies byte-by-byte, which incurs overhead. This is a known performance issue and is slated for optimization in a future update.

The `StringList` currently grows by allocating exactly the needed size (`(length + 1) * sizeof(String*)`) on every reallocation. A future update will introduce a faster, chunk-based capacity strategy to reduce reallocation overhead.

The UI has been updated. Styles are now loaded via the C engine and applied to the Qt shell, and the File menu toggle is in place. The editor is still in very early development, remains buggy, and is not ready for general use.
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
