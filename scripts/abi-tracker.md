# ABI Tracker

Install `abi-tracker`, `abi-dumper`, `abi-compliance-checker`, `vtable-dumper`,
Universal Ctags, and optionally `gnuplot`.

```sh
scripts/run-abi-tracker.sh
```

The script builds every entry in `scripts/abi-tracker.json` with `-g -Og`, then
runs ABI Tracker in `/tmp/sista-abi-analysis-og`. A version number such as
`3.2.0` is built from tag `v3.2.0`; the special number `HEAD` is built from the
currently checked-out commit. `Installed` paths in the profile are relative to
the work directory unless absolute. Set `Changelog` to `Off` unless a `Source`
path is configured for that version. Pass a different work directory as the
first argument if desired.

The HTML timeline is [`timeline/Sista/index.html`](file:///tmp/sista-abi-analysis-og/timeline/Sista/index.html) under that directory.

When Universal Ctags lacks `OldC++`, the script uses a local copy of ABI Dumper configured to use its available C++ parser.
