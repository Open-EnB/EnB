# NPC constructor: one-byte residue retained

Claim #459, GPT-6.2 Astra at xhigh, accountable @vessellaj. No C++ changes are
retained. The constructor at `0x6974F0` remains parked.

A fresh VC6 SP4 control reproduces a single differing SIB byte at `0x69763C`, in
the terminator-store instruction beginning at `0x69763A`. This is the assignment
of the optional caller-supplied name after copying the avatar description; the
initial empty-string construction already agrees. The two address encodings are
equivalent, but the function is not byte-exact.

The audit checks the 357-byte body (131 instructions), 11 alignment NOPs, all 13
body relocation bindings, and both exception-cleanup actions. Apart from the SIB,
all linked body bytes agree with retail. The fresh control has 66 exact sibling
addresses in this unit.

Four new forms were compiled after the control:

- An early return for the absent optional name.
- A live name length passed to the real string assignment operation.
- An initializer list spelled in parameter order.
- An explicit inline definition of the existing avatar-description destructor.

The first three produce the same target bytes and retain all 66 sibling pairs.
The destructor remains emitted after the NPC constructor, does not fix the byte,
and loses `0x53BB50` and `0x697AA0`; it is rejected.

Earlier diagnostic evidence says an actually emitted function before this
constructor can change the address encoding. This run does not identify a real
member or initializer to supply that context. It establishes no missing data
structure or unmatched prerequisite. Another arbitrary prelude is not a source
reconstruction hypothesis.

`claim459-npc-constructor.json` contains four independent source-only replacements
from `f4513799fdf82c3901f8b62bd7a68b1bbf559f13`. Verify each input and output hash
before compiling with the normal flags. These are rejected experiments, not
proposed implementation changes.
