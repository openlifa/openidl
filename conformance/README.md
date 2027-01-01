# Conformance data

What an implementation of [SPEC.md](../SPEC.md) is held to (clause 9), as text any
language reads. The tests of this repository read these files.

| File | Holds | Clause |
|---|---|---|
| `values.txt` | one value a line: its name, its type as a description writes it, the value, and its bytes in hexadecimal | 5 |
| `descriptions/` | the descriptions of the interfaces the tests generate (`tests/generated/idl/`, `examples/filter/`) | 4 |
| `messages.txt` | a conversation about the interface of `descriptions/kiln.txt`: who says what, in hexadecimal, a message a line | 5.1 |
| `pairs/` | two descriptions each, followed by the lines they have in common for each block, or by the first two lines that differ | 7 |

A reader refuses every value of `values.txt` with any number of its last bytes left out, and with a
byte added.

A file of `pairs/` has the sections `--- mine`, `--- theirs`, and then `--- common` (the counts of
`mine`'s blocks on the first line, of `theirs`' on the second; both lines empty where the two are
equal) or `--- differ` (the line of `mine`, then the line of `theirs`; an empty line where that side
has none).
