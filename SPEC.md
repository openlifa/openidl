# openidl Specification, version 0.1 (draft)

## 1. Scope

openidl states the model the OpenLifa standards share and how their interfaces are described. An
interface described here can be implemented in the program that uses it, in another process, or in
a kernel, and the program that uses it is written the same way in each case.

It does not describe a transport. The bytes of an interface cross a boundary on an openkal link;
what a link is, is openkal's.

## 2. The common model

The terms below have one meaning in every standard that refers to this one.

| Term | Meaning |
|---|---|
| Resource and handle | A resource is reached through a handle of a kind; a handle is owned or borrowed; an owned handle is released once |
| Interface | A named, versioned set of types and messages; a version only adds, and an added field's absence reads as zero |
| Message | A request and its answer, or an event; bounded in size |
| Buffer | Memory handed to another side as a handle, with a notification when it is ready; within one program, an address |
| Clock | The monotonic clock of the program, and a device's clock stated against it |
| Grant | Which resource, to whom, with which rights; whole or not at all |
| Unavailable | The answer that something cannot be done here, with its reason; never a failure part way |
| Boundary | Static (linked), late-bound (loaded), crossed (another address space or privilege level) |

## 3. Describing an interface

An interface is a C++ module of declarations and nothing else: structures, enumerations, and
structures whose member functions are its messages. Bounds, versions, clauses and reasons are C++26
annotations from the module `openidl`. The vocabulary:

| Declaration | Means |
|---|---|
| `std::uint8_t` ... `std::int64_t`, `float`, `double`, `bool` | values of that width |
| `openidl::Bounded<T, N>` | a string, bytes or an array of at most N |
| `openidl::Handle<Kind>` | a handle of a kind (memory, file, stream, link) |
| `openidl::Stream<T>` | values of T delivered over time (buffers with notifications) |
| `openidl::Result<T, E>` | an answer or a stated failure |
| `[[=openidl::interface{"name"}]]`, `[[=openidl::since{major, minor}]]` | the interface's name, the version a declaration appeared in |
| `[[=openidl::max{n}]]`, `[[=openidl::range{lo, hi}]]` | bounds |
| `[[=openidl::clause{"id"}]]` | the requirement a declaration answers |

A declaration outside this vocabulary is refused by the generator with the declaration named.

## 4. What is generated

| Product | For |
|---|---|
| C++23 module: types and a concept | an implementation in the same program, without encoding |
| C++23 module: encoding, client and server over an openkal link | an implementation across a boundary |
| C header | an implementation written in C |
| JSON projection | agents, tools, `describe` |
| Conformance skeleton | one case per message and per transition |
| Tables | the messages and errors of the standard that declares the interface |

The encoding is binary, little-endian, each message prefixed by its interface's message number and
length; a field added by a later version is appended, and a reader of an earlier version ignores what
follows the fields it knows.

## 5. Conformance

A standard that uses openidl carries its declarations; its conformance cases run through the
generated client, so the same cases examine an implementation whatever its boundary.

## 6. Matters this version does not settle

1. The form of a state machine's description (a constant of transitions, or annotations on the
   messages).
2. The encoding of a value whose size is known only at run time beyond `Bounded`.
3. The mcpp plugin's manifest keys.
