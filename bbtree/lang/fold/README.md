# Resident BBTree with a composed fold

This variant preserves the resident ordered BBTree API and insertion/deletion
algorithms. `PageStorage.lang` adds a polymorphic ordered observation. `BBTree.lang`
supplies the checksum consumer to that observation instead of constructing an
iterator and consuming its results. `Observation.lang` asks the compiler to
derive the fold composed with a runtime repetition count.

The original sources in the parent directory and `darwin/lang/bbtree` remain
the cursor version. The executable for this variant is `darwin/lang/bbtree-fold`.

From `bbtree/lang`, build with the public compiler:

```sh
langc --langpath fold:. --require-derived-the-term \
  -o ../darwin/lang/bbtree-fold fold/bbtree-cli.lang
```

The module path order selects this directory's `PageStorage` and `BBTree`, while
sharing the parent's insertion, deletion, cursor, input, and CLI support modules.

Run the same CLI interface:

```sh
../darwin/lang/bbtree-fold <input-directory> [hit|miss|insert|iterate|all] [iterations]
```

`bindings.bin` contains chronological little-endian Uint64 key/value pairs;
`hit.bin` and `miss.bin` contain little-endian Uint64 probe keys. All data and the
repetition count are runtime inputs. The compiler does not read those files.

See the [current comparison](../../comparison.md).
