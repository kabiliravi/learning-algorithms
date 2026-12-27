# Learning Algorithms

Use this wiki to understand how each algorithm or data structure works, when to
use it, and how its implementation differs across C, Java, Rust, Go, Python,
and JavaScript.

## Pages

<!-- wiki-index:start -->

- [Adding a Topic](Adding-a-Topic.md)

<!-- wiki-index:end -->

No algorithm or data structure pages yet: each topic gets a page here when its
code is added. See [Adding a topic](Adding-a-Topic.md).

## How the repository is organized

| Folder | Contents |
| --- | --- |
| [`algorithms/`](../../algorithms) | One folder per topic, grouped by category, for example `searching/binary-search/` |
| [`data-structures/`](../../data-structures) | One folder per data structure and its operations, grouped by category |
| [`docs/wiki/`](.) | The source of this wiki |

Inside a topic, each language has its own folder (`c/`, `java/`, `rust/`,
`go/`, `python/`, `javascript/`) holding its source, its tests and a short
README with the commands to build and test it. Implementations use the same
examples and edge cases across languages where possible.

## Editing this wiki

Pages are written in [`docs/wiki`](.) in the repository and published here
automatically when changes are merged to `main`. Edits made on the wiki website
are overwritten, so open a pull request instead.
