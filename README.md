# openidl

The common model of the OpenLifa standards and the way their interfaces are written: an interface
is a set of C++ declarations, read by C++26 static reflection, and generated into what each side
of a boundary needs.

[![spec](https://img.shields.io/badge/spec-0.1%20draft-blue)](SPEC.md)
[![code](https://img.shields.io/badge/code-Apache--2.0-green)](LICENSE)
[![text](https://img.shields.io/badge/text-CC%20BY--SA%204.0-lightgrey)](LICENSE-SPEC)

| | |
|---|---|
| [SPEC.md](SPEC.md) | the specification (normative): the common model, the interface description, what is generated |
| [design/](design/) | how it was decided |

## What it is

openhal, opensal, openbus and openwx describe interfaces that are implemented in a program, in
another process, or in a kernel. Each used to write its contract twice -- C++ types for a program,
a hand-written encoding for a boundary -- and each in its own way. openidl writes it once:

```cpp
export module openhal.display.idl;
import openidl;

export namespace openhal::display {
struct Mode { std::uint32_t width; std::uint32_t height; [[=openidl::range{0.5, 4.0}]] double scale; };
enum class Kind : std::uint8_t { physical, window, virtual_, remote };

struct [[=openidl::interface{"openhal.display"}, =openidl::since{0, 6}]] Display {
    Kind describe();
    openidl::Result<void, openidl::Unavailable> set_mode(const Mode& mode);
    openidl::Stream<Frame> frames();
};
}
```

From those declarations the generator, a C++26 program that reads them by reflection, produces:

- C++23 modules: the types, a concept an in-process implementation satisfies, the binary encoding,
  a direct binding, and a client and a server over an openkal link;
- C headers, for an implementation written in C (a kernel's);
- a JSON projection, for agents and tools;
- the skeleton of the conformance cases, and the tables of the specification.

## Building with it

openidl is an mcpp build plugin. A package names its interface declarations in its manifest; the
build compiles and runs the generator with a compiler that has reflection (GCC 16, on Linux and
Windows) and hands the generated modules to the rest of the build. Where the toolchain has no
reflection yet, the plugin uses the generated files the package carries, which CI keeps identical to
a fresh generation.

## Status

Version 0.1 is a draft. Its plan, and the decisions behind it, are in [design/](design/).
