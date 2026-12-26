# openidl

An interface between C++ programs, written once: a class of virtual functions in a module. From it openidl
generates the description that identifies the interface and both halves of a call, so that the other side
of the boundary can be another module of one process or another program, and is used the same way.

[![spec](https://img.shields.io/badge/spec-0.2%20draft-blue)](SPEC.md)
[![code](https://img.shields.io/badge/code-Apache--2.0-green)](LICENSE)
[![text](https://img.shields.io/badge/text-CC%20BY--SA%204.0-lightgrey)](LICENSE-SPEC)

## An interface's package

```cpp
// idl/filter.cppm
export module acme.filter;
import std;
export namespace acme {
struct Image  { int width = 0; int height = 0; std::vector<std::uint8_t> pixels; };
struct Log    { virtual ~Log() = default;    virtual void line(const std::string& text) = 0; };
struct Filter { virtual ~Filter() = default; virtual std::string name() const = 0;
                virtual Image apply(const Image& in, double strength, Log& log) = 0; };
}
```

```toml
# mcpp.toml
[package]
namespace = "acme"
name      = "filter"
version   = "1.0.0"

[build]
sources = []

[targets.filter]
kind = "lib"

[dependencies]
openlifa.openidl = "0.2.1"

[build-dependencies]
openlifa.openidl-gen = "0.2.1"
```

```cpp
// build.mcpp
import mcpp;
import mcpp.openlifa.openidl_gen;

int main() { return mcpp::openlifa::openidl_gen::generate("idl/filter.cppm"); }
```

Whoever depends on the package writes `import acme.filter;` and has the declarations as they were written,
and `openidl::Interface<acme::Filter>` beside them.

The package carries what was generated, `idl/filter.gen.cppm`, which `OPENIDL_UPDATE=1 mcpp build` writes. A build
takes that file where it was made from the very text beside it, so whoever depends on the package needs no generator
and no compiler with reflection. Where there is no such file the declarations are read by the reflection of GCC 16,
which the build takes from the package index on Linux and Windows; macOS has none, and needs the file.

## Two sides of a boundary

```cpp
import openidl;
import acme.filter;

const auto plugin = openidl::Side::create();
const auto host   = openidl::Side::create();
plugin->serve<acme::Filter>([] { return std::make_shared<Blur>(); });
plugin->peer(host->offered());          // `openidl_side' of include/openidl.h
host->peer(plugin->offered());

std::shared_ptr<acme::Filter> filter = host->make<acme::Filter>();
acme::Image out = filter->apply(in, 1.0, log);   // `log' is called back
```

A failure of the other side is an exception on this one: a type of `<stdexcept>` or `std::bad_alloc` as that
type, any other as `openidl::Failed`, and a side that has ended as `openidl::Ended`. Two versions of an
interface are compared once, before the first call (`openidl::compare`), and functions and fields added at
the end then work in both directions. [`examples/filter`](examples/filter) is the whole of it.

A change that is no addition is another interface. Its package may answer for the earlier one: the declarations
as they were released, kept in a namespace of their own, and an adapter generated from the current interface,
`openidl::Interface<I>::From<E>`, which forwards what did not change and leaves pure what the author has to
write ([SPEC.md, clause 7.1](SPEC.md#71-earlier-forms)).

## In this repository

| | |
|---|---|
| [SPEC.md](SPEC.md) | the specification (normative) |
| [include/openidl.h](include/openidl.h) | one side of a boundary, for C |
| [src/](src/) | the module `openidl`: the bytes, the sides, the comparison |
| [gen/](gen/) | the build plugin `openidl-gen` |
| [conformance/](conformance/) | descriptions, pairs and values another implementation is held to |
| [design/](design/) | how it was decided, and what was measured |

`mcpp test` here and in `tests/generated`, and `mcpp build` in `tests/refusals`, are the tests.

## Status

Version 0.2 is a draft. An interface as a class (SPEC 3.2) is generated. An interface as messages (SPEC 3.1)
is stated and no generator reads it yet.
