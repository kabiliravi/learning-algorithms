# Adding a Topic

How to add an algorithm or data structure, with its implementations and its
wiki page.

## 1. Add the code

Create the topic folder under its category, with one folder per language:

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
```

For example `algorithms/searching/binary-search/python/`. Put each language's
source and tests together in its folder, and add a short README there with the
commands to build and run the tests. Use the same examples and edge cases in
every language where possible. Data structure pages document the complexity of
each operation where the bounds differ.

## 2. Add the wiki page

Copy the [page template](../templates/wiki-page.md) to
`docs/wiki/algorithms/<category>/<Topic-Name>.md` (or
`docs/wiki/data-structures/<category>/<Topic-Name>.md`). The file name becomes
the page name, so use hyphens: `Binary-Search.md` is the page "Binary Search".
Page names must be unique across folders.

Fill in the sections: the problem, how it works, correctness, time and space
complexity, and links to each language's source and tests. Link to code and to
other pages with relative paths; they are converted for the wiki when it is
published.

## 3. Check and open a pull request

```bash
python .github/wiki-sync/wiki_index.py --repo-dir .
python .github/wiki-sync/wiki_sync.py --repo-dir .
```

The first command adds the page to the index on the Home page and the sidebar.
The second checks page names and links. When the pull request is merged to
`main`, the wiki is published.
