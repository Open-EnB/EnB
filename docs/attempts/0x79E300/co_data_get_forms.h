// 0x79E300 ClientObjectDataAccessClass<RadarDataClass>::Get (twins 0x79E8B0, 0x79EC90, 0x79F070, 0x79F450)
// Run 2026-11-11, builder L7 (Fable). The tree's form (co_data.h's Get, data_binder.h's Bind and
// Make_Value_Map) is the best one: the client's calls, frame (0x50) and length (0x304); register-only,
// 10 rows: the type name in edi and the type's map in esi where the client has esi and edi.
//
// The client's call pattern, the target of every form (HT: the type map's (n, hash, equal) constructor
// 0x79E6E0; FIND*: the type map's const find 0x7A1E60; cit: const_iterator(const iterator &) 0x7A0920;
// OP*: the type map's operator[] 0x7A1F30; hm(): the value map's constructor 0x7A2140; pair 0x7A0A80;
// foi: find_or_insert 0x7A0EC0):
//   HT atexit name STR FIND* _Tidy find cit cit  name STR FIND* _Tidy assert find cit cit assert
//   new T() name STR OP* _Tidy new hm() STR OP* _Tidy pair foi
//
// What each part needed (each checked by removing it):
//   * Bind = Make_Value_Map (separate member) + operator[]: two string temporaries in one inline
//     instance (the client's second has its own slot; Bind flat under a layer gives frame 0x48).
//   * the type name in a 'const char *' local, converted implicitly (Types[name], Types.find(name)):
//     the client calls name() before it pushes the allocator temporary and reloads the temporary's
//     address (an explicit std::string(name) pushes the constructor's result).
//   * a dead read before 'if (!create)' and one at Bind's end (D130): without the first the (n, hash,
//     equal) constructor is expanded and Make_Value_Map stays out of line; without the second the pair
//     constructor is expanded.
//   * plain 'new std::hash_map<KEY, T *>': a derived struct gives the call pattern without Bind's dead
//     read, but then the new's value is the pointer, not the constructor's result (the client's).
//
// A lead without dead reads (not exact either, same register swap): an empty user constructor on the tag,
//     template<class T> struct DataBinderType { DataBinderType() {} };
// makes every DataBinderType<T>() temporary an inline call. With no dead read at all, Get has the
// client's pattern but for one const_iterator conversion, and Remove_All keeps Has out of line at its
// first three removals (the last two expand it).
//
// P-L7-2 round (run 2026-11-12, builder C2, Opus): that constructor written on the tag's brace line
// (the asserts keep their lines) with the dead reads all off, Get's off, Bind's off, Remove_All's off
// too, and all on: none is better than the tree's form. Get's read off (or all on): shape, 30 calls vs
// the client's 31 (edi pushed before the jne, one 0x7A0920 conversion short); Get's kept and Bind's off:
// inline-budget (basic_string::assign called). The lead is spent.
//
// Forms that did not swap the two registers (all 41-43 objdiff rows, the same 10 real ones): the locals'
// declaration order; 'void *' and reference locals in Make_Value_Map and Bind; the name as Bind's local
// passed to Make_Value_Map (either parameter position); 'Types[name] = value_map = new ...'; an early
// return in Make_Value_Map (76 rows); Bind returning data, or the slot through a reference; dead reads of
// name; a tag local in Bind; the members' definition order; the dead reads moved into Make_Value_Map.
//
// Run 2026-11-28 evening, builder E14 (Opus): 95 forms in 10 trybatch batches (variants in the E14 worktree's
// .work/E14/v79e300_*.py), residue 9 -> 9. Every form with the client's calls and frame compiles to base's code or
// keeps the same esi / edi swap: Make_Value_Map with a separate 'made' local, a 'void *found' local, a type_info
// reference, the name assigned apart or 'const char *const', '!value_map', the load inside the if, 'new X()';
// Bind with a value or key local, without the value_map local, data by reference, a Set_Value layer; one-line
// layers over Types[name] (Slot by char * or string, Set_Slot, Find_Slot, New_Value_Map); a Type_Name(type) layer
// (member or free template, in Make_Value_Map or all four sites); dead reads in Bind (Types.size() x1-4, empty,
// max_size, bucket_count, begin, end, value_map->size / empty); dead ints 1-6 in Get, Bind and Make_Value_Map;
// Get with create nested, a tag local, Get_Game_ID inside the if / after the new / x2-5, the binder as a pointer,
// found / result / data-in-call locals, co copied; the value maps' hashtable constructor specialisations dropped
// or not inline. The swap is decided outside these texts: parked until a function-wide lever turns up.
// Trap: a trybatch form on data_binder.h alone compiles the tree's header (co_data.h's quoted include finds its
// tree neighbour): add no-op hunks on co_data.h and g_assert.h.
//
// Run 2026-12-05, builder N1 (Fable, high): EXACT (0x79E300 and its four twins), 264 forms in 11 trybatch batches
// (variants in the N1b worktree's .work/N1/v_79e300_{ck,b,c,d,e,f,g,h,i,j,k}.py).
//
// 1. The thunk order's names (lever b). The binder's key is 'const ClientObjectClass *' and the value maps hash
//    with a global struct 'pointer_hash' (pair's constructor in 5 of 5 windows with QBV / ABQBV; hashtable::resize
//    in 5 of 5 with 'Upointer_hash@@' out of a dictionary search): 35 slots of the object on order. No code
//    change (VC6 binds 'const KEY &' to a 'ClientObjectClass *' lvalue directly); operator() forms of pointer_hash
//    (const void *, const void *const &, a template, casts) compile alike. Still off order, names not found (1-3
//    token dictionaries, the client's own class vocabulary, template arguments PBV / PAV / V / with the hasher,
//    non-template, public / private / protected): the binder class, its Instance / Has / Get / Remove /
//    Get_Value_Map, the tag type, the access function 0x79E300 and the Get_ / Remove_ wrappers.
//
// 2. The register swap (the residue). Diagnostic batch f (never kept): a live reference to Bind's name, a store
//    to an extern, placed in Make_Value_Map:
//        right after the name's definition, or after the map lookup (before the 'if')   -> the client's esi / edi
//        inside the 'if', or after it (before the return)                               -> the swap stays
//        two of them after the 'if', or one inside and one after                        -> the client's esi / edi
//        a store of the value map at the end                                            -> the swap stays
//    So VC6 gives the first register (esi) to the heavier variable, references weighted by block: 1 before the
//    branch, half inside the 'if' and after the join; a tie goes to the earlier symbol. Name: 2.5; one value-map
//    variable: 3.5. Batch g then split the value map's variable:
//        found (typed or void *) + value_map, 'if (found == 0) { made } else { value_map = found; }'   EXACT
//        the same with the branches in the other order                                               EXACT
//        two returns ('if (found != 0) return(found);' or a 'made' local returned in the if)         registers
//                                                         right, frame 0x48 (the client 0x50)
//        a 'made' local copied to value_map, 'Types[name] = value_map = new', the assignment's value,
//        'void *value_map' cast at the return                                                        the swap stays
//    (E14's 'void *found' form and the earlier early-return form differed from these: they kept one variable
//    through the 'if' or changed the frame.)
//
// 3. The two dead reads (D302; they stay, marked as devices). On the exact form (batch h, 43 forms: dead reads
//    {both off, Get's off, Bind's off} x tag {plain, constructor, constructor + passed through Bind, passed
//    through Bind} x Make_Value_Map {found-else, two returns, one variable}): only the forms with both reads are
//    exact (found-else, with or without the tag through Bind). Closest without one: Bind's off, residue 8, frame
//    0x4C, 230 rows of 233 (the Has part's first const_iterator conversion inlines); both off with the tag's
//    constructor: residue 14, frame 0x50, 229 rows (one conversion of the Has part and one of the Get part
//    inline, edi pushed in the prologue); with the tag through Bind as well: 242 rows (Bind's string constructor
//    inlines). Before the split (batches c, d, e): a tag destructor (frame 0x44), a tag local, a Name() layer,
//    user-written binder constructor / destructor, 'it->second', the binder's Get by value, Has / Peek statics
//    on the access class (frame 0x40), a Create static (Get then inlines into the wrappers and is not emitted):
//    none gives the client's inlining without the reads.
//
// 4. D302, second round (batches i and j, --file-check). Bind without the Make_Value_Map layer (the same
//    statements in Bind): frame 0x54 or 0x6C, never the client's. Has's last line as two returns
//    ('if (it == value_map->end()) { return(false); } return(true);' or the mirror) with Get's read kept and
//    Bind's off: residue 4, frame 0x50, 231 rows: it spends what Bind's read spends, but the comparison loses
//    its setne (the client's 0x79E3ED) and Has's own instances are lost. Spellings that keep the setne
//    ('!(it == end)', a bool local, a ternary, a bool cast, an end local, an explicit conversion) compile as
//    the plain form: residue 8, frame 0x4C. With Get's read off every form has 194 rows or fewer of 233 and
//    four EH states of six (a top-level callee out of line): Get's read is the larger of the two.
//    Lead for the next round: the missing cost is small and sits in the Has / Get path before Bind (one more
//    basic block in Has does it); a form of Get_Value_Map's or Has's source with the client's code and one
//    more inline unit would remove Bind's read.
//
// 5. D302, third round (batch k, --file-check; dead reads {Bind's off, Get's off, both off, both off + tag
//    constructor}): the const Get_Value_Map found-first ('if (it != Types.end()) return(...); return(0);'), as a
//    ternary (either order) or through a 'void *value_map = 0' local; Has with its body nested under
//    'if (value_map != 0)'; the access Get with the create part nested under 'if (create)', inverted
//    ('if (!binder.Has(..)) {..} return(binder.Get(..));') or as 'else if (!create)': none exact. Best: residue 8,
//    frame 0x4C, 230 rows (Bind's read off; Has nested or the else-if form compile as the plain form there);
//    every form with Get's read off stays at 194 rows or fewer, or 229 with the tag constructor.
