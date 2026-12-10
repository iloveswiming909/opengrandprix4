# Module: shared types and names (AGENTS.md rule 3)

Added when the function is tied to an adopted type in `include/gp4/types/` (a method of the
type's vtable cluster, or in its adoption list). The packet's "shared type" section names it and
lists the declarations at every offset the function touches (its base classes' too): write the
code from those lines. Open the header only for a field the list does not show.

- `#include <gp4/types/<Header>.h>` and use the struct for the object: `SlotTable* self`,
  `self->count`, not a per-file `Unknown_<addr>` struct or `GP4_FIELD(uint16_t, self, 4)`. The
  readability lint fails a candidate whose own `Unknown_<addr>` struct redeclares two or more of
  the type's fields.
- Use the header's member names as they are; `field_<off>`/`unk_<off>` members are real fields with
  no name yet. Bytes the header leaves as `pad_<off>` are not known: reach them with
  `GP4_FIELD(type, self, off)` (or a cast) and say in a comment what the code does with them. Do not
  add members to the header (that is the lead's or the layout author's).
- Derived classes include their base: `struct Class_005fa9d4 : Class_005fa6b0`, so base fields
  are members too.
- In the spec, `ptr[0x<size>]:layout=type_<Struct>` gives an input buffer with the class's real
  vtable at +0 and buffers behind its pointers (specs/layouts/type_<Struct>.json, generated from
  the header). Extend it with a `+` overlay (`layout=type_SlotTable+myfields`) only through the lead.
- Name: the GP4_IMPL name is the ledger's name when `work show` prints one (`name:` line), else
  `FUN_<addr>`; the lint checks it. Callees keep their call through the original address
  (`gp4::thiscall_<0x..., R>`); mention a named callee's name in a comment.
- Provisional names (marked so in the packet) are used the same way; they are confirmed later.
