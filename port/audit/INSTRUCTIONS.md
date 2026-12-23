# Classifying OS checks for the FreeBSD port

Repo: `blood-freebsd` (the Blood language, self-hosted; syntax guide in
`skills/blood/SKILL.md` if you need it). Read `port/DESIGN.md` first.

You get a TSV of source lines that branch on, or are gated by, the operating system:
`id <TAB> file <TAB> line <TAB> text`. For **every** row, open the file around that line, work out
what the code does, and decide what FreeBSD 15.1 amd64 needs there.

## Output

One TSV, one line per input row, same order, no header, exactly five tab-separated fields:

`id <TAB> class <TAB> untouched <TAB> confidence <TAB> note`

**class**, what FreeBSD needs:

| Class | Meaning |
|---|---|
| `LINUX` | The existing Linux arm is correct on FreeBSD exactly as written |
| `DARWIN` | The existing macOS arm is correct on FreeBSD exactly as written |
| `POSIX` | Linux and macOS share this arm and FreeBSD should join them (typical for `< 2`, `>= 2`, and `@target(os: "linux", os: "macos")` on a libc function FreeBSD also has with the same signature and layout) |
| `OWN` | Needs a FreeBSD-specific value, symbol, layout or code path |
| `OFF` | The feature should be absent on FreeBSD and must take its existing unsupported/fallback path |
| `NONE` | Nothing to do: Windows/Wasm/Android-only code that FreeBSD already skips correctly |

**untouched**, what happens on FreeBSD if nobody edits the line: `ok`, `wrong` (compiles, misbehaves),
or `error` (does not compile, or a needed op is missing).

**confidence**: `high`, `medium` or `low`.

**note**, at most 200 characters, no tabs. For `OWN`, give the FreeBSD fact and the header you read
it in, e.g. `CLOCK_MONOTONIC=4, sys/sys/_clock_id.h`. For `low`, say what is unclear.

## Rules

- **Check facts in the [FreeBSD 15.1 source](https://cgit.freebsd.org/src/tree/?h=releng/15.1)**, not memory:
  (`include/`, `sys/sys/`, `sys/netinet/`, `lib/libc/`, `lib/libsys/`, `lib/libthr/`).
  A value that happens to equal the Linux or macOS one is `LINUX` or `DARWIN`, not `OWN`.
- FreeBSD shares BSD ancestry with macOS, but do not assume they match. `struct stat`, `dirent`,
  `kevent`, `siginfo_t`, `AT_*`, `CLOCK_*`, `SO_*` and `errno` values above 80 all have differences.
- A function that exists but has another signature or struct layout is `OWN`, not `POSIX`.
- A line inside a multi-line construct is classified by what that line needs.
- An honest `low` is useful. A confident guess is harmful: these errors compile and fail later.
- **Read only.** Create only your own output file. Do not edit source, do not run `blood`, do not
  use git, and do not read other files in `port/audit/` besides this one and your input. Another
  model is classifying the same rows independently and the comparison is the point.
- Before finishing, check that your output has the same row count and the same ids as your input.

Reply with: rows done, count per class, and up to ten findings that matter most to someone writing
the port. No file dumps.
