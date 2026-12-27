# Learning Algorithms

A collection of algorithms and data structures in C, Java, Rust, Go, Python, and JavaScript. Each topic groups its implementations and tests so readers can compare how the same idea translates across languages.

## Repository layout

```text
algorithms/<category>/<topic>/
  c/
  java/
  rust/
  go/
  python/
  javascript/
data-structures/<category>/<topic>/
  ...
docs/
  wiki/        source of the GitHub wiki
  templates/   wiki page template
```

Put each language's source and tests together in its own subdirectory. Use the same examples and edge cases across languages where possible. Add a short README to each populated language directory with its build and test commands.

## Wiki

Explanations of each topic live in the [wiki](https://github.com/kabiliravi/learning-algorithms/wiki). Its pages are written in [`docs/wiki`](docs/wiki) and published automatically when changes are merged to `main`, so edit them by pull request. See [Adding a topic](docs/wiki/Adding-a-Topic.md).

## License

GNU General Public License v3.0.
