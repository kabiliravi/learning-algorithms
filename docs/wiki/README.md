# Wiki source

This folder is the source of the repository's GitHub wiki. It is published by
`.github/workflows/wiki-sync.yml` when changes are merged; this README is not
published.

Rules:

- One page per `.md` file. The file name is the page name: use hyphens, not
  spaces (`Binary-Search.md` becomes the page "Binary Search").
- Page names must be unique across all folders; folders are only for
  organizing the source.
- `Home.md` is the start page. `_Sidebar.md` and `_Footer.md` appear on every
  page. Keep these three at the top of this folder.
- Link to other pages and to code with relative paths, as you would anywhere
  in the repository, for example `[Quick Sort](algorithms/sorting/Quick-Sort.md)`
  or `[source](../../algorithms/sorting/quick-sort/python)`. The sync turns them
  into wiki links and absolute code links.
- Put images in this folder (for example `images/`) and link them relatively.
- Start new pages from [`docs/templates/wiki-page.md`](../templates/wiki-page.md).

Check pages and links locally:

```bash
python .github/wiki-sync/wiki_sync.py --repo-dir .
python .github/wiki-sync/wiki_index.py --repo-dir .
```
