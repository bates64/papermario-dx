---
title: GDB without Diorama64
sidebar:
  order: 3
---

Debugging outside Diorama64 requires a MIPS [GDB][gdb] client connected to the emulator’s GDB server. [C breakpoints in Diorama64](/papermario-dx/debug/breakpoints/) need no separate setup.

## Getting a GDB client

DX's toolchain includes a MIPS build of GDB. The first build downloads it to:

- Linux and macOS: `.dx/unix/bin/gdb`
- Windows: `.dx\windows\bin\gdb.exe`

In the Nix dev shell, it's on your `PATH` as `mips-linux-gnu-gdb`.

You can also use `gdb-multiarch`. On Ubuntu and Debian, install it with `sudo apt install -y gdb-multiarch`.

## Starting the GDB server

[The ares emulator][ares] has had GDB support for N64 since v134.

1. [Build the mod](/papermario-dx/developing/without-diorama64/#building).
2. In ares, open **Settings > Debug** and select **Enabled**.
3. Load `ver/us/build/papermario.z64`. The bottom of the window should show `GDB pending ([::1]:9123)`.

![The bottom of the ares window, showing that its GDB server is waiting on port 9123](https://github.com/Dragorn421/z64-romhack-tutorials/raw/master/debugging/gdb/media/ares_gdb_pending.png)

## Connecting the GDB client

Use the `papermario.elf` from the same build as the ROM. The ELF file supplies the function names and source locations.

### VS Code

The project's `.vscode/launch.json` selects `gdb-multiarch`. To use the bundled client, set `miDebuggerPath` to its full path from [Getting a GDB client](#getting-a-gdb-client). Open a C file and press **F5**. If the debugger pauses, inspect **Call Stack** and select **Continue** to resume.

See [Dragorn421's guide to running GDB in VS Code](https://github.com/Dragorn421/z64-romhack-tutorials/blob/master/debugging/gdb/vscode.md#running).

### Terminal

From the project folder, replace `gdb` with the path to the MIPS client and run this command.

```sh
gdb -ex 'set architecture mips:4300' -ex 'target remote [::1]:9123' ver/us/build/papermario.elf
```

GDB reports the remote connection and the stopped instruction. Enter `continue` at the `(gdb)` prompt to resume the game.

See [Dragorn421's guide to connecting from a terminal](https://github.com/Dragorn421/z64-romhack-tutorials/blob/master/debugging/gdb/terminal.md#connect-to-the-gdb-server).

[gdb]: https://sourceware.org/gdb/
[ares]: https://ares-emu.net/

---

This page was adapted from [Dragorn421's Ocarina of Time GDB tutorial](https://github.com/Dragorn421/z64-romhack-tutorials/blob/master/debugging/gdb/index.md).
