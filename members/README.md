# openidl-members

The modules `openidl.values` and `openidl.members`: an openidl interface as members ([SPEC 3.4](../SPEC.md#34-an-interface-as-members)).

| | |
|---|---|
| `Bytes`, `Exchange`, `Samples`, `State`, `Gives` | the patterns: the user's verbs, then the provider's |
| `Members<I>` | what is generated of an interface: its name, its members with what their notes say, its description |
| `Served<I, Carrier>`, `Remote<I, Carrier>` | the two halves of a conversation ([5.1](../SPEC.md#51-the-messages-of-an-interface-as-members)) |
| `Carries` | what a carrier has: `say(message)`, `memory(number)` and `shares` |
| `wire::write`, `wire::read`, `wire::most_of` | the bytes of a value |

A package of its own, because it is built where the module `openidl` is not: it has no exception, no allocation and nothing to
link, and wants of the standard library only templates. An object is of one thread, or of one loop. The capacities are the side's: a
side with others than `openidl::Here` derives from it.

`mcpp test` runs one program against a provider in the same program and against one at the other end of a line.
